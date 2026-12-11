#include "engine/vk/vk_device.h"
#include <memory>
#include <vulkan/vulkan_core.h>

#include "core/error.h"
#include "core/defs.h"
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
: m_instance(instance), m_adapter(adapter), m_surface(surface)
{
    
    // Create queue information
    VulkanQueueFamilies vkQFamilies = adapter->find_queue_familes(surface);
    m_queue_families = vkQFamilies;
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
    // Extensions
    const char* extension_names[] = { 
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_EXT_SHADER_OBJECT_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_BUFFER_EXTENSION_NAME,
        VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME,
        VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME
    };
    dev_info.ppEnabledExtensionNames = extension_names;
    dev_info.enabledExtensionCount = 6;

    VkResult res = vkCreateDevice( adapter->handle(), &dev_info, nullptr, &m_handle );
    if (res != VK_SUCCESS)
    {
        throw EngineException(ENGINE_ERROR_VULKAN, "Failed to create vulkan device\n");
    }
    populate_functions();
    query_swapchain_support();

    m_alloc = new VulkanMemoryAllocator( this );
}

void VulkanDevice::populate_functions()
{
    m_pfn.CreateShadersEXT = 
        (PFN_vkCreateShadersEXT)vkGetDeviceProcAddr(m_handle, "vkCreateShadersEXT");
    m_pfn.DestroyShadersEXT = 
        (PFN_vkDestroyShaderEXT)vkGetDeviceProcAddr(m_handle, "vkDestroyShaderEXT");
    m_pfn.CmdBindShadersEXT = 
        (PFN_vkCmdBindShadersEXT)vkGetDeviceProcAddr(m_handle, "vkCmdBindShadersEXT");
}


Rc<VulkanBuffer> VulkanDevice::create_buffer(const VulkanBufferCreateInfo *info)
{
    return new VulkanBuffer( this, info, m_alloc );
}

Rc<VulkanImage> VulkanDevice::create_image(VkImageCreateInfo *info)
{
    // There has to be another way
    Rc<VulkanDevice> dev = Rc<VulkanDevice>( this );
    Rc<VulkanMemoryAllocator> alloc = Rc<VulkanMemoryAllocator>(m_alloc);
    return new VulkanImage( dev, alloc, info );
}

void VulkanDevice::query_swapchain_support()
{
    VkPhysicalDevice phys_device = m_adapter->handle();
    vkGetPhysicalDeviceSurfaceCapabilitiesKHR( 
            phys_device, 
            m_surface, 
            &m_swapchain_support.surface_capabilities );

    uint32_t format_count = 0;
    vkGetPhysicalDeviceSurfaceFormatsKHR( phys_device, m_surface, &format_count, nullptr );

    if (format_count <= 0)
    {
        throw EngineException( ENGINE_ERROR_VULKAN, "Chosen device supports no swapchain formats");
    }
    
    m_swapchain_support.formats.resize(format_count);
    vkGetPhysicalDeviceSurfaceFormatsKHR( 
            phys_device, 
            m_surface, 
            &format_count, 
             m_swapchain_support.formats.data() );

    uint32_t present_count = 0;
    vkGetPhysicalDeviceSurfacePresentModesKHR( phys_device, m_surface, &present_count, nullptr );
    if (present_count <= 0)
    {
        throw EngineException( ENGINE_ERROR_VULKAN, "Chosen device supports no swapchain present modes");
    }

    m_swapchain_support.present_modes.resize(present_count);
    vkGetPhysicalDeviceSurfacePresentModesKHR( 
            phys_device, 
            m_surface, 
            &present_count, 
            m_swapchain_support.present_modes.data() );

}


