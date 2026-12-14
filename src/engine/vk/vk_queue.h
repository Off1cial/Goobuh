#ifndef VKQUEUE_H
#define VKQUEUE_H

#include "core/defs.h"
#include "core/util/rc.h"

#include <vulkan/vulkan.h>

class VulkanCommandList;

struct VulkanSubmitInfo{
    Rc<VulkanCommandList> cmdlist;
    VkSemaphore wait_sync;
    VkSemaphore wake_sync;
};



struct VulkanQueueFamilies
{
    uint32_t graphics = UINT32_MAX;
    uint32_t transfer = UINT32_MAX;
    uint32_t present = UINT32_MAX;
    uint32_t compute = UINT32_MAX;
};




#endif
