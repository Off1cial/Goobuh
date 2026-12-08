#ifndef VKMEMORY_H
#define VKMEMORY_H

#include <complex>
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "vulkan/vk_mem_alloc.h"
#include "core/util/rc.h"


struct VulkanDeviceMemory
{
    VkDeviceMemory handle = VK_NULL_HANDLE; 
    void *host_addr = nullptr;
    VkDeviceSize size = 0;
    VkMemoryPropertyFlags flags = 0;
};


typedef uint32_t VulkanMemoryFlags;
enum VulkanMemoryFlagBits
{
    VULKAN_MEMORY_DEVICE_ONLY_BIT    = 0x00000001, // GPU
    VULKAN_MEMORY_HOST_TO_DEVICE_BIT = 0x00000002, // CPU 
    VULKAN_MEMORY_DEVICE_TO_HOST_BIT = 0x00000004, // readbacks
    VULKAN_MEMORY_MAPPED_BIT         = 0x00000008, // keep mapped
    VULKAN_MEMORY_DEDICATED_BIT      = 0x00000010, // force dedicated VkDeviceMemory, not suballocated
};


class VulkanAdapter;
class VulkanDevice;
class VulkanInstance;
class VulkanMemory;

struct VulkanMemory
{
    VmaAllocation allocation = VK_NULL_HANDLE;
    VmaAllocationInfo info{};
    void *mapped = nullptr;

    operator bool() const {
        return allocation != VK_NULL_HANDLE;
    }
    
};



// Uses VMA for now
class VulkanMemoryAllocator : public RcObject
{
public:
    VulkanMemoryAllocator( VulkanDevice *device );
    ~VulkanMemoryAllocator();    

    // left as ... for now while I research what an allocation needs
    VulkanMemory alloc( VmaAllocationInfo* info ); // allocation information, size, access, usage etc
    
    VulkanMemory allocate_image( VkImage *image );

    void free( VulkanMemory& memory );

    VmaAllocator vma_allocator() const {
        return m_allocator;
    }

private:
    VulkanDevice *m_device = nullptr;
    VmaAllocator m_allocator{};
};

#endif
