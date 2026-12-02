#ifndef VKINSTANCE_H
#define VKINSTANCE_H

#include <vulkan/vulkan.h>
#include "engine/vk/vk_result.h"
#include "engine/vk/vk_adapter.h"
#include <vector>
#include <vulkan/vulkan_core.h>

#include "core/util/rc.h"

class VulkanAdapter;

class VulkanInstance : public RcObject
{
public:
    VulkanInstance() = default;
    ~VulkanInstance() = default;

    VkInstance handle() const {
        return m_handle;
    }

    operator bool() const { return m_handle != VK_NULL_HANDLE; }

    VkResult build( VkInstanceCreateInfo *info );

    Rc<VulkanAdapter> select_adapter( const VulkanAdapterRequirements requirements );
    
    const std::vector< Rc<VulkanAdapter> >& adapters() const { return m_adapters; }

private:
    VulkanAdapterSelector m_selector;

    VkInstance m_handle = VK_NULL_HANDLE;
    std::vector<Rc<VulkanAdapter>> m_adapters;

    std::vector<VkLayerProperties> m_supported_layers{};

    void find_adpaters();

#ifdef _DEBUG
    bool check_validation_layers( std::vector<const char*>& validation_layers );
    bool fetch_validation_layers();
    void display_validation_layers();
#endif

};

#endif
