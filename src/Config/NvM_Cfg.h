#ifndef NVM_CFG_H
#define NVM_CFG_H
#include "Std_Types.h"

#define NVM_FLASH_PAGE_A   0x080FF000u
#define NVM_FLASH_PAGE_B   0x080FF800u

#define NVM_NUM_BLOCKS     1u
#define NVM_MAX_BLOCK_LEN  64u        /* must be >= every block length */

#define NVM_BLOCK_ID_BOOT  0u

typedef struct {
    uint16       length;
    void        *ramMirror;
    const void  *romDefault;          /* used when nothing valid is in flash */
} NvM_BlockDescriptorType;

extern const NvM_BlockDescriptorType NvM_BlockDescriptor[NVM_NUM_BLOCKS];

/* --- block contents --- */
typedef struct { uint32 bootCount; } NvM_BootBlockType;
extern NvM_BootBlockType NvM_BootBlock;

#endif