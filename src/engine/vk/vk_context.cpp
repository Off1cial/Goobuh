#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan_core.h>

#include "engine/vk/vk_context.h"

#include "engine/vk/vk_adapter.h"
#include "engine/vk/vk_instance.h"

#include "engine/vk/vk_shader.h"
#include "engine/vk/vk_frame.h"

#include "engine/vk/vk_cmdlist.h"
#include "engine/vk/vk_cmdpool.h"
#include "engine/vk/vk_queue.h"

VulkanContext::VulkanContext( const char* pTitle, uint16_t window_width, uint16_t window_height )
{
    Initialise( pTitle, window_width, window_height );
}

VulkanContext::~VulkanContext()
{
    m_device->wait_for_idle();
    for (auto& frame : m_frames){
        for (auto& list : frame->lists){
            list->reset();
        }
        vkDestroySemaphore(m_device->handle(), frame->image_available, nullptr);
    }

    for (VkSemaphore& s : m_swapchain_finished){
        vkDestroySemaphore(m_device->handle(), s, nullptr);
    }
    
    m_frames.clear();
    m_test_shader = nullptr;

    m_device = nullptr;

    SDL_Vulkan_DestroySurface( m_instance->handle(), m_surface, nullptr );
    Msg("[Vulkan]: Vulkan system destoryed\n");
}

bool VulkanContext::Initialise(const char *pTitle, uint16_t window_width, uint16_t window_height)
{
    if (!InitWindow( pTitle, window_width, window_height))
        return false;
    
    if (!InitInstance())
        return false;

    if (!InitSurfaceKHR())
        return false;

    if (!InitAdapter())
        return false;

    if (!InitDevice())
       return false;

    InitFrames();
    
    m_test_shader  = new VulkanShader(
            m_device.ptr(), 
            RESOURCE_DIR "shaders/spirv/default_vert.spv",  
            RESOURCE_DIR "shaders/spirv/default_frag.spv");


#ifdef _DEBUG
    printf("Successfully created vulkan system\n");
#endif

    return true;
}

bool VulkanContext::InitWindow(const char *title, int width, int height)
{
    /* Done by the engine
    if (!SDL_Init( SDL_INIT_VIDEO ))
    {
        Msg( ERROR_SDL "Failed to initialise video\n" );
        return false;
    }
    */
    m_window = SDL_CreateWindow( title, width, height, SDL_WINDOW_VULKAN);
    if (nullptr == m_window)
    {
        Msg( ERROR_SDL "Failed to create SDL window\n");
        return false;
    }
    

    return true;
}

bool VulkanContext::InitInstance()
{
    // Get SDL extensions
    uint32_t num_extensions = 0;
    const char* const* extensions = SDL_Vulkan_GetInstanceExtensions(&num_extensions);

    VkApplicationInfo appInfo{};
    appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    appInfo.apiVersion = c_api_version;
    appInfo.applicationVersion = VK_MAKE_VERSION(1, 4, 0);
    appInfo.engineVersion = VK_MAKE_VERSION(1, 4, 0);
    appInfo.pEngineName = "Engine";
    appInfo.pApplicationName = "Application";

    VkInstanceCreateInfo createInfo{};
    createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    createInfo.pApplicationInfo = &appInfo;
    createInfo.enabledExtensionCount = num_extensions;
    createInfo.ppEnabledExtensionNames = extensions;
    // None for now
    createInfo.enabledLayerCount = 0;
    
    m_instance = new VulkanInstance();
    VkResult  instance_result = m_instance->build( &createInfo );
    if (instance_result != VK_SUCCESS)
    {
        Msg( ERROR_VULKAN "Failed to create vulkan instance\n" );
        return false;
    }

    printf("Vulkan instance created\n");
    return true;
}

bool VulkanContext::InitSurfaceKHR()
{
    if (!SDL_Vulkan_CreateSurface( m_window, m_instance->handle(), nullptr, &m_surface))
    {
        Msg( ERROR_VULKAN, "Failed to craete vulkan surface\n");
        return false;
    }
    return true;
}


