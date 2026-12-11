#include "engine/vk/vk_buffer.h"
#include "engine/vk/vk_device.h"

#include "vulkan/vk_mem_alloc.h"
#include "engine/vk/vk_memory.h"
#include "vulkan/vk_mem_alloc.h"
#include "engine/vk/vk_memoryutil.h"

#include "core/error.h"

VulkanBuffer::VulkanBuffer(
    VulkanDevice *device,
    const VulkanBufferCreateInfo *info,
    VulkanMemoryAllocator *allocator
)
    : m_device(device), m_alloc(allocator)
{
    Assert( device );
    Assert( allocator );

    VkBufferCreateInfo vkbuffinfo{};
    vkbuffinfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
    vkbuffinfo.usage = info->usage;
    vkbuffinfo.size = info->size;

    VmaAllocationCreateInfo alloc_info = to_vma_alloc_cinfo(info->memflags);
    
    vmaCreateBuffer(
        allocator->vma_allocator(),
        &vkbuffinfo,
        &alloc_info,
        &m_handle.handle,
        &m_handle.memory.allocation,
        &m_handle.memory.info
    );

    DebugPrint("[Vulkan]: Buffer created\n");
}

VulkanBuffer::~VulkanBuffer()
{
    if (!m_handle)
        return;

    vmaDestroyBuffer(m_alloc->vma_allocator(), m_handle.handle, m_handle.memory.allocation);
    DebugPrint("[Vulkan]: Buffer destroyed\n");
}
