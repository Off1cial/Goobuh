#include "engine/vk/vk_cmdlist.h"
#include "engine/vk/vk_queue.h"
#include "engine/vk/vk_cmdpool.h"
#include "engine/vk/vk_shader.h"
#include <vulkan/vulkan_core.h>

VulkanCommandList::VulkanCommandList(VulkanDevice* device)
    : m_device(device)
{
    m_vkd =  m_device->functions();
}

void VulkanCommandList::begin(VulkanCommandPool& pool)
{
    // This will trigger if the list is already recording
    // reset() needs to be called
    Assert(m_buffers[VULKAN_QUEUE_GRAPHICS] == VK_NULL_HANDLE);
    m_pool = &pool;
    begin_buffer(VULKAN_QUEUE_GRAPHICS);
}

void VulkanCommandList::end()
{
    for (VkCommandBuffer buff : m_buffers){
        if (buff != VK_NULL_HANDLE)
            vkEndCommandBuffer(buff);
    }
    m_pool = nullptr;
}

void VulkanCommandList::reset()
{
    for (VkCommandBuffer& buff : m_buffers)
        buff = VK_NULL_HANDLE;

    m_resources.clear();
    m_submit_value = 0;
    m_pool = nullptr;
}

VkCommandBuffer VulkanCommandList::begin_buffer(VulkanQueueType queue_type)
{
    // begin() hasn't been called
    Assert(m_pool);

    VkCommandBuffer buff = m_pool->alloc(queue_type);
    
    VkCommandBufferBeginInfo info{};
    info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO;
    info.flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT;

    VkResult res = vkBeginCommandBuffer(buff, &info);
    Assert(res == VK_SUCCESS);
    (void)res;
    
    m_buffers[queue_type] = buff;

    return buff;
}


void VulkanCommandList::bind_shader(const Rc<VulkanShader>& shader)
{
    defend(shader);
    
    m_vkd.CmdBindShadersEXT(
            cmd(), 
            shader->count(), 
            shader->stages(),
            shader->handles()
            );
}
