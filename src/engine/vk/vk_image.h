#ifndef VKIMAGE_H
#define VKIMAGE_H


#include <vulkan/vulkan.h>
#include "core/util/rc.h"

class VulkanDevice;
class VulkanMemoryAllocator;



class VulkanImage : public RcObject
{
public:
    VulkanImage( Rc<VulkanDevice>& device, VulkanMemoryAllocator& allocator, VkImageCreateInfo& info );
    ~VulkanImage();
private:
    VkImage m_handle = VK_NULL_HANDLE;
};

#endif