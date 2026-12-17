/* SPDX-License-Identifier: GPL-2.0-only */
#ifndef _MSM_DRM_618_LOCAL_COMPAT_H_
#define _MSM_DRM_618_LOCAL_COMPAT_H_

#include <linux/vmalloc.h>
#include <linux/iommu.h>
#include <linux/of.h>
#include <linux/of_platform.h>
#include <linux/of_device.h>
#include <linux/of_address.h>
#include <linux/of_irq.h>
#include <linux/pinctrl/consumer.h>
#include <linux/pwm.h>
#include <linux/dma-resv.h>
#include <linux/sched/mm.h>
#include <linux/iosys-map.h>
#include <drm/drm_fourcc.h>
#include <drm/drm_framebuffer.h>
#include <drm/drm_blend.h>
#include <drm/drm_edid.h>
#include <drm/drm_eld.h>
#include <drm/drm_bridge.h>
#include <drm/drm_mipi_dsi.h>
#include <video/mipi_display.h>

#ifndef SDE_ATRACE_BEGIN
#define SDE_ATRACE_BEGIN(...) do {} while (0)
#endif
#ifndef SDE_ATRACE_END
#define SDE_ATRACE_END(...) do {} while (0)
#endif
#ifndef SDE_ATRACE_INT
#define SDE_ATRACE_INT(...) do {} while (0)
#endif

#ifndef DRM_UNLOCKED
#define DRM_UNLOCKED 0
#endif

#ifndef DMA_BUF_MAP_INIT_VADDR
#define DMA_BUF_MAP_INIT_VADDR(vaddr) IOSYS_MAP_INIT_VADDR(vaddr)
#endif

#ifndef iommu_present
#define iommu_present(bus) (true)
#endif

static inline struct iommu_domain *__k618_drm_iommu_paging_alloc(struct device *dev)
{
	struct iommu_domain *dom = iommu_paging_domain_alloc(dev);

	return IS_ERR(dom) ? NULL : dom;
}

static inline struct dma_fence *__k618_dma_resv_get_excl(struct dma_resv *obj)
{
	struct dma_fence *fence = NULL;

	if (obj)
		dma_resv_get_singleton(obj, DMA_RESV_USAGE_WRITE, &fence);
	return fence;
}

static inline int __k618_mipi_dsi_dcs_set_tear_off(struct mipi_dsi_device *dsi)
{
	u8 cmd = MIPI_DCS_SET_TEAR_OFF;

	return mipi_dsi_dcs_write_buffer(dsi, &cmd, 1);
}

#endif
