#ifndef VKBUFFER_H
#define VKBUFFER_H

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include "core/util/rc.h"
#include "engine/vk/vk_memory.h"

class VulkanDevice;


struct VulkanBufferHandle
{
    VkBuffer handle = VK_NULL_HANDLE;
    VulkanMemory memory;

    operator bool(){
        return handle != VK_NULL_HANDLE;
    }
};

struct VulkanBufferCreateInfo
{
    VkDeviceSize size = 0;
    VulkanMemoryFlags memflags = 0;
    VkBufferUsageFlags usage = 0;
    VkPipelineStageFlags stages = 0;
    VkAccessFlags access = 0;
};


class VulkanBuffer : public RcObject
{
public:
    VulkanBuffer( 
            VulkanDevice *device,
            const VkBufferCreateInfo *info,
            VulkanMemoryAllocator* allocator);
    ~VulkanBuffer();
private:

    VmaAllocationCreateInfo create_vma_info( const VulkanBufferCreateInfo& info );




    // Logical device that created the queue
    VulkanDevice* m_device = nullptr; 
    VulkanBufferHandle m_handle{};


    VulkanMemoryAllocator* m_alloc = nullptr;
};

#endif
