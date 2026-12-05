#include "engine/vk/vk_device.h"
#include <alloca.h>
#include <cstdio>
#include <vulkan/vulkan_core.h>

#include "core/error.h"
#include "engine/vk/vk_memory.h"
#include "engine/vk/vk_queue.h"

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
    
    // Create queue information
    VulkanQueueFamilies vkQFamilies = adapter->find_queue_familes(surface);
    uint32_t families[] = { 
        vkQFamilies.graphics, 
        vkQFamilies.transfer, 
        vkQFamilies.present, 
        vkQFamilies.compute };
    std::vector<VkDeviceQueueCreateInfo> q_infos{};
    float priority = 1.0f;

    for (uint32_t family : families)
    {
        uint8_t added = 0;
        // Check if we've already added this family
        for (VkDeviceQueueCreateInfo info : q_infos)
        {
            if (info.queueFamilyIndex == family)
            {
                added = 1;
                break;
            } 
        }
        if (added)
            continue;

        // Create the information for this family
        VkDeviceQueueCreateInfo f_info{};
        f_info.sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        f_info.queueFamilyIndex = family;
        f_info.queueCount = 1;
        f_info.pQueuePriorities = &priority;
        q_infos.push_back(f_info);
    }

    // The requirements that were specified for this device
    VulkanAdapterRequirements& adapter_requirements = adapter->requirements();


    VkDeviceCreateInfo dev_info{};
    dev_info.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    // Features work around
    dev_info.pNext = &adapter_requirements.required_features.feat11;
    dev_info.pEnabledFeatures = nullptr;;
    // 
    dev_info.queueCreateInfoCount = q_infos.size();
    dev_info.pQueueCreateInfos = q_infos.data();

    VkResult res = vkCreateDevice( adapter->handle(), &dev_info, nullptr, &m_handle );
    if (res != VK_SUCCESS)
    {
        throw EngineException(ENGINE_ERROR_VULKAN, "Failed to create vulkan device\n");
    }
    m_alloc = new VulkanMemoryAllocator( this );
}


Rc<VulkanBuffer> VulkanDevice::create_buffer(const VulkanBufferCreateInfo *info)
{
    return new VulkanBuffer( this, info, m_alloc );
}


VulkanDevice::~VulkanDevice()
{
    delete m_alloc;

    vkDestroyDevice( m_handle, nullptr );
}