void VulkanDevice::create_swapchain( VkExtent2D extent,  VkPresentModeKHR preferred_present )
{
    // Select presentation mode
    bool present_chosen = false;
    for ( uint32_t i = 0; i < m_swapchain_support.present_modes.size(); ++i )
    {
        if ( m_swapchain_support.present_modes[i] == preferred_present)
        {
            m_swapchain.present_mode = preferred_present;
            present_chosen = true;
            break;
        }
    }
    if (!present_chosen)
    {
        // Fall back to FIFO mode
        m_swapchain.present_mode = VK_PRESENT_MODE_FIFO_KHR;
    }

    // Select surface format 
    bool format_chosen = false;
    for ( uint32_t i = 0; i < m_swapchain_support.formats.size(); ++i )
    {
        VkSurfaceFormatKHR fmt = m_swapchain_support.formats[i]; 
        if (fmt.format == VK_FORMAT_B8G8R8A8_SRGB && 
            fmt.colorSpace == VK_COLOR_SPACE_SRGB_NONLINEAR_KHR)
        {
            m_swapchain.format = fmt;
            format_chosen = true;
            break;
        }
    }

    if (!format_chosen)
    {
        // Fall back to whatever the first one is?
        m_swapchain.format = m_swapchain_support.formats[0];
    }

    // Select composite alpha

    // Clamp the input extent to match support
    VkExtent2D min_extent = m_swapchain_support.surface_capabilities.minImageExtent;
    VkExtent2D max_extent = m_swapchain_support.surface_capabilities.maxImageExtent;
    m_swapchain.extent = 
    {
        .width = CLAMP(
                extent.width,
                min_extent.width,
                max_extent.width),

        .height = CLAMP(
                extent.height,
                min_extent.height,
                max_extent.height
                )
    };

    VkSwapchainCreateInfoKHR info{};
    info.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR;
    info.surface = m_surface;
    info.clipped = VK_TRUE;
    info.presentMode = m_swapchain.present_mode;
    info.compositeAlpha = VK_COMPOSITE_ALPHA_OPAQUE_BIT_KHR;
    info.preTransform = m_swapchain_support.surface_capabilities.currentTransform;
    info.oldSwapchain = m_swapchain.handle; // Initial creation, is already NULL
    // Request 1 more than the minimum so that we dont have to wait for the driver
    // to begin rendering the next frame
    info.minImageCount = m_swapchain_support.surface_capabilities.minImageCount + 1;
    info.imageFormat = m_swapchain.format.format;
    info.imageUsage = VK_IMAGE_USAGE_COLOR_ATTACHMENT_BIT;
    info.imageColorSpace = m_swapchain.format.colorSpace;
    info.imageExtent = m_swapchain.extent;
    info.imageArrayLayers = 1;
    
    if (m_queue_families.graphics != m_queue_families.present)
    {
        uint32_t indices[2] = { m_queue_families.graphics, m_queue_families.present };
        // We have to share the image across queue families
        info.imageSharingMode = VK_SHARING_MODE_CONCURRENT;
        info.queueFamilyIndexCount = 2;
        info.pQueueFamilyIndices = indices;
    }
    else
    {
        // Or we dont...
        info.imageSharingMode = VK_SHARING_MODE_EXCLUSIVE;
        info.queueFamilyIndexCount = 0;
        info.pQueueFamilyIndices = nullptr;
    }


    VkResult res = vkCreateSwapchainKHR( m_handle, &info, nullptr, &m_swapchain.handle );
    if (res != VK_SUCCESS)
    {
        throw EngineException(ENGINE_ERROR_VULKAN, "Failed to create vulkan swapchain");
    } 

    // Fetch images
    uint32_t image_count = 0;
    vkGetSwapchainImagesKHR(m_handle, m_swapchain.handle, &image_count, nullptr);
    m_swapchain.image_handles.resize(image_count);
    vkGetSwapchainImagesKHR(m_handle, m_swapchain.handle, &image_count, m_swapchain.image_handles.data());

    // Create image views
    m_swapchain.image_views.resize(image_count);
    VkImageViewCreateInfo view_info{};
    view_info.sType = VK_STRUCTURE_TYPE_IMAGE_VIEW_CREATE_INFO;
    view_info.viewType = VK_IMAGE_VIEW_TYPE_2D;
    view_info.format = m_swapchain.format.format;
    view_info.subresourceRange = 
    {
        .aspectMask = VK_IMAGE_ASPECT_COLOR_BIT,
        .baseMipLevel = 0,
        .levelCount = 1,
        .baseArrayLayer = 0,
        .layerCount = 1
    };
    view_info.components = {
        .r = VK_COMPONENT_SWIZZLE_IDENTITY,
        .g = VK_COMPONENT_SWIZZLE_IDENTITY,
        .b = VK_COMPONENT_SWIZZLE_IDENTITY,
        .a = VK_COMPONENT_SWIZZLE_IDENTITY
    };
    for (uint32_t i = 0; i < image_count; i++)
    {
        view_info.image = m_swapchain.image_handles[i];
        vkCreateImageView(m_handle, &view_info, nullptr, &m_swapchain.image_views[i]);
    }

    DebugPrint("[Vulkan]: Vulkan swapchain created\n");
}


void VulkanDevice::destroy_swapchain()
{
    // Destroy image views
    for (VkImageView& view : m_swapchain.image_views){
        vkDestroyImageView(m_handle, view, nullptr);
    }
    vkDestroySwapchainKHR(m_handle, m_swapchain.handle, nullptr);
}

VulkanDevice::~VulkanDevice()
{
    delete m_alloc;
    
    destroy_swapchain();
    DebugPrint("[Vulkan]: Vulkan swapchain destroyed\n");
    vkDestroyDevice( m_handle, nullptr );
    DebugPrint("[Vulkan]: Vulkan device destroyed\n");
}



