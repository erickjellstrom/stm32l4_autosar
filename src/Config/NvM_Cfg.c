#include "NvM_Cfg.h"

NvM_BootBlockType NvM_BootBlock;
static const NvM_BootBlockType bootDefault = { 0u };

const NvM_BlockDescriptorType NvM_BlockDescriptor[NVM_NUM_BLOCKS] = {
    { sizeof(NvM_BootBlockType), &NvM_BootBlock, &bootDefault },
};