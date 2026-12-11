#ifndef VKIMAGE_H
#define VKIMAGE_H


#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>
#include "core/util/rc.h"
#include "engine/vk/vk_memory.h"

class VulkanDevice;
class VulkanMemoryAllocator;



class VulkanImage : public RcObject
{
    friend class VulkanImageView;
public:
    VulkanImage( Rc<VulkanDevice>& device, Rc<VulkanMemoryAllocator>& allocator, VkImageCreateInfo* info );
    ~VulkanImage();
    
    VkImage handle() const {
        return m_handle;
    }

    VkImageSubresourceRange subresource_range();

private:

    Rc<VulkanMemoryAllocator> m_allocator;
    VulkanMemory m_memory{};
    
    VkImageViewCreateInfo m_info;
    VkImage m_handle = VK_NULL_HANDLE;
};

class VulkanImageView : public RcObject
{
    friend class VulkanImage;
public:
    VulkanImageView( const Rc<VulkanImage>& image, const VkImageViewCreateInfo* info );

    VulkanImageView( VkImage image_handle, const VkImageViewCreateInfo* info);
    ~VulkanImageView();
    
    VkImageView handle(VkImageViewType type) const  {
        return m_views[type];
    }


    VkImageViewType type() const {
        return m_info.viewType;
    }

    const Rc<VulkanImage>& image() {
        return m_image;
    }

    VkImage image_handle(){
        return m_image->handle();
    }

private:
    Rc<VulkanImage> m_image;
    
    VkImageViewCreateInfo m_info{};

    static constexpr uint32_t c_max_views = VK_IMAGE_VIEW_TYPE_CUBE_ARRAY + 1;
    VkImageView m_views[c_max_views];

};

#endif
