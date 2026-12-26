#include "block.h"
#include "../core/scheduler.h"

#define MAX_BLOCK_DEVICES 16
#define BLOCK_CACHE_ENTRY_COUNT 16
#define BLOCK_CACHE_SECTOR_SIZE 512
#define BLOCK_REQUEST_QUEUE_COUNT 32

typedef struct {
    BlockDevice* device;
    uint64_t lba;
    uint8_t valid;
    uint8_t dirty;
    uint8_t data[BLOCK_CACHE_SECTOR_SIZE];
} BlockCacheEntry;

typedef struct {
    BlockDevice* device;
    BlockRequest* head;
    BlockRequest* tail;
    BlockRequest* active;
    uint8_t dispatching;
} BlockRequestQueue;

static BlockDevice* block_devices[MAX_BLOCK_DEVICES];
static uint32_t block_device_count = 0;
static BlockCacheEntry block_cache[BLOCK_CACHE_ENTRY_COUNT];
static uint32_t block_cache_next_victim;
static volatile uint8_t block_cache_lock;
static BlockRequestQueue block_request_queues[BLOCK_REQUEST_QUEUE_COUNT];
static volatile uint8_t block_request_queue_lock;

static void block_cache_acquire(void) {
    while (__atomic_test_and_set(&block_cache_lock, __ATOMIC_ACQUIRE)) {
        __asm__  volatile ("pause");
    }
}

static uint64_t block_request_queue_acquire(void) {
    uint64_t flags = irq_save();

    while (__atomic_test_and_set(&block_request_queue_lock, __ATOMIC_ACQUIRE)) {
        __asm__  volatile ("pause");
    }

    return flags;
}

static void block_cache_release(void) {
    __atomic_clear(&block_cache_lock, __ATOMIC_RELEASE);
}

static void block_request_queue_release(uint64_t flags) {
    __atomic_clear(&block_request_queue_lock, __ATOMIC_RELEASE);
    irq_restore(flags);
}

static void block_cache_copy(uint8_t* destination, const uint8_t* source) {
    for (uint32_t i = 0; i < BLOCK_CACHE_SECTOR_SIZE; i++) {
        destination[i] = source[i];
    }
}

void block_request_init(BlockRequest* request) {
    if (!request) {
        return;
    }

    request->device = 0;
    request->lba = 0;
    request->count = 0;
    request->read_buffer = 0;
    request->write_buffer = 0;
    request->operation = BLOCK_REQUEST_READ;
    request->state = BLOCK_REQUEST_IDLE;
    request->result = 0;
    request->completion = 0;
    request->completion_context = 0;
    request->next = 0;
    request->internal_queue = 0;
}

static void block_request_dispatch_queue(BlockRequestQueue* queue) {
    uint64_t flags = block_request_queue_acquire();

    if (queue->dispatching) {
        block_request_queue_release(flags);
        return;
    }

    queue->dispatching = 1;
    block_request_queue_release(flags);

    for (;;) {
        flags = block_request_queue_acquire();

        if (queue->active || !queue->head) {
            queue->dispatching = 0;
            block_request_queue_release(flags);
            return;
        }

        BlockRequest* request = queue->head;
        queue->head = request->next;

        if (!queue->head) {
            queue->tail = 0;
        }

        request->next = 0;
        queue->active = request;
        __atomic_store_n(&request->state, BLOCK_REQUEST_ACTIVE, __ATOMIC_RELEASE);
        block_request_queue_release(flags);

        if (request->device->submit_async) {
            int accepted = request->device->submit_async(request->device, request);

            if (!accepted) {
                block_request_complete(request, 0);
            }

            flags = block_request_queue_acquire();
            int still_active = queue->active == request;

            if (still_active) {
                queue->dispatching = 0;
            }

            block_request_queue_release(flags);

            if (still_active) {
                return;
            }

            continue;
        }

        int result = request->operation == BLOCK_REQUEST_READ ? request->device->read(request->device, request->lba, request->count, request->read_buffer) : request->device->write(request->device, request->lba, request->count, request->write_buffer);
        block_request_complete(request, result);
    }
}

