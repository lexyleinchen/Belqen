#ifndef BLOCK_H
#define BLOCK_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct BlockDevice BlockDevice;
typedef struct BlockRequest BlockRequest;

typedef int (*BlockReadFunc) (
    BlockDevice* device,
    uint64_t lba,
    uint32_t count,
    void* buffer
);

typedef int (*BlockWriteFunc) (
    BlockDevice* device,
    uint64_t lba,
    uint32_t count,
    const void* buffer
);

typedef enum {
    BLOCK_DEVICE_PHYSICAL,
    BLOCK_DEVICE_PARTITION
} BlockDeviceType;

typedef enum {
    BLOCK_REQUEST_READ,
    BLOCK_REQUEST_WRITE
} BlockRequestOperation;

typedef enum {
    BLOCK_REQUEST_IDLE,
    BLOCK_REQUEST_QUEUED,
    BLOCK_REQUEST_ACTIVE,
    BLOCK_REQUEST_COMPLETE
} BlockRequestState;

typedef void (*BlockRequestCompletion) (
    BlockRequest* request,
    int result,
    void* context
);

typedef int (*BlockAsyncSubmitFunc) (
    BlockDevice* device,
    BlockRequest* request
);

struct BlockRequest {
    BlockDevice* device;
    uint64_t lba;
    uint32_t count;
    void* read_buffer;
    const void* write_buffer;
    BlockRequestOperation operation;
    volatile uint8_t state;
    int result;
    BlockRequestCompletion completion;
    void* completion_context;
    BlockRequest* next;
    void* internal_queue;
};

struct BlockDevice {
    uint64_t sector_count;
    uint32_t sector_size;
    BlockDeviceType type;
    BlockReadFunc read;
    BlockWriteFunc write;
    BlockAsyncSubmitFunc submit_async;
    void* driver_data;
};

void block_request_init(BlockRequest* request);

int block_read_async(BlockRequest* request, BlockDevice* device, uint64_t lba, uint32_t count, void* buffer, BlockRequestCompletion completion, void* context);

int block_write_async(BlockRequest* request, BlockDevice* device, uint64_t lba, uint32_t count, void* buffer, BlockRequestCompletion completion, void* context);

void block_request_complete(BlockRequest* request, int result);

int block_cache_flush(BlockDevice* device);

int block_cache_invalidate_device(BlockDevice* device);

int block_read(BlockDevice* device, uint64_t lba, uint32_t count, void* buffer);

int block_write(BlockDevice* device, uint64_t lba, uint32_t count, const void* buffer);

void block_register_device(BlockDevice* device);

int block_unregister_device(BlockDevice* device);

uint32_t block_get_device_count(void);

BlockDevice* block_get_device(uint32_t index);

#ifdef __cplusplus
}
#endif

#endif // BLOCK_H