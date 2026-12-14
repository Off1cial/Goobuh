#include <stdio.h>
#include <vulkan/vulkan_core.h>

#include "core/util/utlvector.h"
#include "engine/vk/vk_buffer.h"
#include "engine/vk/vk_memory.h"
#include "engine/vk/vk_context.h"

#include "math/simd.h"


#include "engine/vk/vk_shader.h"


int main(int argc, char *argv[])
{
    #ifdef _DEBUG
    printf("Hello, world!\n");
    #else
    printf("No debug!\n");
    #endif

   
    SIMDProcessor processor; 

    float a[16], b[16];
    for (int i = 0; i < 16; i++)
    {
        a[i] = i + 1;
        b[i] = i - 1;
    }

    float c[16];
    printf("Passed in %p, %p, %p\n", a, b, c );
    processor.add_avx2(a, b, c, 16 );


    for (int i = 0; i < 16; i ++)
    {
        printf("%f ", a[i]);
    }   
    printf("\n");


    for (int i = 0; i < 16; i ++)
    {
        printf("%f ", b[i]);
    }

    printf("\n");

    for (int i = 0; i < 16; i ++)
    {
        printf("%f ", c[i]);
    }

    printf("\n");
    
    CUtlVector<int> utlvector( 4, 2.0f );
    
    utlvector.AddToHead(33);
    utlvector.AddToHead(12);
    utlvector.AddToTail(0x32);
    utlvector.AddToHead(12);
    utlvector.AddToHead(12);
    utlvector.AddToHead(12);
    utlvector.AddToTail(0x32);
    utlvector.AddToTail(0x32);
    utlvector.AddToTail(0x32);

    for ( int i = 0; i < utlvector.Count(); i++)
    {
        printf("Element %d: %d\n", i, utlvector[i]);
    }


    VulkanContext vk("Renderer", 800, 600);

    
    VulkanBufferCreateInfo info{};
    info.size = 64;
    info.memflags = VULKAN_MEMORY_DEVICE_ONLY_BIT;
    info.usage = VK_BUFFER_USAGE_STORAGE_BUFFER_BIT;

    Rc<VulkanDevice> dev = vk.device();
    dev->create_buffer( &info );

    Rc<VulkanShader> my_shader = new VulkanShader(
            dev, 
            RESOURCE_DIR "shaders/spirv/default_vert.spv",  
            RESOURCE_DIR "shaders/spirv/default_frag.spv");

    return 0;
}
