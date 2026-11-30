#ifndef VKBUFFER_H
#define VKBUFFER_H

#include <vulkan/vulkan.h>
#include "core/util/rc.h"

class VulkanBuffer : public RcObject
{
public:
    VulkanBuffer( ... );
    ~VulkanBuffer();
private:
    VkBuffer m_handle = VK_NULL_HANDLE;

};

#endif
