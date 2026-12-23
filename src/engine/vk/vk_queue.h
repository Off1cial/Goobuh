#ifndef VKQUEUE_H
#define VKQUEUE_H


#include <mutex>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "core/util/rc.h"

class VulkanCommandList;
class VulkanDevice;
typedef struct VulkanDeviceQueue VulkanDeviceQueue;


typedef enum {
    VULKAN_QUEUE_GRAPHICS = 0,
    VULKAN_QUEUE_TRANSFER = 1,
    VULKAN_QUEUE_COUNT
} VulkanQueueType;

struct VulkanQueueFamilies
{
    uint32_t graphics = UINT32_MAX;
    uint32_t transfer = UINT32_MAX;
    uint32_t present = UINT32_MAX;
    uint32_t compute = UINT32_MAX;
};

struct VulkanSubmitInfo
{
    Rc<VulkanCommandList> cmdlist;
    // Swapchain acquire/present
    VkSemaphore wait_binary = VK_NULL_HANDLE;
    VkSemaphore signal_binary = VK_NULL_HANDLE;
    // Everything else uses queue timeline semaphores
};


class VulkanQueue
{
public:
    VulkanQueue(
            VulkanDevice* device, 
            const VulkanDeviceQueue& queue, 
            VulkanQueueType type);
    ~VulkanQueue();
    

    VulkanQueue(const VulkanQueue&) = delete;
    VulkanQueue& operator=(const VulkanQueue&) = delete;

    // Out value becomes the timeline value that signifies completion
    VkResult submit(const VulkanSubmitInfo& info, uint64_t *out_value = nullptr);
    
    VkResult present(const VkPresentInfoKHR& info); 

    // block the CPU until the timeline == value
    VkResult wait(uint64_t value, uint64_t timeout_ns);

    bool is_complete(uint64_t value);

    uint64_t last_submission();
    
    VkSemaphore timeline() const { return m_timeline; }

    void wait_for_idle();

private:
    VulkanDevice *m_device = nullptr;
    
    VkQueue m_queue = VK_NULL_HANDLE;
    VulkanQueueType m_type; 

    VkSemaphore m_timeline = VK_NULL_HANDLE;

    std::mutex m_mutex; 
    uint64_t m_next_value = 0;
};




#endif
