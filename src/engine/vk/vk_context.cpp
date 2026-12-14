#include "engine/vk/vk_context.h"

#include "core/error.h"
#include "engine/vk/vk_adapter.h"
#include "engine/vk/vk_instance.h"
#include <SDL3/SDL_vulkan.h>
#include <vulkan/vulkan_core.h>

VulkanContext::VulkanContext( const char* pTitle, uint16_t window_width, uint16_t window_height )
{
    Initialise( pTitle, window_width, window_height );
}

VulkanContext::~VulkanContext()
{
    m_device = nullptr;

    SDL_Vulkan_DestroySurface( m_instance->handle(), m_surface, nullptr );
    DebugPrint("[Vulkan]: Vulkan system destoryed\n");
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


#ifdef _DEBUG
    printf("Successfully created vulkan system\n");
#endif

    return true;
}

bool VulkanContext::InitWindow(const char *title, int width, int height)
{
    if (!SDL_Init( SDL_INIT_VIDEO ))
    {
        Error( ERROR_SDL "Failed to initialise video\n" );
        return false;
    }
    
    m_window = SDL_CreateWindow( title, width, height, SDL_WINDOW_VULKAN);
    if (nullptr == m_window)
    {
        Error( ERROR_SDL "Failed to create SDL window\n");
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
        Error( ERROR_VULKAN "Failed to create vulkan instance\n" );
        return false;
    }

    printf("Vulkan instance created\n");
    return true;
}

bool VulkanContext::InitSurfaceKHR()
{
    if (!SDL_Vulkan_CreateSurface( m_window, m_instance->handle(), nullptr, &m_surface))
    {
        Error( ERROR_VULKAN, "Failed to craete vulkan surface\n");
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
        Error( ERROR_VULKAN "Failed to find a physical device with the requested specifications\n");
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
