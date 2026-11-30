#ifndef VKRESULT_H
#define VKRESULT_H

#include "vulkan/vulkan.h"
#include <vulkan/vulkan_core.h>

template <typename T>
class VulkanResult
{
public:
    VulkanResult( T handle, VkResult result ) :
        m_result(result), m_value(handle) {}

    T value() const { return m_value; }
    VkResult result() const { return m_result; }

    operator bool() const {
        return m_result == VK_SUCCESS;
    }
private:
    VkResult m_result;
    T m_value;
};

#endif
