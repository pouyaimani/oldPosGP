#ifndef _SDKFILE_H
#define _SDKFILE_H

enum SDK_FILE_RSLT
{
    SDK_FILE_NONE = SDK_SYS_RET_ERR_MAX + (-5),                     
    SDK_FILE_CRCERR = SDK_SYS_RET_ERR_MAX + (-4),                   
    SDK_FILE_ERROR = SDK_SYS_RET_ERR_MAX + (-3),                    
    SDK_FILE_SEEK_ERROR = SDK_SYS_RET_ERR_MAX + (-2),               
    SDK_FILE_EOF = SDK_SYS_RET_ERR_MAX + (-1),                      
    SDK_FILE_OK = 100 + (1)                         
};


typedef enum
{
    FILEOPEN_R,     
    FILEOPEN_W,     
    FILEOPEN_A,     

    FILEOPEN_RR,    
    FILEOPEN_WW,    
    FILEOPEN_AA,    
} FILE_OPEN_MODE;

extern bool sdkFileIsExist(char *pasFile);

extern s32 sdkFileCreate(const char *filename, u32 len, u8 initValue);

extern s32 sdkFileRead(char *pasFile, u8 *pheDest, u32 siStart, u32 *psiDestLen);

extern s32 sdkFileWrite(char *pasFile, u8 *pheSrc, u32 siSrcLen);

extern s32 sdkFileAppend(char *pasFile, u8 *pheSrc, u32 siSrcLen);

extern s32 sdkFileInsert(char *pasFile, u8 *pheSrc, u32 siStart, u32 siSrclen);

extern s32 sdkFileDel(char *pasFile);

extern u32 sdkFileGetSize(char *pasFile);

extern s32 sdkFileGetFreeSpace(u32 *freeSpace);

extern bool sdkFileFlashErr();

extern void sdkFileRecoveryFlash();

#endif
