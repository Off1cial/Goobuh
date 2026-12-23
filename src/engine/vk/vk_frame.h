#ifndef VKFRAME_H
#define VKFRAME_H

#include <vector>

#include <vulkan/vulkan.h>

#include "core/util/rc.h"
#include "engine/vk/vk_cmdpool.h"
#include "engine/vk/vk_cmdlist.h"

class VulkanDevice;
class VulkanCommandList;

struct VulkanFrame
{

    explicit VulkanFrame(VulkanDevice *device) : pool(device) {}
    
    VulkanCommandPool pool;
    std::vector<Rc<VulkanCommandList>> lists;
    VkSemaphore image_available = VK_NULL_HANDLE;
    uint64_t graphics_value = 0; // timeline value of last submit
};


#endif
