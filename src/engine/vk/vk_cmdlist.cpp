#include "engine/vk/vk_cmdlist.h"
#include "engine/vk/vk_device.h"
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

void VulkanCommandList::set_default_state(VkExtent2D extent)
{
    VkCommandBuffer buff = cmd(); 
    const VulkanDeviceFunctions& fn = m_device->functions();

    VkViewport viewport = {
        .x = 0, 
        .y = 0, 
        .width = (float)extent.width, 
        .height = (float)extent.height, 
        .minDepth = 0.0f, 
        .maxDepth = 1.0f};
    VkRect2D scissor = {.offset = {0, 0}, .extent = extent};

    vkCmdSetViewportWithCount(buff, 1, &viewport);
    vkCmdSetScissorWithCount(buff, 1, &scissor);

    vkCmdSetRasterizerDiscardEnable(buff, VK_FALSE);
    vkCmdSetCullMode(buff, VK_CULL_MODE_NONE);
    vkCmdSetFrontFace(buff, VK_FRONT_FACE_COUNTER_CLOCKWISE);
    vkCmdSetPrimitiveTopology(buff, VK_PRIMITIVE_TOPOLOGY_TRIANGLE_LIST);
    vkCmdSetPrimitiveRestartEnable(buff, VK_FALSE);
    vkCmdSetDepthTestEnable(buff, VK_FALSE);
    vkCmdSetDepthWriteEnable(buff, VK_FALSE);
    vkCmdSetDepthBiasEnable(buff, VK_FALSE);
    vkCmdSetStencilTestEnable(buff, VK_FALSE); 
    
    fn.CmdSetPolygonModeExt(buff, VK_POLYGON_MODE_FILL);
    fn.CmdSetRasterizationSamplesEXT(buff, VK_SAMPLE_COUNT_1_BIT);
    VkSampleMask mask = 0xFFFFFFFF;
    fn.CmdSetSampleMask(buff, VK_SAMPLE_COUNT_1_BIT, &mask);
    fn.CmdSetAlphaToCoverageEnableEXT(buff, VK_FALSE);

    VkBool32 blend = VK_FALSE;
    fn.CmdSetColorBlendEnableEXT(buff, 0, 1, &blend);
    VkColorComponentFlags write_mask = VK_COLOR_COMPONENT_R_BIT | VK_COLOR_COMPONENT_G_BIT |
                                       VK_COLOR_COMPONENT_B_BIT | VK_COLOR_COMPONENT_A_BIT;
    fn.CmdSetColorWriteMaskEXT(buff, 0, 1, &write_mask);

    fn.CmdSetVertexInputEXT(buff, 0, nullptr, 0, nullptr);


    fn.CmdSetDepthClampEnableEXT(buff, VK_FALSE);
    fn.CmdSetAlphaToOneEnableEXT(buff, VK_FALSE);
    fn.CmdSetLogicOpEnableEXT(buff, VK_FALSE);
}
