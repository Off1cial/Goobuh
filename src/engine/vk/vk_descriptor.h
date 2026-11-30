#ifndef VKDESCRIPTOR_H
#define VKDESCRIPTOR_H

#include <vulkan/vulkan.h>
#include "core/util/rc.h"

class VulkanBuffer;

struct VulkanDescriptorHeap
{
    Rc<VulkanBuffer> pBuffer; 
    VkDeviceSize offset = 0;
    VkDeviceSize range = 0;
    VkDeviceSize alignment = 0;
    VkDeviceSize min_reservation = 0;
};



// Far greater supoort than heaps
class VulkanDescriptorPool : public RcObject
{
public:
    VulkanDescriptorPool();
    ~VulkanDescriptorPool();

    VkDescriptorSet alloc( VkDescriptorSetLayout layout );

private:
    static constexpr uint32_t max_sets = 0x800;
};



#endif
