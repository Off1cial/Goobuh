#include "engine/vk/vk_queue.h"
#include "engine/vk/vk_device.h"
#include "engine/vk/vk_cmdlist.h"
#include <mutex>
#include <vulkan/vulkan_core.h>


VulkanQueue::VulkanQueue(
        VulkanDevice* device,
        const VulkanDeviceQueue& queue,
        VulkanQueueType type)
    : m_device(device), m_queue(queue.handle), m_type(type)
{
    VkSemaphoreTypeCreateInfo type_info{};
    type_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_TYPE_CREATE_INFO;
    type_info.semaphoreType = VK_SEMAPHORE_TYPE_TIMELINE;
    type_info.initialValue = 0;

    VkSemaphoreCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    info.pNext = &type_info;

    VkResult res = vkCreateSemaphore(device->handle(), &info, nullptr, &m_timeline);
    Assert(res == VK_SUCCESS);
    (void)res;
}

VulkanQueue::~VulkanQueue()
{
    if (m_timeline != VK_NULL_HANDLE)
        vkDestroySemaphore(m_device->handle(), m_timeline, nullptr);
}
VkResult VulkanQueue::wait(uint64_t value, uint64_t timeout_ns)
{
    VkSemaphoreWaitInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_WAIT_INFO;
    info.pSemaphores = &m_timeline;
    info.semaphoreCount = 1;
    info.pValues = &value;

    return vkWaitSemaphores(m_device->handle(), &info, timeout_ns);
}

VkResult VulkanQueue::submit(const VulkanSubmitInfo& info, uint64_t* out_value)
{
    VkCommandBuffer cb = info.cmdlist->buffer(m_type);
    Assert(cb != VK_NULL_HANDLE && "command list has nothing recorded for this queue");

    VkCommandBufferSubmitInfo cb_info{};
    cb_info.sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_SUBMIT_INFO;
    cb_info.commandBuffer = cb;

    // Optional wait: binary semaphore from vkAcquireNextImageKHR
    VkSemaphoreSubmitInfo wait_info{};
    uint32_t wait_count = 0;
    if (info.wait_binary != VK_NULL_HANDLE)
    {
        wait_info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        wait_info.semaphore = info.wait_binary;
        wait_info.stageMask = VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT;
        wait_count = 1;
    }

    // Signals: the timeline always, plus an optional binary one (for present)
    VkSemaphoreSubmitInfo signals[2]{};
    uint32_t signal_count = 0;

    VkSemaphoreSubmitInfo& timeline_signal = signals[signal_count++];
    timeline_signal.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
    timeline_signal.semaphore = m_timeline;
    timeline_signal.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;

    if (info.signal_binary != VK_NULL_HANDLE)
    {
        VkSemaphoreSubmitInfo& s = signals[signal_count++];
        s.sType = VK_STRUCTURE_TYPE_SEMAPHORE_SUBMIT_INFO;
        s.semaphore = info.signal_binary;
        s.stageMask = VK_PIPELINE_STAGE_2_ALL_COMMANDS_BIT;
    }

    VkSubmitInfo2 submit{};
    submit.sType = VK_STRUCTURE_TYPE_SUBMIT_INFO_2;
    submit.waitSemaphoreInfoCount = wait_count;
    submit.pWaitSemaphoreInfos = wait_count ? &wait_info : nullptr;
    submit.commandBufferInfoCount = 1;
    submit.pCommandBufferInfos = &cb_info;
    submit.signalSemaphoreInfoCount = signal_count;
    submit.pSignalSemaphoreInfos = signals;

    // Claiming the timeline value and submitting must be atomic together.
    std::lock_guard<std::mutex> lock(m_mutex);

    const uint64_t value = m_next_value + 1;
    timeline_signal.value = value;

    VkResult res = vkQueueSubmit2(m_queue, 1, &submit, VK_NULL_HANDLE);
    if (res != VK_SUCCESS)
        return res;   // don't consume the value on failure

    m_next_value = value;
    info.cmdlist->set_submit_value(value);
    if (out_value)
        *out_value = value;

    return VK_SUCCESS;
}

bool VulkanQueue::is_complete(uint64_t value)
{
    uint64_t current = 0;
    vkGetSemaphoreCounterValue(m_device->handle(), m_timeline, &current);
    return current >= value;
}

uint64_t VulkanQueue::last_submission()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    return m_next_value;
}

void VulkanQueue::wait_for_idle()
{
    std::lock_guard<std::mutex> lock(m_mutex);   // vkQueueWaitIdle is externally synchronised too
    vkQueueWaitIdle(m_queue);
}

VkResult VulkanQueue::present(const VkPresentInfoKHR& info)
{
    // Same mutex as submit: present and submit on one VkQueue must not overlap.
    std::lock_guard<std::mutex> lock(m_mutex);
    return vkQueuePresentKHR(m_queue, &info);
}
