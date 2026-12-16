#include "engine/vk/vk_cmdpool.h"
#include "core/assert.h"
#include "engine/vk/vk_device.h"
#include "engine/vk/vk_queue.h"
#include <vulkan/vulkan_core.h>

VulkanCommandPool::VulkanCommandPool(VulkanDevice *device)
    : m_device(device)
{
    Assert(device); // removed on release compilation
    const VulkanDeviceQueueSet& queues = device->queues();

    const uint32_t familes[VULKAN_QUEUE_COUNT] = {
        queues.graphics.family,
        queues.transfer.family
    };

    for (int i = 0 ; i < VULKAN_QUEUE_COUNT; i++){
        VkCommandPoolCreateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_COMMAND_POOL_CREATE_INFO;
        info.queueFamilyIndex = familes[i];
        // We reset pools, not buffers, omit the RESET_COMMAND_BUFFER_BIT
        info.flags = VK_COMMAND_POOL_CREATE_TRANSIENT_BIT;

        VkResult res = vkCreateCommandPool(device->handle(), &info, nullptr, &m_queues[i].pool);
        Assert(res == VK_SUCCESS);
        (void)res; // No unused warning
    }
    DebugPrint("[Vulkan]: Command pool created\n");
}

VulkanCommandPool::~VulkanCommandPool()
{
    for (QueueData& q : m_queues){
        if (q.pool != VK_NULL_HANDLE)
            vkDestroyCommandPool(m_device->handle(), q.pool, nullptr);
    }
    DebugPrint("[Vulkan]: Command pool destroyed\n");
}

VkCommandBuffer VulkanCommandPool::alloc(VulkanQueueType queue_type)
{
    QueueData& q = m_queues[queue_type];

    if (q.next == q.buffers.size()){
        // Allocate a new buffer
        VkCommandBufferAllocateInfo info{};
        info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_ALLOCATE_INFO;
        info.commandPool = q.pool;
        info.commandBufferCount = 1;
        info.level = VK_COMMAND_BUFFER_LEVEL_PRIMARY;

        VkCommandBuffer cmd = VK_NULL_HANDLE;
        VkResult res = vkAllocateCommandBuffers(m_device->handle(), &info, &cmd);
        Assert(res == VK_SUCCESS);
        // Add to our list of buffers
        q.buffers.push_back(cmd);
    }

    return q.buffers[q.next++];
}

void VulkanCommandPool::reset()
{
    for (QueueData& q : m_queues){
        if (q.next == 0)
            continue;

        vkResetCommandPool(m_device->handle(), q.pool, 0);
        q.next = 0;
    }
}
