#ifndef VKDEVICE_H
#define VKDEVICE_H

#include <memory>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_adapter.h"
#include "engine/vk/vk_buffer.h"
#include "engine/vk/vk_descriptor.h"
#include "engine/vk/vk_memory.h"
#include "engine/vk/vk_queue.h"
#include "engine/vk/vk_swapchain.h"
#include "engine/vk/vk_instance.h"


typedef struct VulkanQueueFamilies VulkanQueueFamilies;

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
    
    PFN_vkCmdSetPolygonModeEXT CmdSetPolygonModeExt = nullptr;
    PFN_vkCmdSetRasterizationSamplesEXT CmdSetRasterizationSamplesEXT = nullptr;
    PFN_vkCmdSetSampleMaskEXT CmdSetSampleMask = nullptr;
    PFN_vkCmdSetAlphaToCoverageEnableEXT CmdSetAlphaToCoverageEnableEXT = nullptr;
    PFN_vkCmdSetColorBlendEnableEXT CmdSetColorBlendEnableEXT = nullptr;
    PFN_vkCmdSetColorWriteMaskEXT CmdSetColorWriteMaskEXT =  nullptr;
    PFN_vkCmdSetVertexInputEXT CmdSetVertexInputEXT = nullptr;

    PFN_vkCmdSetDepthClampEnableEXT CmdSetDepthClampEnableEXT = nullptr;
    PFN_vkCmdSetAlphaToOneEnableEXT CmdSetAlphaToOneEnableEXT = nullptr;
    PFN_vkCmdSetLogicOpEnableEXT CmdSetLogicOpEnableEXT = nullptr;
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

    VulkanSwapchain& swapchain() {
        return m_swapchain;
    }

    const VulkanDeviceFunctions& functions() const {
        return m_pfn;
    }

    const VulkanDeviceQueueSet& queues() const {
        return m_queues;
    }

    VulkanQueue& graphics_queue() {
        return *m_graphics_queue;
    }
    
    Rc<VulkanDescriptorPool> create_descriptor_pool();
    Rc<VulkanBuffer> create_buffer( const VulkanBufferCreateInfo* info );     
    Rc<VulkanImage> create_image( VkImageCreateInfo* info );
    void create_swapchain( VkExtent2D extent, VkPresentModeKHR preferred_present);

private:

    void populate_functions();

    void create_queue_info(VkSurfaceKHR surface, VkDeviceCreateInfo *info ); // initialisation
    VulkanDeviceQueue get_queue( uint32_t family, uint32_t index ) const;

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

    std::unique_ptr<VulkanQueue> m_graphics_queue = nullptr;
};

#endif
