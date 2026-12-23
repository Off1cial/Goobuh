#include <utility>

#define VMA_IMPLEMENTATION 

#include "vk/vk_memory.h"
#include "engine/vk/vk_instance.h"
#include "engine/vk/vk_memoryutil.h"
#include "core/error.h"
#include "vulkan/vk_mem_alloc.h"

#include "engine/vk/vk_device.h"
#include <vulkan/vulkan_core.h>


VulkanMemoryAllocator::VulkanMemoryAllocator( VulkanDevice *device )
    : m_device(device)
{
    VmaAllocatorCreateInfo create_info{};
    
    Assert( device->handle() != VK_NULL_HANDLE );
    Assert( device->adapter()->handle() != VK_NULL_HANDLE );
    Assert( device->instance()->handle() != VK_NULL_HANDLE );

    create_info.device = device->handle();
    create_info.physicalDevice = device->adapter()->handle();
    create_info.instance = device->instance()->handle();
    create_info.vulkanApiVersion = VK_API_VERSION_1_4;
    

    VkResult res = vmaCreateAllocator( &create_info, &m_allocator );

    if (res != VK_SUCCESS)
        throw EngineException(ENGINE_ERROR_VULKAN, "Failed to create vma allocator");
}


void VulkanMemoryAllocator::free( VulkanMemory& memory )
{
    // TODO: I dont even need this yet, I use AMD VMA
    return; 
}



VulkanMemoryAllocator::~VulkanMemoryAllocator()
{
    vmaDestroyAllocator( m_allocator );
}




