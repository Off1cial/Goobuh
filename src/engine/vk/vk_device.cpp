#include "engine/vk/vk_device.h"
#include <vulkan/vulkan_core.h>

#include "core/error.h"

void VulkanDevice::wait_for_idle()
{
    vkDeviceWaitIdle(m_handle);
}

VulkanDeviceQueue VulkanDevice::get_queue( uint32_t family, uint32_t index ) const
{
    VkQueue handle = VK_NULL_HANDLE;
    vkGetDeviceQueue( m_handle, family, index, &handle );
    if (handle == VK_NULL_HANDLE)
        throw EngineException( ENGINE_ERROR_VULKAN, "Failed to find device queue F%d, I%d\n", family, index);

    VulkanDeviceQueue res;
    res.handle = handle;
    res.family = family;
    res.index = index;
    return res;
}



VulkanDevice::VulkanDevice( Rc<VulkanInstance>& instance, Rc<VulkanAdapter>& adapter, VkSurfaceKHR surface )
: m_instance(instance), m_adapter(adapter)
{
    VulkanQueueFamilies families = m_adapter->find_queue_familes( surface );

}
