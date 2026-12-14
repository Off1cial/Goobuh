#ifndef VKCONTEXT_H
#define VKCONTEXT_H

#include <SDL3/SDL.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_instance.h"
#include "engine/vk/vk_device.h"


class VulkanContext
{
public:
    VulkanContext( const char* pTitle, uint16_t window_width, uint16_t window_height );
    ~VulkanContext();

    bool Initialise( const char *pTitle, uint16_t window_width, uint16_t window_height );

    Rc<VulkanDevice> device() const {
        return m_device;
    }
    

    void operator=( VulkanContext& ) = delete;


private:
    bool InitWindow( const char* title, int width, int height );

    bool InitInstance();
    bool InitSurfaceKHR();
    bool InitAdapter();
    bool InitDevice();
private:
    Rc<VulkanInstance> m_instance;
    // Physical device
    Rc<VulkanAdapter> m_adapter;
    // Logical device
    Rc<VulkanDevice> m_device;

    VkSurfaceKHR m_surface;

    SDL_Window* m_window = nullptr;
private:
    static constexpr int c_api_version = VK_API_VERSION_1_4;
    static constexpr VkFormat c_texture_format = VK_FORMAT_R8G8B8_UNORM;

};


#endif
