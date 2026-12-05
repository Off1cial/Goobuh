#include "engine/vk/vk_adapter.h"
#include "engine/vk/vk_queue.h"
#include "core/assert.h"
#include "core/error.h"

#include <queue>
#include <vulkan/vulkan_core.h>
#include <string.h>


VulkanAdapter::VulkanAdapter( VkPhysicalDevice handle )
    : m_handle(handle)
{
    vkGetPhysicalDeviceProperties2( m_handle, &m_properties );
    vkGetPhysicalDeviceFeatures2( m_handle, &m_features.feat2);

    uint32_t num_extensions = 0;
    vkEnumerateDeviceExtensionProperties( m_handle, nullptr, &num_extensions, nullptr );

    m_extensions.resize(num_extensions);
    
    vkEnumerateDeviceExtensionProperties( m_handle, nullptr, &num_extensions, m_extensions.data() );
    
}

bool VulkanAdapter::supports_extension(const char *name) const
{
    for ( const VkExtensionProperties&  ext : m_extensions )
    {
        if (strcmp( name, ext.extensionName ) == 0 )
            return true;
    }
    return false;
}

/*
 *
 *
 Use the official Vulkan registry (`vk.xml`) to generate feature-comparison metadata automatically.

The architecture would be:

1. **Parse&#x20;**`vk.xml` during development/build tooling.
2. Identify Vulkan feature structures (e.g. `VkPhysicalDeviceVulkan13Features`).
3. Extract their `VkBool32` feature members, excluding `sType` and `pNext`.
4. Generate metadata containing each feature's offset within its structure.
5. Your runtime feature checker iterates over that metadata and compares required features against supported features.

The result:

- No manually hardcoded feature comparisons.
- Automatically accommodates new Vulkan versions and extensions.
- One generic comparison implementation.
- Adding support for new features doesn't require modifying the selector.

*he key idea: generate the knowledge of Vulkan's structure layouts at build time, rather than embedding that knowledge in your device-selection code.
 *
 *
 *
 */


bool VulkanAdapter::supports_features(
    const VulkanAdapterFeatures* req) const
{
#define CHECK(group, feature) \
    if (req->group.feature && !m_features.group.feature) \
    { \
        Error( ERROR_VULKAN, "Failed to match requirement: %s\n", #feature); \
        return false; \
    } 

    // Core features
    CHECK(feat2.features, shaderInt64);
    CHECK(feat2.features, samplerAnisotropy);

    // Vulkan 1.1
    CHECK(feat11, shaderDrawParameters);

    // Vulkan 1.2
    CHECK(feat12, bufferDeviceAddress);
    CHECK(feat12, descriptorIndexing);

    // Vulkan 1.3
    CHECK(feat13, dynamicRendering);
    CHECK(feat13, synchronization2);

    // Vulkan 1.4
    CHECK(feat14, maintenance5);

    // Extensions
    CHECK(featDS3, extendedDynamicState3DepthClampEnable);
    CHECK(featDS3, extendedDynamicState3PolygonMode);
    CHECK(featDS3, extendedDynamicState3RasterizationSamples);
    CHECK(featDS3, extendedDynamicState3SampleMask);
    CHECK(featDS3, extendedDynamicState3AlphaToCoverageEnable);
    CHECK(featDS3, extendedDynamicState3AlphaToOneEnable);
    CHECK(featDS3, extendedDynamicState3LogicOpEnable);
    CHECK(featDS3, extendedDynamicState3ColorBlendEnable);
    CHECK(featDS3, extendedDynamicState3ColorWriteMask);

    CHECK(featVertexInput, vertexInputDynamicState);

    CHECK(featDescHeap, descriptorHeap);

#undef CHECK

    return true;
}



VulkanQueueFamilies VulkanAdapter::find_queue_familes(VkSurfaceKHR surface) const
{
    Assert( surface != VK_NULL_HANDLE );
    VulkanQueueFamilies families{};

    uint32_t count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties( m_handle, &count, nullptr );

    std::vector<VkQueueFamilyProperties> family_properties(count);

    vkGetPhysicalDeviceQueueFamilyProperties( m_handle, &count, family_properties.data());

    for (uint32_t i = 0; i < count; i++)
    {
        if (family_properties[i].queueCount == 0)
            continue;

        if (family_properties[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
            families.graphics = i;

        if (family_properties[i].queueFlags & VK_QUEUE_COMPUTE_BIT)
        {
            families.compute = i;
        }

        if (family_properties[i].queueFlags & VK_QUEUE_TRANSFER_BIT)
        {
            families.transfer = i;
        }

        VkBool32 present = VK_FALSE;

        vkGetPhysicalDeviceSurfaceSupportKHR( m_handle, i, surface, &present );
        if (present)
            families.present = i;

    }


    return families;
}


bool VulkanAdapterSelector::evaluate(
        const VulkanAdapter &adapter, 
        const VulkanAdapterRequirements &requirements)
{
    const VkPhysicalDeviceProperties2 properties = adapter.properties();

    if (properties.properties.apiVersion < requirements.miniumm_api_version )
    {
        #ifdef _DEBUG
        Error( ERROR_VULKAN "Found a device which does not support the minium API version\n");
        #endif
        return false;
    }

    for ( const char* extension : requirements.required_extensions )
    {
        if (!adapter.supports_extension(extension))
        {
            #ifdef _DEBUG
            Error( ERROR_VULKAN "Found a device that does not match the required extension: %s\n", extension);
            #endif
            return false;
        }
    }
    
    if (!adapter.supports_features(&requirements.required_features))
    {
        #ifdef _DEBUG
        Error( ERROR_VULKAN "Found a device which does not match the required features\n");
        #endif
        return false;
    }

    VulkanQueueFamilies queue_families = adapter.find_queue_familes( requirements.surface );
    #ifdef _DEBUG   
    // Display queue_families
    printf("Graphics queue family = %d\n", queue_families.graphics);
    printf("Transfer queue family = %d\n", queue_families.transfer);
    printf("Compute queue family = %d\n", queue_families.compute);
    #endif

#define REQUIRES_QUEUE( queue_type ) \
   ((requirements.queue_requirements & queue_type) != 0)


    if (REQUIRES_QUEUE(VK_ADAPTER_QUEUE_REQUIRE_GRAPHICS) &&  queue_families.graphics == UINT32_MAX)
        return false;

    if (REQUIRES_QUEUE(VK_ADAPTER_QUEUE_REQUIRE_PRESENT) && queue_families.present == UINT32_MAX)
        return false;

    if (REQUIRES_QUEUE(VK_ADAPTER_QUEUE_REQUIRE_COMPUTE) && queue_families.compute  == UINT32_MAX)
        return false;

#undef REQUIRES_QUEUE
    

    return true;
}


// returns the first adapter that meets the requirements
// add scoring 

Rc<VulkanAdapter> VulkanAdapterSelector::select(const std::vector<Rc<VulkanAdapter>> &adapters, const VulkanAdapterRequirements &requirements)
{
#ifdef _DEBUG
    if (adapters.empty())
    {
        Error( ERROR_VULKAN "Found no vulkan-compatible devices\n");
        return nullptr;
    }
#endif
    for (const  Rc<VulkanAdapter>& adapter : adapters )
    {
        if (evaluate( adapter.value(), requirements))
        {
#ifdef _DEBUG
            printf("Found vulkan device: %s\n", adapter.value().device_name());
#endif
            adapter->set_requirements(requirements);
            return adapter;
        }
    }
    return nullptr;
}
