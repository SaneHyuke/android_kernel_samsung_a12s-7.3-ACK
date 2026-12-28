/* SPDX-License-Identifier: GPL-2.0 */
/* Minimal stub for Samsung usb_notify framework (not present in ACK). */
#ifndef __LINUX_USB_NOTIFY_H__
#define __LINUX_USB_NOTIFY_H__

struct otg_notify;

enum usb_notify_event {
	NOTIFY_EVENT_NONE = 0,
	NOTIFY_EVENT_OVERCURRENT,
	NOTIFY_EVENT_SMSC_OVC,
	NOTIFY_EVENT_SMTD_EXT_CURRENT,
	NOTIFY_EVENT_MDM_DISABLE,
	NOTIFY_EVENT_DISCONNECTION,
	NOTIFY_EVENT_VBUS,
	NOTIFY_EVENT_HOST,
	NOTIFY_EVENT_SINK,
	NOTIFY_EVENT_DETACH,
};

static inline struct otg_notify *get_otg_notify(void) { return NULL; }
static inline int send_otg_notify(struct otg_notify *n, unsigned long event, int enable)
{
	return 0;
}
static inline int is_blocked(struct otg_notify *n, int type) { return 0; }

#endif
