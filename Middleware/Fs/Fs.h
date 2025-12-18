#ifndef __FS_H__
#define __FS_H__

#include <stddef.h>
#include <stdint.h>

#define FS_SIZE    2048

typedef enum {
    FS_OK,
    FS_IO_ERROR,
    FS_BUFF_NULL_ERROR,
    FS_BUFF_SIZE_ERROR,
} FsStatus;

FsStatus fsRead(uint32_t file, uint8_t *buff, size_t size);
FsStatus fsWrite(uint32_t file, uint8_t *buff, size_t *size);

#endif