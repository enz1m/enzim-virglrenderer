/*
 * Copyright 2020 Google LLC
 * SPDX-License-Identifier: MIT
 */

#ifndef VKR_PHYSICAL_DEVICE_H
#define VKR_PHYSICAL_DEVICE_H

#include "vkr_common.h"

#include "vn_protocol_renderer_util.h"

struct vkr_physical_device {
   struct vkr_object base;

   struct vn_physical_device_proc_table proc_table;

   VkPhysicalDeviceProperties properties;
   uint32_t api_version;

   VkExtensionProperties *extensions;
   uint32_t extension_count;

   bool KHR_external_memory_fd;
   bool EXT_external_memory_dma_buf;
   bool KHR_portability_subset;

   bool KHR_external_fence_fd;
   bool KHR_external_semaphore_fd;

   bool EXT_external_memory_host;
   bool ANDROID_external_memory_android_hardware_buffer;

   VkPhysicalDeviceMemoryProperties memory_properties;
   bool mem_type_spoof;
   VkPhysicalDeviceIDProperties id_properties;
   VkPhysicalDeviceExternalMemoryHostPropertiesEXT host_ptr_props;
   bool is_dma_buf_fd_export_supported;
   bool is_opaque_fd_export_supported;
   void *gbm_device;
   int udmabuf_dev_fd;
   /* mappable memory is backed by AHardwareBuffers (vkr_device_memory.c) */
   bool ahb_mappable;
   /* vkCmdCopyImage between images of one format goes through vkCmdBlitImage */
   bool copy_image_as_blit;
   uint32_t host_visible_type_bits;
   uint32_t cached_type_bits;

   VkQueueFamilyProperties *queue_family_properties;
   uint32_t queue_family_property_count;

   struct list_head devices;
};
VKR_DEFINE_OBJECT_CAST(physical_device, VK_OBJECT_TYPE_PHYSICAL_DEVICE, VkPhysicalDevice)

void
vkr_context_init_physical_device_dispatch(struct vkr_context *ctx);

void
vkr_physical_device_destroy(struct vkr_context *ctx,
                            struct vkr_physical_device *physical_dev);

static inline void
vkr_physical_device_mem_type_spoof(const struct vkr_physical_device *physical_dev,
                                   uint32_t *mem_type_bits)
{
   if (physical_dev->mem_type_spoof)
      *mem_type_bits = (*mem_type_bits << 1) | (*mem_type_bits & 1u);
}

/* memoryTypeBits of a buffer or image */
static inline void
vkr_physical_device_resource_mem_type_bits(const struct vkr_physical_device *physical_dev,
                                           uint32_t *mem_type_bits)
{
   vkr_physical_device_mem_type_spoof(physical_dev, mem_type_bits);
   /* Mappable memory of any host-visible type is an imported AHardwareBuffer, so a
    * resource that can use one host-visible type can use the cached ones too.
    */
   if (physical_dev->ahb_mappable && (*mem_type_bits & physical_dev->host_visible_type_bits))
      *mem_type_bits |= physical_dev->cached_type_bits;
}

#endif /* VKR_PHYSICAL_DEVICE_H */