bool VulkanContext::InitAdapter()
{
    VulkanAdapterRequirements requirements{};

    requirements.miniumm_api_version = c_api_version;
    requirements.surface = m_surface;


    requirements.required_features.feat14.maintenance5 = VK_TRUE;
    requirements.required_features.feat13.synchronization2 = VK_TRUE;
    requirements.required_features.feat13.dynamicRendering = VK_TRUE;
    requirements.required_features.feat12.bufferDeviceAddress = VK_TRUE;
    requirements.required_features.feat12.timelineSemaphore = VK_TRUE;
    requirements.required_features.feat11.shaderDrawParameters = VK_TRUE;
    // Dynamic State 3 Features
    requirements.required_features.featDS3.extendedDynamicState3DepthClampEnable = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3PolygonMode = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3RasterizationSamples = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3SampleMask = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3AlphaToCoverageEnable = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3AlphaToOneEnable = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3LogicOpEnable = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3ColorBlendEnable = VK_TRUE;
    requirements.required_features.featDS3.extendedDynamicState3ColorWriteMask = VK_TRUE;
    // Vertex Input Dynamic State Features
    requirements.required_features.featVertexInput.vertexInputDynamicState = VK_TRUE;
    // Dsecriptor Heap Features
    requirements.required_features.featDescHeap.descriptorHeap = VK_TRUE;
    // Shader object
    requirements.required_features.featShaderObject.shaderObject = VK_TRUE;


    requirements.required_extensions = 
    {
        VK_KHR_SWAPCHAIN_EXTENSION_NAME,
        VK_EXT_SHADER_OBJECT_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_HEAP_EXTENSION_NAME,
        VK_EXT_DESCRIPTOR_BUFFER_EXTENSION_NAME, // Bindless descriptors
        VK_EXT_VERTEX_INPUT_DYNAMIC_STATE_EXTENSION_NAME,
        VK_EXT_EXTENDED_DYNAMIC_STATE_3_EXTENSION_NAME,
    };

    m_adapter = m_instance->select_adapter(requirements);

    if (!m_adapter)
    {
        Msg( ERROR_VULKAN "Failed to find a physical device with the requested specifications\n");
        return false;
    }
    
#ifdef _DEBUG
    printf("Vulkan system has chosen the physical device: %s\n", m_adapter.value().device_name());
#endif
    

    return true;
}


bool VulkanContext::InitDevice()
{
    m_device = new VulkanDevice( m_instance, m_adapter, m_surface );
   
    int w, h;
    SDL_GetWindowSizeInPixels( m_window, &w, &h);
    VkExtent2D sw_extent = {.width = (uint32_t)w, .height = (uint32_t)h};

    m_device->create_swapchain(sw_extent, VK_PRESENT_MODE_MAILBOX_KHR);

    return true;
}



void VulkanContext::InitFrames()
{
    VkSemaphoreCreateInfo info{};
    info.sType = VK_STRUCTURE_TYPE_SEMAPHORE_CREATE_INFO;
    
    for (uint32_t i = 0; i < c_frames_in_flight; i++){
        m_frames.push_back(std::make_unique<VulkanFrame>(m_device.ptr()));
        vkCreateSemaphore(m_device->handle(), &info, nullptr, &m_frames.back()->image_available);
    }

    m_swapchain_finished.resize(m_device->swapchain().image_count);
    for (VkSemaphore& s : m_swapchain_finished){
        vkCreateSemaphore(m_device->handle(), &info, nullptr, &s);
    }

}




void VulkanContext::transition_image(
            VkCommandBuffer cmd, 
            VkImage image, 
            VkImageLayout old_layout,
            VkImageLayout new_layout,
            VkPipelineStageFlags2 src_stage,
            VkAccessFlags2 src_access,
            VkPipelineStageFlags2 dst_stage,
            VkAccessFlags2 dst_access)
{
    VkImageMemoryBarrier2 barrier{};
    barrier.sType = VK_STRUCTURE_TYPE_IMAGE_MEMORY_BARRIER_2;
    barrier.srcStageMask = src_stage;
    barrier.srcAccessMask = src_access;
    barrier.dstAccessMask = dst_access;
    barrier.dstStageMask = dst_stage;

    barrier.image = image;
    barrier.oldLayout = old_layout;
    barrier.newLayout = new_layout;
    barrier.subresourceRange = {VK_IMAGE_ASPECT_COLOR_BIT, 0, 1, 0, 1};

    barrier.srcQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;
    barrier.dstQueueFamilyIndex = VK_QUEUE_FAMILY_IGNORED;

    VkDependencyInfo dep{};

    dep.sType = VK_STRUCTURE_TYPE_DEPENDENCY_INFO;
    dep.imageMemoryBarrierCount = 1;
    dep.pImageMemoryBarriers = &barrier;

    vkCmdPipelineBarrier2(cmd, &dep);
}



