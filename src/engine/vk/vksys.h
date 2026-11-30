#ifndef VKSYS_H
#define VKSYS_H

#include <SDL3/SDL.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_instance.h"


class VulkanSystem
{
public:
    VulkanSystem( const char* pTitle, uint16_t window_width, uint16_t window_height );
    ~VulkanSystem()  = default;

    bool Initialise( const char *pTitle, uint16_t window_width, uint16_t window_height );

    

    void operator=( VulkanSystem& ) = delete;
private:
    bool InitWindow( const char* title, int width, int height );

    bool InitInstance();
    bool InitSurfaceKHR();
    bool InitDevice();

private:
    VulkanInstance m_instance;
    Rc<VulkanAdapter> m_device;

    VkSurfaceKHR m_surface;

    SDL_Window* m_window = nullptr;
private:
    static constexpr int c_api_version = VK_API_VERSION_1_4;
    static constexpr VkFormat c_texture_format = VK_FORMAT_R8G8B8_UNORM;

};


#endif
