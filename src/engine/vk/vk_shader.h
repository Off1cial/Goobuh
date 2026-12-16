#ifndef VKSHADER_H
#define VKSHADER_H


#include <vector>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#include "core/util/rc.h"

// Make sure this class can be vertex, fragment or both
// Make another class for compute shaders
// No tessellation or geometry shaders yet

class VulkanDevice;

class VulkanShader : public RcObject
{
    static constexpr const char* SHADER_ENTRY_POINT =  "main"; 
    // fixed, make sure shaders comply
public:
    VulkanShader(
            const Rc<VulkanDevice>& device,
            const char* vertex_spirv, 
            const char* fragment_spirv);

    ~VulkanShader();

    uint32_t count(){
        return m_numstages;
    }
    const VkShaderStageFlagBits* stages(){
        return m_stages;
    }

    const VkShaderEXT* handles(){
        return m_shaders;
    }

private:
    std::vector<uint32_t> load_spirv(const char* file);

private:
    Rc<VulkanDevice> m_device;

    int m_numstages = 0;
    VkShaderStageFlagBits m_stages[2];

    VkShaderEXT m_shaders[2] = {
        VK_NULL_HANDLE, VK_NULL_HANDLE
    };
};

#endif
