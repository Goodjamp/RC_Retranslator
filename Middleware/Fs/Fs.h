#ifndef __FS_H__
#define __FS_H__

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>

#define FS_SIZE    2048

typedef enum {
    FS_OK,
    FS_NOT_INIT_ERROR,
    FS_NAME_OUT_OF_RANGE,
    FS_IO_ERROR,
    FS_FILE_NULL_ERROR,
    FS_BUFF_NULL_ERROR,
    FS_BUFF_SIZE_ERROR,
    FS_CB_WRITE_NULL_ERROR,
    FS_CB_READ_NULL_ERROR,
} FsStatus;

typedef uint32_t FileName;
typedef struct {
    uint16_t read_p;
    uint16_t write_p;
    bool is_durty;
} FsFile;

typedef struct {
    bool (*fsWrite)(uint32_t offset, uint8_t *buff, size_t size);
    bool (*fsGetMemP)(uint32_t offset, uint8_t *buff, size_t size);
} FsCb;

FsStatus fsInit(FsCb cb);
FsStatus fsOpen(FileName fileName,FsFile *file);
FsStatus fsClose(FsFile *file);
FsStatus fsFileSize(FileName fileName);
FsStatus fsIsFileExist(FileName fileName);
FsStatus fsFileDelete(FileName fileName);
FsStatus fsRead(uint32_t file, uint8_t *buff, size_t size);
FsStatus fsWrite(uint32_t file, uint8_t *buff, size_t *size);

#endif