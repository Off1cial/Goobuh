#ifndef VKCONTEXT_H
#define VKCONTEXT_H

#include <SDL3/SDL.h>
#include <memory>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_instance.h"
#include "engine/vk/vk_device.h"

#include "engine/vk/vk_frame.h"
#include "engine/vk/vk_shader.h"

class VulkanContext
{
public:
    VulkanContext( const char* pTitle, uint16_t window_width, uint16_t window_height );
    ~VulkanContext();

    bool Initialise( const char *pTitle, uint16_t window_width, uint16_t window_height );

    Rc<VulkanDevice> device() const {
        return m_device;
    }

    SDL_Window* window() const {
        return m_window;
    }
    

    void operator=( VulkanContext& ) = delete;
    

    void StartFrame();
    void EndFrame();

    void main_loop();

private:
    bool InitWindow( const char* title, int width, int height );

    bool InitInstance();
    bool InitSurfaceKHR();
    bool InitAdapter();
    bool InitDevice();

    void InitFrames();

    void transition_image(
            VkCommandBuffer cmd, 
            VkImage image, 
            VkImageLayout old_layout,
            VkImageLayout new_layout,
            VkPipelineStageFlags2 src_stage,
            VkAccessFlags2 src_access,
            VkPipelineStageFlags2 dst_stage,
            VkAccessFlags2 dst_access);
private:
    Rc<VulkanInstance> m_instance;
    // Physical device
    Rc<VulkanAdapter> m_adapter;
    // Logical device
    Rc<VulkanDevice> m_device;

    VkSurfaceKHR m_surface;

    std::vector<std::unique_ptr<VulkanFrame>> m_frames;
    std::vector<VkSemaphore> m_swapchain_finished; // semaphores for each swapchain image
    uint32_t m_frame = 0;

    Rc<VulkanShader> m_test_shader;

    SDL_Window* m_window = nullptr;

    struct VulkanState{
        VulkanFrame *pCurrentFrame = NULL;
        Rc<VulkanCommandList> pCurrentList;

        VkImage currentImage = VK_NULL_HANDLE;
        uint32_t iCurrentImageIndex = 0;
        VkCommandBuffer currentCmd = VK_NULL_HANDLE;
    } m_state;

private:
    static constexpr int c_api_version = VK_API_VERSION_1_4;
    static constexpr VkFormat c_texture_format = VK_FORMAT_R8G8B8_UNORM;
    static constexpr uint32_t c_frames_in_flight = 2;

};


#endif