void VulkanContext::StartFrame()
{  
    m_state.pCurrentFrame = m_frames[m_frame % c_frames_in_flight].get();

    VulkanFrame& frame = *m_state.pCurrentFrame;
    VulkanQueue& gfxqueue = m_device->graphics_queue();
    VulkanSwapchain& swapchain = m_device->swapchain();
    VkDevice vkdev = m_device->handle();

    // Reset frame slot
    gfxqueue.wait(frame.graphics_value, UINT64_MAX);
    for( uint32_t i = 0; i < frame.lists.size(); i++){
        frame.lists[i]->reset();
    }
    frame.lists.clear();
    frame.pool.reset();

    // Fetch swapchain image
    VkResult res = vkAcquireNextImageKHR(
        vkdev, 
        swapchain.handle, 
        UINT64_MAX, 
        frame.image_available, 
        VK_NULL_HANDLE, 
        &m_state.iCurrentImageIndex);

    if (res == VK_ERROR_OUT_OF_DATE_KHR){
        // The swapchain needs to be recreated
        return;
    }
    
    m_state.currentImage = swapchain.image_handles[m_state.iCurrentImageIndex];
    VkImageView image_view = swapchain.image_views[m_state.iCurrentImageIndex];


    // Record
    // Is this slower than just using the raw vulkan handles
    m_state.pCurrentList = new VulkanCommandList(m_device.ptr());
    m_state.pCurrentList->begin(frame.pool);
    m_state.currentCmd = m_state.pCurrentList->cmd();

    transition_image(
        m_state.currentCmd, m_state.currentImage, 
        VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, 0,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,  VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);

    VkRenderingAttachmentInfo colour{};
    colour.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    colour.imageView = image_view;
    colour.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    colour.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colour.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colour.clearValue.color = {{0.4f, 0.4f, 0.4f}};

    VkRenderingInfo renderinginfo{};
    renderinginfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
    renderinginfo.renderArea = {{0,0}, swapchain.extent };
    renderinginfo.layerCount = 1;
    renderinginfo.colorAttachmentCount = 1;
    renderinginfo.pColorAttachments = &colour;

    vkCmdBeginRendering(m_state.currentCmd, &renderinginfo);

    m_state.pCurrentList->set_default_state(swapchain.extent);
    m_state.pCurrentList->bind_shader(m_test_shader);

    vkCmdDraw(m_state.currentCmd, 3, 1, 0, 0);
}

void VulkanContext::EndFrame()
{
    vkCmdEndRendering(m_state.currentCmd);
    VulkanQueue& gfxqueue = m_device->graphics_queue();
    // Prepare to submit and present
    transition_image(
        m_state.currentCmd, m_state.currentImage, 
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        VK_PIPELINE_STAGE_2_NONE, 0);
        
    m_state.pCurrentList->end();
    m_state.pCurrentFrame->lists.push_back(m_state.pCurrentList);

    // Submit
    VulkanSubmitInfo submitinfo{};
    submitinfo.cmdlist = m_state.pCurrentList;
    submitinfo.signal_binary = m_swapchain_finished[m_state.iCurrentImageIndex];
    submitinfo.wait_binary = m_state.pCurrentFrame->image_available;
    gfxqueue.submit(submitinfo, &m_state.pCurrentFrame->graphics_value);


    // Present
    VkPresentInfoKHR presentinfo{};
    presentinfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentinfo.waitSemaphoreCount = 1;
    presentinfo.pWaitSemaphores = &m_swapchain_finished[m_state.iCurrentImageIndex];
    presentinfo.swapchainCount = 1;
    presentinfo.pSwapchains = &m_device->swapchain().handle;
    presentinfo.pImageIndices = &m_state.iCurrentImageIndex;
    VkResult res = gfxqueue.present(presentinfo);

    if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR){
        // REBUILD SWAPCHAIN
    }

    m_frame++;



}