static BlockRequestQueue* block_request_queue_find_locked(BlockDevice* device) {
    BlockRequestQueue* available = 0;

    for (uint32_t i = 0; i < BLOCK_REQUEST_QUEUE_COUNT; i++) {
        BlockRequestQueue* queue = &block_request_queues[i];

        if (queue->device == device) {
            return queue;
        }

        if (!queue->device && !available) {
            available = queue;
        }
    }

    if (available) {
        available->device = device;
    }

    return available;
}

static int block_request_submit(BlockRequest* request, BlockDevice* device, uint64_t lba, uint32_t count, BlockRequestOperation operation, void* read_buffer, const void* write_buffer, BlockRequestCompletion completion, void* context) {
    if (!request || !device) {
        return 0;
    }

    uint8_t state = __atomic_load_n(&request->state, __ATOMIC_ACQUIRE);

    if (state != BLOCK_REQUEST_IDLE && state != BLOCK_REQUEST_COMPLETE) {
        return 0;
    }

    if (operation == BLOCK_REQUEST_READ) {
        if (count && !read_buffer) {
            return 0;
        }

        if (!device->submit_async && !device->read) {
            return 0;
        }
    }
    else  {
        if (count && !write_buffer) {
            return 0;
        }

        if (!device->submit_async && !device->write) {
            return 0;
        }
    }

    if (count && (lba >= device->sector_count || count > device->sector_count - lba)) {
        return 0;
    }

    request->device = device;
    request->lba = lba;
    request->count = count;
    request->read_buffer = read_buffer;
    request->write_buffer = write_buffer;
    request->operation = operation;
    request->result = 0;
    request->completion = completion;
    request->completion_context = context;
    request->next = 0;
    request->internal_queue = 0;

    if (count == 0) {
        request->result = 1;
        __atomic_store_n(&request->state, BLOCK_REQUEST_COMPLETE, __ATOMIC_RELEASE);

        if (completion) {
            completion(request, 1, context);
        }

        return 1;
    }

    uint64_t flags = block_request_queue_acquire();
    BlockRequestQueue* queue = block_request_queue_find_locked(device);

    if (!queue) {
        block_request_queue_release(flags);
        return 0;
    }

    request->internal_queue = queue;
    request->next = 0;
    __atomic_store_n(&request->state, BLOCK_REQUEST_QUEUED, __ATOMIC_RELEASE);

    if (queue->tail) {
        queue->tail->next = request;
    }
    else {
        queue->head = request;
    }

    queue->tail = request;
    block_request_queue_release(flags);
    block_request_dispatch_queue(queue);
    return 1;
}

void block_request_complete(BlockRequest* request, int result) {
    if (!request || !request->internal_queue) {
        return;
    }

    BlockRequestQueue* queue = (BlockRequestQueue*)request->internal_queue;
    uint64_t flags = block_request_queue_acquire();

    if (queue->active != request || __atomic_load_n(&request->state, __ATOMIC_ACQUIRE) != BLOCK_REQUEST_ACTIVE) {
        block_request_queue_release(flags);
        return;
    }

    queue->active = 0;
    request->result = result;
    __atomic_store_n(&request->state, BLOCK_REQUEST_COMPLETE, __ATOMIC_RELEASE);
    BlockRequestCompletion completion = request->completion;
    void* context = request->completion_context;
    block_request_queue_release(flags);

    if (completion) {
        completion(request, result, context);
    }

    block_request_dispatch_queue(queue);
}

int block_read_async(BlockRequest* request, BlockDevice* device, uint64_t lba, uint32_t count, void* buffer, BlockRequestCompletion completion, void* context) {
    return block_request_submit(request, device, lba, count, BLOCK_REQUEST_READ, buffer, 0, completion, context);
}

