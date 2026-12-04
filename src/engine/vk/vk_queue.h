#ifndef VKQUEUE_H
#define VKQUEUE_H

#include "core/defs.h"

struct VulkanQueueFamilies
{
    uint32_t graphics = UINT32_MAX;
    uint32_t transfer = UINT32_MAX;
    uint32_t present = UINT32_MAX;
    uint32_t compute = UINT32_MAX;
};




#endif
