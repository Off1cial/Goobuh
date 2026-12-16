#ifndef VKCOMMANDPOOL_H
#define VKCOMMANDPOOL_H

#include <vector>
#include <vulkan/vulkan.h>
#include "engine/vk/vk_queue.h"

class VulkanDevice;

class VulkanCommandPool
{
public:
    VulkanCommandPool(VulkanDevice *device);
    ~VulkanCommandPool();
    
    VkCommandBuffer alloc(VulkanQueueType queue_type);

    void reset();
private:
    struct QueueData
    {
        VkCommandPool pool = VK_NULL_HANDLE; 
        std::vector<VkCommandBuffer> buffers;
        uint32_t next = 0;
    };
    
    VulkanDevice *m_device = nullptr;
    QueueData m_queues[VULKAN_QUEUE_COUNT]{};

};

#endif
