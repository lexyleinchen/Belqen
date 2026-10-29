#ifndef PERMISSIONS_H
#define PERMISSIONS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PERMISSION_READ 4
#define PERMISSION_WRITE 2
#define PERMISSION_EXECUTE 1

uint32_t permission_access(uint32_t uid, uint32_t gid, const char* path);

int permission_set(const char* path, uint32_t uid, uint32_t gid, uint16_t mode);

void permission_remove(const char* path);

int permission_change_mode(uint32_t caller_uid, const char* path, uint16_t mode);

int permission_change_owner(uint32_t caller_uid, const char* path, uint32_t uid, uint32_t gid);

int permission_set_if_missing(const char* path, uint32_t uid, uint32_t gid, uint16_t mode);

#ifdef __cplusplus
}
#endif

#endif // PERMISSIONS_H