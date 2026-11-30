#include "engine/vk/vk_device.h"
#include <vulkan/vulkan_core.h>


void VulkanDevice::wait_for_idle()
{
    vkDeviceWaitIdle(m_handle);
}

VulkanDeviceQueue get_queue();