int block_write_async(BlockRequest* request, BlockDevice* device, uint64_t lba, uint32_t count, void* buffer, BlockRequestCompletion completion, void* context) {
    return block_request_submit(request, device, lba, count, BLOCK_REQUEST_WRITE, 0, buffer, completion, context);
}

static BlockCacheEntry* block_cache_find_locked(BlockDevice* device, uint64_t lba) {
    for (uint32_t i = 0; i < BLOCK_CACHE_ENTRY_COUNT; i++) {
        BlockCacheEntry* entry =&block_cache[i];

        if (entry->valid && entry->device == device && entry->lba == lba) {
            return entry;
        }
    }

    return 0;
}

static int block_schedule_request(BlockDevice* device, uint64_t lba, uint32_t count, void* read_buffer, const void* write_buffer, BlockRequestOperation operation) {
    uint64_t flags;
    __asm__ volatile ("pushfq; pop %0" : "=r"(flags));

    if (!(flags & (1ULL << 9))) {
        return 0;
    }

    BlockRequest request;
    block_request_init(&request);
    int accepted = operation == BLOCK_REQUEST_READ ? block_read_async(&request, device, lba, count, read_buffer, 0, 0) : block_write_async(&request, device, lba, count, (void*)write_buffer, 0, 0);

    if (!accepted) {
        return 0;
    }

    for (;;) {
        __asm__ volatile ("cli" : : : "memory");

        if (__atomic_load_n(&request.state, __ATOMIC_ACQUIRE) == BLOCK_REQUEST_COMPLETE) {
            int result = request.result;
            __asm__ volatile ("sti" : : : "memory");
            return result;
        }

        __asm__ volatile ("sti; hlt" : : : "memory");
    }
}

static int block_schedule_write(BlockDevice* device, uint64_t lba, uint32_t count, void* buffer) {
    return block_schedule_request(device, lba, count, 0, buffer, BLOCK_REQUEST_WRITE);
}

static int block_cache_flush_entry_locked(BlockCacheEntry* entry) {
    if (!entry->valid || !entry->dirty) {
        return 1;
    }

    if (!entry->device || !block_schedule_write(entry->device, entry->lba, 1, entry->data)) {
        return 0;
    }

    entry->dirty = 0;
    return 1;
}

static BlockCacheEntry* block_cache_get_slot_locked(BlockDevice* device, uint64_t lba) {
    BlockCacheEntry* entry = block_cache_find_locked(device, lba);

    if (entry) {
        return entry;
    }

    entry = &block_cache[block_cache_next_victim];

    if (!block_cache_flush_entry_locked(entry)){
        return 0;
    }

    block_cache_next_victim = (block_cache_next_victim + 1) % BLOCK_CACHE_ENTRY_COUNT;
    entry->valid = 0;
    entry->dirty = 0;
    entry->device = device;
    entry->lba = lba;
    return entry;
}

static int block_schedule_read(BlockDevice* device, uint64_t lba, uint32_t count, void* buffer) {
    return block_schedule_request(device, lba, count, buffer, 0, BLOCK_REQUEST_READ);
}

static int block_cache_read_sector_locked(BlockDevice* device, uint64_t lba, void* buffer) {
    BlockCacheEntry* entry = block_cache_find_locked(device, lba);

    if (entry) {
        block_cache_copy((uint8_t*)buffer, entry->data);
        return 1;
    }

    entry = block_cache_get_slot_locked(device, lba);

    if (!entry || !block_schedule_read(device, lba, 1, entry->data)) {
        if (entry) {
            entry->valid = 0;
        }

        return 0;
    }

    entry->valid = 1;
    entry->dirty = 0;
    block_cache_copy((uint8_t*)buffer, entry->data);
    return 1;
}

static int block_cache_write_sector_locked(BlockDevice* device, uint64_t lba, const void* buffer) {
    BlockCacheEntry* entry = block_cache_get_slot_locked(device, lba);

    if (!entry) {
        return 0;
    }

    block_cache_copy(entry->data, (const uint8_t*)buffer);
    entry->device = device;
    entry->lba = lba;
    entry->valid = 1;
    entry->dirty = 1;
    return 1;
}

