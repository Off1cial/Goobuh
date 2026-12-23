#ifndef VKADAPTER_H
#define VKADAPTER_H

#include "core/util/rc.h"
#include "engine/vk/vk_queue.h"
#include <vector>
#include <vulkan/vulkan_core.h>

struct VulkanAdapterHeapInfo
{
    VkMemoryHeapFlags flags;
    VkDeviceSize budget;
    VkDeviceSize allocated;
};

struct VulkanAdapterMemoryInfo
{
    uint32_t heap_count = 0;
    VulkanAdapterHeapInfo heaps[VK_MAX_MEMORY_HEAPS];
};

// The family indices we use for graphics and transfer queues
struct VulkanAdapterQueueIndices
{
    uint32_t graphics, transfer; 
};

enum VulkanAdapterQueueRequirements : uint8_t
{
    VK_ADAPTER_QUEUE_REQUIRE_GRAPHICS = 0x1,
    VK_ADAPTER_QUEUE_REQUIRE_PRESENT = 0x2,
    VK_ADAPTER_QUEUE_REQUIRE_COMPUTE = 0x4,
};

/*
constexpr VulkanAdapterQueueRequirements operator | ( VulkanAdapterQueueRequirements& a, VulkanAdapterQueueRequirements& b )
{
    return static_cast<VulkanAdapterQueueRequirements>( static_cast<uint8_t>(a) | static_cast<uint8_t>(b) );
}

constexpr VulkanAdapterQueueRequirements operator & ( VulkanAdapterQueueRequirements& a, VulkanAdapterQueueRequirements& b )
{
    return static_cast<VulkanAdapterQueueRequirements>( static_cast<uint8_t>(a) & static_cast<uint8_t>(b) );
}

constexpr VulkanAdapterQueueRequirements& operator |= ( VulkanAdapterQueueRequirements& a, VulkanAdapterQueueRequirements& b )
{
    return a = a | b;
}
*/

typedef struct VulkanQueueFamilies VulkanQueueFamilies;

struct VulkanAdapterFeatures
{
    VkPhysicalDeviceFeatures2        feat2{};
    VkPhysicalDeviceVulkan11Features feat11{};
    VkPhysicalDeviceVulkan12Features feat12{};
    VkPhysicalDeviceVulkan13Features feat13{};
    VkPhysicalDeviceVulkan14Features feat14{};

    // Extensions I need
    VkPhysicalDeviceExtendedDynamicState3FeaturesEXT featDS3{}; 
    VkPhysicalDeviceShaderObjectFeaturesEXT featShaderObject{};
    VkPhysicalDeviceVertexInputDynamicStateFeaturesEXT featVertexInput{};
    VkPhysicalDeviceDescriptorHeapFeaturesEXT featDescHeap{};

    VulkanAdapterFeatures()
    {
        feat2.sType  = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        feat11.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        feat12.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        feat13.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        feat14.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;
    
        featDS3.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT;
        featShaderObject.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT;
        featVertexInput.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT;
        featDescHeap.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT;

        feat2.pNext  = &feat11;
        feat11.pNext = &feat12;
        feat12.pNext = &feat13;
        feat13.pNext = &feat14;
        feat14.pNext = &featDS3;
        featDS3.pNext = &featShaderObject;
        featShaderObject.pNext = &featVertexInput;
        featVertexInput.pNext = &featDescHeap;
        featDescHeap.pNext = nullptr;
    }

    VulkanAdapterFeatures(const VulkanAdapterFeatures& other)
    {
        feat2 = other.feat2;
        feat11 = other.feat11;
        feat12 = other.feat12;
        feat13 = other.feat13;
        feat14 = other.feat14;

        featDS3 = other.featDS3;
        featShaderObject = other.featShaderObject;
        featVertexInput = other.featVertexInput;
        featDescHeap = other.featDescHeap;

        rebuild_chain();
    }

