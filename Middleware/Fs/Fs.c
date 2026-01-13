#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>
#include <string.h>

#include "Fs.h"
#include "FsInternal.h"

/*
 * File system - is a table of fixed size items.
 * The item represent a standalone file. 
 * The items structure described below:
 * 
 * The filesystem minimum read/write unit is optimized to match the smallest write unit of the STM32G MCU series (8 bytes).
 * - Headr:
 *          CRC
 *          Size
 *           
 * - File payload
 */

#ifndef FS_STORAGE_SIZE || (FS_STORAGE_SIZE < FS_SLOT_SIZE)
#error  "FS_STORAGE_SIZE must be defined and >= FS_SLOT_SIZE"
#endif
/*
 * 
 */

#define FS_SLOT_SIZE     128
#define FS_HEADR_SIZE    sizeof(struct FsFile)
#define FS_FILE_SIZE     (FS_SLOT_SIZE - FS_HEADR_SIZE)

#define FS_FILE_OFFSET(FILE_NAME)    (FILE_NAME * FS_SLOT_SIZE)



struct FsFile {
    uint16_t crc;
    uint16_t size;
    uint8_t payload[];
};

static const uint32_t fsFileCnt = FS_STORAGE_SIZE / FS_SLOT_SIZE;
static FsCb fsCb;
static bool fsIsInit = false;

FsStatus fsInit(FsCb cb)
{
    if (cb.fsRead == NULL) {
        return FS_CB_READ_NULL_ERROR;        
    }
    if (cb.fsWrite == NULL) {
        return FS_CB_WRITE_NULL_ERROR;
    }
    fsIsInit = true;
    fsCb = cb;
    return FS_OK;
}

FsStatus fsIsFileExist(FileName fileName)
{
    if (fsIsInit == false) {
        return FS_NOT_INIT_ERROR;
    }
    if (fileName >= fsFileCnt) {
        return FS_NAME_OUT_OF_RANGE;
    }

    const struct FsFile file;// = (const struct FsFile *)()
    memcpy(&file, FS_FILE_OFFSET(fileName), sizeof(struct FsFile));
}

FsStatus fsOpen(FileName fileName, FsFile *file)
{
    if (!file) {
        return FS_FILE_NULL_ERROR;
    }
}