int block_cache_flush(BlockDevice* device) {
    block_cache_acquire();

    for (uint32_t i = 0; i < BLOCK_CACHE_ENTRY_COUNT; i++) {
        BlockCacheEntry* entry = &block_cache[i];

        if (!entry->valid || (device && entry->device != device)) {
            continue;
        }

        if (!block_cache_flush_entry_locked(entry)) {
            block_cache_release();
            return 0;
        }
    }

    block_cache_release();
    return 1;
}

int block_cache_invalidate_device(BlockDevice* device) {
    if (!device) {
        return 0;
    }

    block_cache_acquire();

    for (uint32_t i = 0; i < BLOCK_CACHE_ENTRY_COUNT; i++) {
        BlockCacheEntry* entry = &block_cache[i];

        if (entry->valid && entry->device == device && !block_cache_flush_entry_locked(entry)) {
            block_cache_release();
            return 0;
        }
    }

    for (uint32_t i = 0; i < BLOCK_CACHE_ENTRY_COUNT; i++) {
        if (block_cache[i].device == device) {
            block_cache[i].valid = 0;
            block_cache[i].dirty = 0;
        }
    }

    block_cache_release();
    return 1;
}

int block_read(BlockDevice* device, uint64_t lba, uint32_t count, void* buffer) {
    if (!device || !device->read || !buffer) {
        return 0;
    }

    if (count == 0) {
        return 1;
    }

    if (lba >= device->sector_count || count > device->sector_count - lba) {
        return 0;
    }

    if (device->type != BLOCK_DEVICE_PHYSICAL || device->sector_size != BLOCK_CACHE_SECTOR_SIZE) {
        return block_schedule_read(device, lba, count, buffer);
    }

    block_cache_acquire();
    uint8_t* output = (uint8_t*)buffer;

    for (uint32_t i = 0; i < count; i++) {
        if (!block_cache_read_sector_locked(device, lba + i, &output[i * BLOCK_CACHE_SECTOR_SIZE])) {
            block_cache_release();
            return 0;
        }
    }

    block_cache_release();
    return 1;
}

int block_write(BlockDevice* device, uint64_t lba, uint32_t count, const void* buffer) {
    if (!device || !device->write || !buffer) {
        return 0;
    }

    if (count == 0) {
        return 1;
    }

    if (lba >= device->sector_count || count > device->sector_count - lba) {
        return 0;
    }

    if (device->type != BLOCK_DEVICE_PHYSICAL || device->sector_size != BLOCK_CACHE_SECTOR_SIZE) {
        return block_schedule_write(device, lba, count, buffer);
    }

    block_cache_acquire();
    const uint8_t* input = (const uint8_t*)buffer;

    for (uint32_t i = 0; i < count; i++) {
        if (!block_cache_write_sector_locked(device, lba + i, &input[i * BLOCK_CACHE_SECTOR_SIZE])) {
            block_cache_release();
            return 0;
        }
    }

    block_cache_release();
    return 1;
}

void block_register_device(BlockDevice* device) {
    if (!device) {
        return;
    } 

    if (block_device_count >= MAX_BLOCK_DEVICES) {
        return;
    }

    block_devices[block_device_count++] = device;
}

int block_unregister_device(BlockDevice* device) {
    if (!device) {
        return 0;
    }
    
    for (uint32_t i = 0; i < block_device_count; i++) {
        if (block_devices[i] != device) {
            continue;
        }

        if (!block_cache_invalidate_device(device)) {
            return 0;
        }

        for (uint32_t j = i; j + 1 < block_device_count; j++) {
            block_devices[j] = block_devices[j + 1];
        }

        block_devices[--block_device_count] = 0;
        return 1;
    }

    return 0;
}

uint32_t block_get_device_count(void) {
    return block_device_count;
}

BlockDevice* block_get_device(uint32_t index) {
    return index < block_device_count ? block_devices[index] : 0;
}