    VulkanAdapterFeatures& operator=(const VulkanAdapterFeatures& other)
    {
        if (this == &other)
            return *this;

        feat2 = other.feat2;
        feat11 = other.feat11;
        feat12 = other.feat12;
        feat13 = other.feat13;
        feat14 = other.feat14;

        featDS3 = other.featDS3;
        featShaderObject = other.featShaderObject;
        featVertexInput = other.featVertexInput;
        featDescHeap = other.featDescHeap;

        rebuild_chain();

        return *this;
    }

    void rebuild_chain()
    {
        feat2.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        feat11.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_1_FEATURES;
        feat12.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_2_FEATURES;
        feat13.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_3_FEATURES;
        feat14.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VULKAN_1_4_FEATURES;

        featDS3.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_EXTENDED_DYNAMIC_STATE_3_FEATURES_EXT;
        featShaderObject.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SHADER_OBJECT_FEATURES_EXT;
        featVertexInput.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_VERTEX_INPUT_DYNAMIC_STATE_FEATURES_EXT;
        featDescHeap.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_DESCRIPTOR_HEAP_FEATURES_EXT;

        feat2.pNext = &feat11;
        feat11.pNext = &feat12;
        feat12.pNext = &feat13;
        feat13.pNext = &feat14;
        feat14.pNext = &featDS3;
        featDS3.pNext = &featShaderObject;
        featShaderObject.pNext = &featVertexInput;
        featVertexInput.pNext = &featDescHeap;
        featDescHeap.pNext = nullptr;
    }
};

struct VulkanAdapterRequirements
{
    uint32_t miniumm_api_version = VK_API_VERSION_1_4;
    VkSurfaceKHR surface = VK_NULL_HANDLE;

    VkPhysicalDeviceType preferred_type = VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU;

    std::vector<const char*> required_extensions;
    VulkanAdapterFeatures required_features;

    VkFormatFeatureFlags2 required_format{};

    uint8_t queue_requirements = 
        VK_ADAPTER_QUEUE_REQUIRE_GRAPHICS |
        VK_ADAPTER_QUEUE_REQUIRE_PRESENT;
};

// The physical device
class VulkanAdapter : public RcObject
{
public:
    explicit VulkanAdapter( VkPhysicalDevice handle );
    ~VulkanAdapter() = default;

    
    [[nodiscard]] VkPhysicalDevice handle() const {
        return m_handle;
    }

    [[nodiscard]] VkPhysicalDeviceProperties2 properties() const {
        return m_properties;
    }

    [[nodiscard]] const VulkanAdapterFeatures& features() const {
        return m_features;
    }

    [[nodiscard]] const std::vector<VkExtensionProperties>& extensions() const {
        return m_extensions;
    }

    [[nodiscard]] uint32_t extension_count() const {
        return m_extensions.size();
    }

    [[nodiscard]] const char* device_name() const {
        return m_properties.properties.deviceName;
    }
   
    VulkanAdapterRequirements& requirements() {
        return m_requirements;
    }

    void set_requirements( const VulkanAdapterRequirements& requirements ){
        m_requirements = requirements;
    }

    uint32_t find_queue_family( VkQueueFlags mask, VkQueueFlags flags ) const;
    VulkanQueueFamilies find_queue_familes( VkSurfaceKHR surface ) const;

    bool supports_extension( const char* name ) const;
    bool supports_features( const VulkanAdapterFeatures *required ) const;
    bool supports_requirements( const VulkanAdapterRequirements& requirements ) const;

    
private:
    VkPhysicalDevice m_handle = VK_NULL_HANDLE;
    VkPhysicalDeviceProperties2 m_properties{
        .sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PROPERTIES_2
    };
    VulkanAdapterFeatures m_features{}; // The features the device can offer
    VulkanAdapterRequirements m_requirements{}; // The features we actually use

    std::vector<VkQueueFamilyProperties> m_queue_families{};
    std::vector<VkExtensionProperties> m_extensions{};
private:
    void queryDeviceProperties();
};

class VulkanAdapterSelector
{
public:
    Rc<VulkanAdapter> select(
            const std::vector<Rc<VulkanAdapter>> &adpaters,
            const VulkanAdapterRequirements& requirements
            );

private:
    bool evaluate( const VulkanAdapter& adapter, const VulkanAdapterRequirements& requirements );

};

#endif
