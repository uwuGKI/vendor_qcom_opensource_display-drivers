// SPDX-License-Identifier: GPL-2.0-only
#include <linux/module.h>
#include <linux/ioport.h>
#include <linux/device.h>

int __k618_msm_drm_get_boot_mode(void)
{
	int (*fn)(void) = __symbol_get("get_boot_mode");
	int mode = 0;
	if (fn) {
		mode = fn();
		__symbol_put("get_boot_mode");
	}
	return mode;
}
