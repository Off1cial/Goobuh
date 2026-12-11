#include "engine/vk/vk_image.h"
#include "core/error.h"
#include "engine/vk/vk_memory.h"
#include "vulkan/vk_mem_alloc.h"
#include <vulkan/vulkan_core.h>


VulkanImage::VulkanImage( Rc<VulkanDevice>& device, Rc<VulkanMemoryAllocator>& allocator, VkImageCreateInfo* info )
    : m_allocator(allocator)
{
    Assert( info );
    


    VmaAllocationCreateInfo allocinfo = {};
    allocinfo.usage = VMA_MEMORY_USAGE_AUTO;
    allocinfo.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    
    VkResult res = vmaCreateImage(
            allocator->vma_allocator(),
            info,
            &allocinfo,
            &m_handle,
            &m_memory.allocation,
            &m_memory.info
            );

    if (res != VK_SUCCESS)
    {
        throw EngineException(ENGINE_ERROR_VULKAN, "Failed to create vulkan image");
    }
}

VulkanImage::~VulkanImage()
{
    DebugPrint("[Vulkan]: image destroyed\n");
    vmaDestroyImage( m_allocator->vma_allocator(), m_handle, m_memory.allocation );
}




VulkanImageView::VulkanImageView( VkImage image_handle, const VkImageViewCreateInfo* info)
{

}
