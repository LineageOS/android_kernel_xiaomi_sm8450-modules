// SPDX-License-Identifier: GPL-2.0-only
/*
 * Copyright (C) 2026 The LineageOS Project
 */

#include <linux/device.h>
#include <linux/platform_device.h>

#include "dsi_display.h"

static const char * const dsi_display_mi_state_names[] = {
	[DSI_DISPLAY_MI_POWER] = "panel_power_state",
	[DSI_DISPLAY_MI_FPS] = "dynamic_fps",
	[DSI_DISPLAY_MI_DBV] = "dbv",
};

void dsi_display_mi_notify(struct dsi_display *display,
		enum dsi_display_mi_state state, u32 value)
{
	if (xchg(&display->mi_state[state], value) != value)
		sysfs_notify(&display->pdev->dev.kobj, NULL,
				dsi_display_mi_state_names[state]);
}

static ssize_t dsi_display_mi_state_show(struct device *dev, char *buf,
		enum dsi_display_mi_state state)
{
	struct dsi_display *display = dev_get_drvdata(dev);

	return sysfs_emit(buf, "%u\n", READ_ONCE(display->mi_state[state]));
}

static ssize_t panel_power_state_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return dsi_display_mi_state_show(dev, buf, DSI_DISPLAY_MI_POWER);
}

static ssize_t dynamic_fps_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return dsi_display_mi_state_show(dev, buf, DSI_DISPLAY_MI_FPS);
}

static ssize_t dbv_show(struct device *dev,
		struct device_attribute *attr, char *buf)
{
	return dsi_display_mi_state_show(dev, buf, DSI_DISPLAY_MI_DBV);
}

static DEVICE_ATTR_RO(panel_power_state);
static DEVICE_ATTR_RO(dynamic_fps);
static DEVICE_ATTR_RO(dbv);

static struct attribute *dsi_display_mi_attrs[] = {
	&dev_attr_panel_power_state.attr,
	&dev_attr_dynamic_fps.attr,
	&dev_attr_dbv.attr,
	NULL,
};

static const struct attribute_group dsi_display_mi_group = {
	.attrs = dsi_display_mi_attrs,
};

const struct attribute_group *dsi_display_mi_groups[] = {
	&dsi_display_mi_group,
	NULL,
};
