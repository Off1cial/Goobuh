#include "engine/vk/vk_buffer.h"
#include "engine/vk/vk_device.h"

#include "vulkan/vk_mem_alloc.h"
#include "engine/vk/vk_memory.h"
#include "vulkan/vk_mem_alloc.h"
#include "engine/vk/vk_memoryutil.h"

#include "core/error.h"

VulkanBuffer::VulkanBuffer( 
        VulkanDevice *device, 
        const VkBufferCreateInfo *info ,
        VulkanMemoryAllocator *allocator        
        )
    : m_device(device),
      m_alloc(allocator)
{
    if (!device){
        throw EngineException( 
                ENGINE_ERROR_VULKAN, 
                "VulkanBuffer failed to construct, device is NULL");
    }
        
    VmaAllocationCreateInfo alloc_cinfo{};
    alloc_cinfo.usage = VMA_MEMORY_USAGE_AUTO;

/*
    vmaCreateBuffer(
            m_alloc->vma_allocator(), 
            info, 
            &alloc_cinfo, 
            &m_handle.handle,
            &m_handle.memory,
            nullptr);
        */

}

VulkanBuffer::~VulkanBuffer()
{
    // Using VMA allocation..
    
    if (!m_handle)
        return;

    vmaDestroyBuffer(
            m_alloc->vma_allocator(),
            m_handle.handle,
            m_handle.memory.allocation
            );
}


