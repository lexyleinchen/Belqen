#include "permissions.h"
#include "vfs.h"

#define PERMISSION_LOOKUP_ERROR (-1)
#define PERMISSION_LOOKUP_MISSING 0
#define PERMISSION_LOOKUP_OK 1

typedef struct {
    uint32_t uid;
    uint32_t gid;
    uint16_t mode;
} PermissionInfo;

static int permission_normalize_path(const char* path, char* normal_path, uint32_t normal_size) {
    if (!path || path[0] != '/' || !normal_path || normal_size < 2) {
        return 0;
    }

    uint32_t index = 1;
    uint32_t length = 1;
    normal_path[0] = '/';

    while (path[index] != '\0') {
        while (path[index] == '/') {
            index++;
        }

        if (path[index] == '\0') {
            break;
        }

        uint32_t segment_start = index;

        while (path[index] != '\0' && path[index] != '/') {
            index++;
        }

        uint32_t segment_length = index - segment_start;

        if ((segment_length == 1 && path[segment_start] == '.') || (segment_length == 2 && path[segment_start] == '.' && path[segment_start + 1] == '.')) {
            return 0;
        }

        if (length > 1) {
            if (length + 1 >= normal_size) {
                return 0;
            }
            normal_path[length++] = '/';
        }

        if (length + segment_length >= normal_size) {
            return 0;
        }

        for (uint32_t i = 0; i < segment_length; i++) {
            normal_path[length++] = path[segment_start + i];
        }
    }

    normal_path[length] = '\0';
    return 1;
}

static int permission_path_equals(const char* left, const char* right) {
    uint32_t i = 0;

    while (left[i] != '\0' && right[i] != '\0') {
        if (left[i] != right[i]) {
            return 0;
        }

        i++;
    }

    return left[i] == right[i];
}

static int permission_path_is_or_under(const char* path, const char* base) {
    uint32_t index = 0;

    while (base[index] != '\0') {
        if (path[index] != base[index]) {
            return 0;
        }

        index++;
    }

    return path[index] == '\0' || path[index] == '/';
}

static int permission_prepare(const char* path, char* normal, uint32_t normal_size, Filesystem** filesystem, char* relative, uint32_t relative_size) {
    if (!permission_normalize_path(path, normal, normal_size)) {
        return 0;
    }

    return vfs_resolve_path(normal, filesystem, relative, relative_size);
}

static void permission_fallback(const char* normal, int is_directory, PermissionInfo* info) {
    info->uid = 0;
    info->gid = 0;
    info->mode = is_directory ? 0755 : 0644;

    if (permission_path_is_or_under(normal, "/users/belqen")) {
        info->uid = 1000;
        info->gid = 1000;
    }

    if (permission_path_equals(normal, "/temp")) {
        info->mode = 0777;
    }
}

static int permission_lookup(const char* normal, Filesystem* filesystem, const char* relative, PermissionInfo* info) {
    FilesystemPermissionRecord record;
    uint8_t kind = FILESYSTEM_KIND_NONE;
    int result = filesystem_permission_load(filesystem, relative, &record, &kind);

    if (result == FILESYSTEM_RECORD_ERROR) {
        return PERMISSION_LOOKUP_ERROR;
    }

    if (result == FILESYSTEM_RECORD_FOUND) {
        info->uid = record.uid;
        info->gid = record.gid;
        info->mode = record.mode;
        return PERMISSION_LOOKUP_OK;
    }

    if (kind == FILESYSTEM_KIND_NONE) {
        return PERMISSION_LOOKUP_MISSING;
    }

    permission_fallback(normal, kind == FILESYSTEM_KIND_DIRECTORY, info);
    return PERMISSION_LOOKUP_OK;
}

uint32_t permission_access(uint32_t uid, uint32_t gid, const char* path) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if (!permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return 0;
    }

    if (uid == 0) {
        return PERMISSION_READ | PERMISSION_WRITE | PERMISSION_EXECUTE;
    }

    PermissionInfo info;

    if (permission_lookup(normal, filesystem, relative, &info) != PERMISSION_LOOKUP_OK) {
        return 0;
    }

    uint32_t shift = 0;

    if (uid == info.uid) {
        shift = 6;
    }
    else if (gid == info.gid) {
        shift = 3;
    }

    return ((uint32_t)info.mode >> shift) & 7u;
}

int permission_set(const char* path, uint32_t uid, uint32_t gid, uint16_t mode) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if ((mode & (uint16_t)~0777u) != 0 || !permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return 0;
    }

    FilesystemPermissionRecord record;
    record.uid = uid;
    record.gid = gid;
    record.mode = mode;
    return filesystem_permission_store(filesystem, relative, &record);
}

int permission_set_if_missing(const char* path, uint32_t uid, uint32_t gid, uint16_t mode) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if ((mode & (uint16_t)~0777u) != 0 || !permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return 0;
    }

    FilesystemPermissionRecord existing;
    uint8_t kind = FILESYSTEM_KIND_NONE;
    int result = filesystem_permission_load(filesystem, relative, &existing, &kind);

    if (result == FILESYSTEM_RECORD_FOUND) {
        return 1;
    }

    if (result == FILESYSTEM_RECORD_ERROR || kind == FILESYSTEM_KIND_NONE) {
        return 0;
    }

    existing.uid = uid;
    existing.gid = gid;
    existing.mode = mode;
    return filesystem_permission_store(filesystem, relative, &existing);
}

void permission_remove(const char* path) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if (!permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return;
    }

    filesystem_permission_remove(filesystem, relative);
}

int permission_change_mode(uint32_t caller_uid, const char* path, uint16_t mode) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if ((mode & (uint16_t)~0777u) != 0 || !permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return 0;
    }

    PermissionInfo info;

    if (permission_lookup(normal, filesystem, relative, &info) != PERMISSION_LOOKUP_OK) {
        return 0;
    }

    if (caller_uid != 0 && caller_uid != info.uid) {
        return 0;
    }

    FilesystemPermissionRecord record;
    record.uid = info.uid;
    record.gid = info.gid;
    record.mode = mode;
    return filesystem_permission_store(filesystem, relative, &record);
}

int permission_change_owner(uint32_t caller_uid, const char* path, uint32_t uid, uint32_t gid) {
    char normal[VFS_PATH_MAX];
    char relative[VFS_PATH_MAX];
    Filesystem* filesystem = 0;

    if (caller_uid != 0 || !permission_prepare(path, normal, sizeof(normal), &filesystem, relative, sizeof(relative))) {
        return 0;
    }

    PermissionInfo info;

    if (permission_lookup(normal, filesystem, relative, &info) != PERMISSION_LOOKUP_OK) {
        return 0;
    }

    FilesystemPermissionRecord record;
    record.uid = uid;
    record.gid = gid;
    record.mode = info.mode;
    return filesystem_permission_store(filesystem, relative, &record);
}