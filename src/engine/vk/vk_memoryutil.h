#ifndef VKMEMUTIL_H
#define VKMEMUTIL_H

#include "core/assert.h"
#include "vulkan/vk_mem_alloc.h"
#include "engine/vk/vk_memory.h"

static VmaAllocationCreateInfo to_vma_alloc_cinfo( VulkanMemoryFlags flags )
{

    Assert((flags & (
                      VULKAN_MEMORY_DEVICE_ONLY_BIT    |
                      VULKAN_MEMORY_HOST_TO_DEVICE_BIT |
                      VULKAN_MEMORY_DEVICE_TO_HOST_BIT
                     )
            ) != 0
            && "Must specifiy a memory direction and location flag\n"
    );


    Assert( (flags & 
                (VULKAN_MEMORY_DEVICE_ONLY_BIT |  
                 VULKAN_MEMORY_DEVICE_TO_HOST_BIT)) != 0 
            && "DEVICE_ONLY cannot be combined with DEVICE_HOST transfer"
          );
    
    Assert( (flags & 
                (VULKAN_MEMORY_DEVICE_ONLY_BIT |  
                 VULKAN_MEMORY_MAPPED_BIT)) != 0 
            && "Cannot map device-only memory"
          );
    

    VmaAllocationCreateInfo info{};
    info.usage = VMA_MEMORY_USAGE_AUTO; // how does this work?
    
    if (flags & VULKAN_MEMORY_DEVICE_ONLY_BIT)
    {
        info.usage = VMA_MEMORY_USAGE_AUTO_PREFER_DEVICE;
        info.requiredFlags = VK_MEMORY_PROPERTY_DEVICE_LOCAL_BIT;
    }

    if (flags & VULKAN_MEMORY_HOST_TO_DEVICE_BIT)
        info.flags |= VMA_ALLOCATION_CREATE_HOST_ACCESS_SEQUENTIAL_WRITE_BIT;
    if (flags & VULKAN_MEMORY_DEVICE_TO_HOST_BIT)
        info.flags |= VMA_ALLOCATION_CREATE_HOST_ACCESS_RANDOM_BIT;
    if (flags & VULKAN_MEMORY_MAPPED_BIT)
        info.flags |= VMA_ALLOCATION_CREATE_MAPPED_BIT;
    if (flags & VULKAN_MEMORY_DEDICATED_BIT)
        info.flags |= VMA_ALLOCATION_CREATE_DEDICATED_MEMORY_BIT;



    return info;
}



#endif
