#ifndef VKCMDLIST_H
#define VKCMDLIST_H

#include <vector>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_device.h"
#include "engine/vk/vk_queue.h"
#include "core/util/rc.h"


class VulkanShader;
class VulkanDevice;
class VulkanCommandPool;

class VulkanCommandList : public RcObject
{
public:
    explicit VulkanCommandList(VulkanDevice* device);

    void begin(VulkanCommandPool& pool); // Pool must belong to this thread
    void end();


    void reset();

    VkCommandBuffer cmd(){
        return m_buffers[VULKAN_QUEUE_GRAPHICS];
    }
    VkCommandBuffer transfer_cmd(){
        return m_buffers[VULKAN_QUEUE_TRANSFER];
    }
    VkCommandBuffer buffer(VulkanQueueType queue_type){
        return m_buffers[queue_type];
    }

    void bind_shader(const Rc<VulkanShader>& shader);

    // Keep the object alive until execution has finished
    void defend(const Rc<RcObject>& obj){
        m_resources.push_back(obj);
    }

    
    void set_default_state(VkExtent2D extent);

    uint64_t submit_value();
    void set_submit_value(uint64_t v){ m_submit_value = v; }
private:
    VkCommandBuffer begin_buffer(VulkanQueueType queue_type);
    
    VulkanDeviceFunctions m_vkd{};
    VulkanDevice* m_device = nullptr;

    VulkanCommandPool* m_pool = nullptr; // The pool of the recording thread
    VkCommandBuffer m_buffers[VULKAN_QUEUE_COUNT]{};

    // Defended objects
    std::vector< Rc<RcObject> > m_resources;
    uint64_t m_submit_value = 0;
};


#endif
