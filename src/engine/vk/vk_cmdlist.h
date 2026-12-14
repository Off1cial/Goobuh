#ifndef VKCMDLIST_H
#define VKCMDLIST_H

#include "core/util/rc.h"
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

class VulkanShader;
class VulkanDevice;

class VulkanCommandList : public RcObject
{
public:

    VkResult submit(VkSemaphore wait, VkSemaphore signal);
    VkResult synchronise();

    void begin_recording();
    void end_recording();
    void reset();

    void bind_shaders(Rc<VulkanShader>& shader);
private:
        
    VulkanDevice *m_device = nullptr;

    VkCommandPool m_graphics_pool = VK_NULL_HANDLE;
    VkCommandPool m_transfer_pool = VK_NULL_HANDLE;

};

#endif
