#ifndef VKSHADER_H
#define VKSHADER_H

#include "core/util/rc.h"

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

class VulkanShader;

class VulkanShaderModule
{
public:

private:
    VkPipelineShaderStageCreateInfo m_stage; // Vertex, fragment, compute, etc

};

class VulkanShader : public RcObject
{


// Ability to dump SPIR-V into a file?

};

#endif
