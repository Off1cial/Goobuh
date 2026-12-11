#ifndef VKSWAPCHAIN_H
#define VKSWAPCHAIN_H

#include <vulkan/vulkan.h>

#include <vector>

#include "engine/vk/vk_image.h"

struct VulkanSwapchainSupport
{
    VkSurfaceCapabilitiesKHR surface_capabilities;
    std::vector<VkSurfaceFormatKHR> formats;
    std::vector<VkPresentModeKHR> present_modes;
};

struct VulkanSwapchain
{
    VkSwapchainKHR handle = VK_NULL_HANDLE;
    VkSurfaceFormatKHR format;
    VkPresentModeKHR present_mode;
    VkExtent2D extent;
    uint32_t image_count = 0;

    std::vector<VkImage> image_handles;
    std::vector<VkImageView> image_views;

};  

#endif
