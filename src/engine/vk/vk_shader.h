#ifndef VKSHADER_H
#define VKSHADER_H


#include <vector>

#include <vulkan/vulkan.h>

#include "core/util/rc.h"

class VulkanDevice;

class VulkanShader : public RcObject
{
    #define SHADER_ENTRY_POINT "main" // fixed, make sure shaders comply
public:
    VulkanShader(
            Rc<VulkanDevice>& device,
            const char* vertex_spirv, 
            const char* fragment_spirv);
    VulkanShader(
            Rc<VulkanDevice>& device,
            const char* vertex_spirv, 
            const char* fragment_spirv,
            const char* compute_spriv);

    ~VulkanShader();

private:
    std::vector<uint32_t> load_spirv(const char* file);

private:
    Rc<VulkanDevice> m_device;

    int m_numstages = 0;
    VkShaderEXT m_shaders[3] = {
        VK_NULL_HANDLE, VK_NULL_HANDLE, VK_NULL_HANDLE
    };
};

#endif
