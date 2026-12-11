#ifndef VKDEVICE_H
#define VKDEVICE_H

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_instance.h"
#include "engine/vk/vk_adapter.h"
#include "engine/vk/vk_buffer.h"
#include "engine/vk/vk_descriptor.h"
#include "engine/vk/vk_memory.h"
#include "engine/vk/vk_swapchain.h"


struct VulkanDeviceQueue
{
    VkQueue handle = VK_NULL_HANDLE;
    uint32_t family = UINT32_MAX;
    uint32_t index = UINT32_MAX;

    void wait_for_idle(){ vkQueueWaitIdle(handle); }
};


struct VulkanDeviceQueueSet
{
    VulkanDeviceQueue graphics;
    VulkanDeviceQueue transfer;
};

struct VulkanDeviceFunctions{
    PFN_vkCreateShadersEXT CreateShadersEXT = nullptr;
    PFN_vkDestroyShaderEXT DestroyShadersEXT = nullptr;
    PFN_vkCmdBindShadersEXT CmdBindShadersEXT = nullptr;
};

// Vulkan logical device
class VulkanDevice : public RcObject
{
public:
    VulkanDevice(
            Rc<VulkanInstance>& instance,
            Rc<VulkanAdapter>&  adapter,
            VkSurfaceKHR surface
            );

    ~VulkanDevice();

    
    void wait_for_idle();

    VkDevice handle() const {
        return m_handle;
    }

    Rc<VulkanInstance> instance() const {
        return m_instance;
    }

    Rc<VulkanAdapter> adapter() const {
        return m_adapter;
    }

    const VulkanDeviceFunctions& functions() const {
        return m_pfn;
    }

    const VulkanDeviceQueueSet& queues() const {
        return m_queues;
    }
    
    Rc<VulkanDescriptorPool> create_descriptor_pool();
    Rc<VulkanBuffer> create_buffer( const VulkanBufferCreateInfo* info );     
    Rc<VulkanImage> create_image( VkImageCreateInfo* info );
    void create_swapchain( VkExtent2D extent, VkPresentModeKHR preferred_present);

private:

    void populate_functions();

    void create_queue_info(VkSurfaceKHR surface, VkDeviceCreateInfo *info ); // initialisation

    void query_swapchain_support();
    void destroy_swapchain();

private:
    VkDevice m_handle = VK_NULL_HANDLE;
    VkSurfaceKHR m_surface = VK_NULL_HANDLE;
    
    VulkanDeviceFunctions m_pfn{};

    VulkanSwapchainSupport m_swapchain_support;
    VulkanSwapchain m_swapchain{};


    VulkanMemoryAllocator* m_alloc = nullptr;

    Rc<VulkanInstance> m_instance;
    Rc<VulkanAdapter> m_adapter;

    VulkanDeviceQueueSet m_queues{};
    VulkanQueueFamilies m_queue_families{}; 
    VulkanDeviceQueue get_queue( uint32_t family, uint32_t index ) const;

};

#endif
