#ifndef VKQUEUE_H
#define VKQUEUE_H



#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "core/util/rc.h"

class VulkanCommandList;


typedef enum {
    VULKAN_QUEUE_GRAPHICS = 0,
    VULKAN_QUEUE_TRANSFER = 1,
    VULKAN_QUEUE_COUNT
} VulkanQueueType;

struct VulkanQueueFamilies
{
    uint32_t graphics = UINT32_MAX;
    uint32_t transfer = UINT32_MAX;
    uint32_t present = UINT32_MAX;
    uint32_t compute = UINT32_MAX;
};

struct VulkanSubmitInfo
{
    Rc<VulkanCommandList> cmdlist;
    // Swapchain acquire/present
    VkSemaphore wait_binary = VK_NULL_HANDLE;
    VkSemaphore signal_binary = VK_NULL_HANDLE;
    // Everything else uses queue timeline semaphores
};







#endif
