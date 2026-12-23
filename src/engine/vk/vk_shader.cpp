#include "engine/vk/vk_shader.h"
#include "core/error.h"
#include "engine/vk/vk_device.h"
#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

VulkanShader::VulkanShader(
        VulkanDevice* device,
        const char* vertex_spirv,
        const char* fragment_spirv
        )
    : m_device(device)
{
    std::vector<uint32_t> vertex_bin = load_spirv(vertex_spirv);
    std::vector<uint32_t> fragment_bin = load_spirv(fragment_spirv);
    // are the binaries allowed to go out of scope after the shader has been
    // created?
    VkShaderCreateInfoEXT infos[2]{}; 
    infos[0].sType = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT;
    infos[0].stage = VK_SHADER_STAGE_VERTEX_BIT;
    infos[0].nextStage = VK_SHADER_STAGE_FRAGMENT_BIT;
    infos[0].codeSize = vertex_bin.size() * sizeof(uint32_t);
    infos[0].pCode = vertex_bin.data();
    infos[0].codeType = VK_SHADER_CODE_TYPE_SPIRV_EXT;
    infos[0].pName = SHADER_ENTRY_POINT;
    infos[0].flags = VK_SHADER_CREATE_LINK_STAGE_BIT_EXT;

    infos[1].sType = VK_STRUCTURE_TYPE_SHADER_CREATE_INFO_EXT;
    infos[1].stage = VK_SHADER_STAGE_FRAGMENT_BIT;
    infos[1].nextStage = 0;
    infos[1].codeSize = fragment_bin.size() * sizeof(uint32_t);
    infos[1].pCode = fragment_bin.data();
    infos[1].codeType = VK_SHADER_CODE_TYPE_SPIRV_EXT;
    infos[1].pName = SHADER_ENTRY_POINT;
    infos[1].flags = VK_SHADER_CREATE_LINK_STAGE_BIT_EXT;
    

    VkResult res = device->functions().CreateShadersEXT(
            device->handle(), 2, infos, nullptr, m_shaders);

    if (res != VK_SUCCESS){
        throw EngineException(ENGINE_ERROR_VULKAN, 
                "Failed to create shader object\n" "Vertex: %s\nFragment: %s\n", 
                vertex_spirv, fragment_spirv);
    }

    m_stages[0] = VK_SHADER_STAGE_VERTEX_BIT;
    m_stages[1] = VK_SHADER_STAGE_FRAGMENT_BIT;

    m_numstages = 2;
    

    DebugPrint("[Vulkan]: Shader object created\n");
}


VulkanShader::~VulkanShader()
{
    for (VkShaderEXT& shader : m_shaders){
        if (shader != VK_NULL_HANDLE)
            m_device->functions().DestroyShadersEXT(m_device->handle(), shader, nullptr);
    }
    DebugPrint("[Vulkan]: Shader object destroyed\n");
}


std::vector<uint32_t> VulkanShader::load_spirv(const char* file)
{
    if (!file){
        throw EngineException(
                ENGINE_ERROR_VULKAN, 
                "Failed to load SPIR-V, no file specified\n");
    }

    FILE* fptr = fopen(file, "rb");

    if (!fptr){
        throw EngineException(
                ENGINE_ERROR_VULKAN, 
                "Failed to load SPIR-V, could not find file: %s\n", file);
    }

    size_t file_size = 0;
    fseek(fptr, 0, SEEK_END);
    file_size = ftell(fptr);
    rewind(fptr);

    // Ensure the file_size is not zero and is a multiple of uint32_t
    if (!file_size || (file_size % sizeof(uint32_t) != 0)){
        throw EngineException(
                ENGINE_ERROR_VULKAN,
                "Failed to load SPIR-V, mismatched file size: %s\n", file
                );
    }

    size_t word_count = file_size / sizeof(uint32_t);
    std::vector<uint32_t> output(word_count);
    
    size_t read = fread(output.data(), sizeof(uint32_t), word_count, fptr);
    fclose(fptr);
    
    // Did we read the correct amount?
    if (read != word_count){
        throw EngineException(
                ENGINE_ERROR_VULKAN,
                "Failed to load SPIR-V, did not read enough words: %s\n", file
                );
    }
    return output;
}