/*
void VulkanContext::main_loop()
{
    VulkanFrame& frame = *m_frames[m_frame % c_frames_in_flight];
    VulkanQueue& gfxqueue = m_device->graphics_queue();
    VulkanSwapchain& swapchain = m_device->swapchain();
    VkDevice vkdev = m_device->handle();

    // Reset frame slot
    gfxqueue.wait(frame.graphics_value, UINT64_MAX);
    for( uint32_t i = 0; i < frame.lists.size(); i++){
        frame.lists[i]->reset();
    }
    frame.lists.clear();
    frame.pool.reset();

    // Fetch swapchain image
    uint32_t image_index = 0;
    VkResult res = vkAcquireNextImageKHR(
        vkdev, 
        swapchain.handle, 
        UINT64_MAX, 
        frame.image_available, 
        VK_NULL_HANDLE, 
        &image_index);

    if (res == VK_ERROR_OUT_OF_DATE_KHR){
        // The swapchain needs to be recreated
        return;
    }
    
    VkImage image = swapchain.image_handles[image_index];
    VkImageView image_view = swapchain.image_views[image_index];


    // Record
    // Is this slower than just using the raw vulkan handles
    Rc<VulkanCommandList> list = new VulkanCommandList(m_device.ptr());
    list->begin(frame.pool);
    VkCommandBuffer cmd = list->cmd();

    transition_image(
        cmd, image, 
        VK_IMAGE_LAYOUT_UNDEFINED, VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, 0,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT,  VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT);

    VkRenderingAttachmentInfo colour{};
    colour.sType = VK_STRUCTURE_TYPE_RENDERING_ATTACHMENT_INFO;
    colour.imageView = image_view;
    colour.imageLayout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL;
    colour.loadOp = VK_ATTACHMENT_LOAD_OP_CLEAR;
    colour.storeOp = VK_ATTACHMENT_STORE_OP_STORE;
    colour.clearValue.color = {{0.4f, 0.4f, 0.4f}};

    VkRenderingInfo renderinginfo{};
    renderinginfo.sType = VK_STRUCTURE_TYPE_RENDERING_INFO;
    renderinginfo.renderArea = {{0,0}, swapchain.extent };
    renderinginfo.layerCount = 1;
    renderinginfo.colorAttachmentCount = 1;
    renderinginfo.pColorAttachments = &colour;

    vkCmdBeginRendering(cmd, &renderinginfo);

    list->set_default_state(swapchain.extent);
    list->bind_shader(m_test_shader);
    vkCmdDraw(cmd, 3, 1, 0, 0);

    vkCmdEndRendering(cmd);

    // Prepare to submit and present
    transition_image(
        cmd, image, 
        VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL, VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        VK_PIPELINE_STAGE_2_COLOR_ATTACHMENT_OUTPUT_BIT, VK_ACCESS_2_COLOR_ATTACHMENT_WRITE_BIT,
        VK_PIPELINE_STAGE_2_NONE, 0);
        
    list->end();
    frame.lists.push_back(list);

    // Submit
    VulkanSubmitInfo submitinfo{};
    submitinfo.cmdlist = list;
    submitinfo.signal_binary = m_swapchain_finished[image_index];
    submitinfo.wait_binary = frame.image_available;
    gfxqueue.submit(submitinfo, &frame.graphics_value);


    // Present
    VkPresentInfoKHR presentinfo{};
    presentinfo.sType = VK_STRUCTURE_TYPE_PRESENT_INFO_KHR;
    presentinfo.waitSemaphoreCount = 1;
    presentinfo.pWaitSemaphores = &m_swapchain_finished[image_index];
    presentinfo.swapchainCount = 1;
    presentinfo.pSwapchains = &swapchain.handle;
    presentinfo.pImageIndices = &image_index;
    res = gfxqueue.present(presentinfo);

    if (res == VK_ERROR_OUT_OF_DATE_KHR || res == VK_SUBOPTIMAL_KHR){
        // REBUILD SWAPCHAIN
    }

    m_frame++;
}
*/
