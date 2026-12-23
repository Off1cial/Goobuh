#include "engine/vk/vk_instance.h"
#include "core/error.h"
#include <stdexcept>
#include <vulkan/vulkan_core.h>

VkResult VulkanInstance::build( VkInstanceCreateInfo * info )
{

#ifdef _DEBUG
    std::vector<const char*> validation_layer = {
        "VK_LAYER_KHRONOS_validation"
    };

    if (!fetch_validation_layers())
    {
        Error( ERROR_VULKAN "Unable to fetch validation layers, or the instance supports none\n");
        return (VkResult)-1;
    }

    if (!check_validation_layers( validation_layer))
    {
        Error( ERROR_VULKAN "Requested validation layers aren't supported\n");
        return (VkResult)-1; // Not the correct error code, but VK_SUCCESS is 0 so false would be wrong
    }

    printf(ERROR_VULKAN "Successfully found validation layers\n");

    // Modify the creation information
    info->enabledLayerCount = validation_layer.size();
    info->ppEnabledLayerNames = validation_layer.data();

#endif
    
    memcpy( &m_info, info, sizeof(VkInstanceCreateInfo));

    VkResult res = vkCreateInstance( info, nullptr, &m_handle );
    if (res != VK_SUCCESS)
        return res;

    find_adpaters();
    return VK_SUCCESS;
}

#ifdef _DEBUG
bool VulkanInstance::fetch_validation_layers()
{
    uint32_t layer_count = 0;
    vkEnumerateInstanceLayerProperties( &layer_count, nullptr );

    printf("[Vulkan]: Instance supports %d layers\n", layer_count);
    m_supported_layers.resize(layer_count);

    if (!layer_count)
    {
        Error( ERROR_VULKAN "Instance does not support layers\n");
        return false;
    }
    vkEnumerateInstanceLayerProperties( &layer_count, m_supported_layers.data());
    return true;
}

bool VulkanInstance::check_validation_layers(std::vector<const char *> &validation_layers)
{
    for ( const char *layer : validation_layers )
    {
        bool layer_found = false;
        // Find this layer in our supported layers
        for ( VkLayerProperties& properties : m_supported_layers )
        {
            if (strcmp( layer, properties.layerName) == 0)
            {
                layer_found = true;
                break;
            }
        }

        if (!layer_found)
        {
            Error( ERROR_VULKAN "Instance does not supported requested layer: %s\n", layer );
            display_validation_layers();
            return false;
        }
    }
    return true;
}


void VulkanInstance::display_validation_layers()
{
    printf("[Vulkan]: Instance supports the following %ld layer(s):\n", m_supported_layers.size());

    for ( VkLayerProperties& properties : m_supported_layers )
    {
        printf("\t%s\n", properties.layerName);
    }
}

#endif

Rc<VulkanAdapter> VulkanInstance::select_adapter(const VulkanAdapterRequirements requirements)
{
    // TODO
    // Doesn't score anything yet, just chooses first matching device
    Rc<VulkanAdapter> ptr = nullptr;

    for ( Rc<VulkanAdapter>& pAdapter : m_adapters )
    {
        if ( m_selector.select( m_adapters, requirements ))
            return pAdapter;
    }
    return ptr;
}

void VulkanInstance::find_adpaters()
{
    uint32_t device_count = 0;
    vkEnumeratePhysicalDevices( m_handle, &device_count, nullptr );

    if (!device_count)
    {
        throw std::runtime_error( ERROR_VULKAN "Vulkan instance found no vulkan-compatible devices");
        return;
    }

    std::vector<VkPhysicalDevice> devices(device_count);
    vkEnumeratePhysicalDevices( m_handle, &device_count, devices.data() );
    for ( uint32_t i = 0; i < device_count; i++)
    {
        m_adapters.push_back( Rc<VulkanAdapter>(new VulkanAdapter(devices[i])));
    }
    
#ifdef _DEBUG
    printf("Found %d vulkan-compatible devices\n", device_count); 
#endif

}


VulkanInstance::~VulkanInstance()
{
    vkDestroyInstance( m_handle, nullptr );
}

