/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2026 The LineageOS Project
 */

#ifndef _DSI_DISPLAY_MI_H_
#define _DSI_DISPLAY_MI_H_

#include <linux/sysfs.h>
#include <linux/types.h>

struct dsi_display;

enum dsi_display_mi_state {
	DSI_DISPLAY_MI_POWER,
	DSI_DISPLAY_MI_FPS,
	DSI_DISPLAY_MI_DBV,
	DSI_DISPLAY_MI_STATE_MAX,
};

extern const struct attribute_group *dsi_display_mi_groups[];

void dsi_display_mi_notify(struct dsi_display *display,
		enum dsi_display_mi_state state, u32 value);

#endif /* _DSI_DISPLAY_MI_H_ */
