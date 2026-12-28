
#ifndef _SEC_CMD_H_
#define _SEC_CMD_H_

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/device.h>
#include <linux/workqueue.h>
#include <linux/stat.h>
#include <linux/err.h>
#include <linux/input.h>
#include <linux/input/sec_input.h>
#include <linux/sched/clock.h>
#if defined(CONFIG_DRV_SAMSUNG)
#include <linux/sec_class.h>
#endif

#ifndef CONFIG_SEC_FACTORY
#define USE_SEC_CMD_QUEUE
#include <linux/kfifo.h>
#endif

#ifndef SECLOG
#define SECLOG "[sec_input]"
#endif

#define SEC_CLASS_DEVT_TSP		10
#define SEC_CLASS_DEVT_TKEY		11
#define SEC_CLASS_DEVT_WACOM		12

#define SEC_CLASS_DEV_NAME_TSP		"tsp"
#define SEC_CLASS_DEV_NAME_TKEY		"sec_touchkey"
#define SEC_CLASS_DEV_NAME_WACOM	"sec_epen"

#define SEC_CMD(name, func)		.cmd_name = name, .cmd_func = func
#define SEC_CMD_H(name, func)		.cmd_name = name, .cmd_func = func, .cmd_log = 1

#define SEC_CMD_BUF_SIZE		(4096 - 1)
#define SEC_CMD_STR_LEN			256
#define SEC_CMD_RESULT_STR_LEN		(4096 - 1)
#define SEC_CMD_RESULT_STR_LEN_EXPAND	SEC_CMD_RESULT_STR_LEN * 3
#define SEC_CMD_PARAM_NUM		8

struct sec_cmd {
	struct list_head	list;
	const char		*cmd_name;
	void			(*cmd_func)(void *device_data);
	int				cmd_log;
};

enum SEC_CMD_STATUS {
	SEC_CMD_STATUS_WAITING = 0,
	SEC_CMD_STATUS_RUNNING,		// = 1
	SEC_CMD_STATUS_OK,		// = 2
	SEC_CMD_STATUS_FAIL,		// = 3
	SEC_CMD_STATUS_NOT_APPLICABLE,	// = 4
	SEC_CMD_STATUS_EXPAND
};

#ifdef USE_SEC_CMD_QUEUE
#define SEC_CMD_MAX_QUEUE	10

struct command {
	char	cmd[SEC_CMD_STR_LEN];
};
#endif

struct sec_cmd_data {
	struct device		*fac_dev;
	struct list_head	cmd_list_head;
	u8			cmd_state;
	char			cmd[SEC_CMD_STR_LEN];
	int			cmd_param[SEC_CMD_PARAM_NUM];
	char			*cmd_result;
	int			cmd_result_expand;
	int			cmd_result_expand_count;
	int			cmd_buffer_size;
	bool			cmd_is_running;
	struct mutex		cmd_lock;
#ifdef USE_SEC_CMD_QUEUE
	struct kfifo		cmd_queue;
	struct mutex		fifo_lock;
	struct delayed_work	cmd_work;
#endif
	int item_count;
	char cmd_result_all[SEC_CMD_RESULT_STR_LEN];
	u8 cmd_all_factory_state;
};

extern void sec_cmd_set_cmd_exit(struct sec_cmd_data *data);
extern void sec_cmd_set_default_result(struct sec_cmd_data *data);
extern void sec_cmd_set_cmd_result(struct sec_cmd_data *data, char *buff, int len);
extern void sec_cmd_set_cmd_result_all(struct sec_cmd_data *data, char *buff, int len, char *item);
extern int sec_cmd_init(struct sec_cmd_data *data,
				struct sec_cmd *cmds, int len, int devt);
extern void sec_cmd_exit(struct sec_cmd_data *data, int devt);
extern void sec_cmd_send_event_to_user(struct sec_cmd_data *data, char *test, char *result);


/* A12s 7.3 bringup compat */
#ifndef SECLOG
#define SECLOG			"[sec_input]"
#endif
#ifndef KEY_BLACK_UI_GESTURE
#define KEY_BLACK_UI_GESTURE		0x1c7
#endif
#ifndef KEY_INT_CANCEL
#define KEY_INT_CANCEL			0x2be
#endif
#ifndef ABS_MT_CUSTOM
#define ABS_MT_CUSTOM		0x3e
#endif
#ifndef INPUT_FEATURE_ENABLE_SETTINGS_AOT
#define INPUT_FEATURE_ENABLE_SETTINGS_AOT		(1 << 0)
#endif
#ifndef INPUT_FEATURE_ENABLE_PRESSURE
#define INPUT_FEATURE_ENABLE_PRESSURE			(1 << 1)
#endif
#ifndef INPUT_FEATURE_ENABLE_SYNC_RR120
#define INPUT_FEATURE_ENABLE_SYNC_RR120		(1 << 2)
#endif
#ifndef INPUT_FEATURE_ENABLE_VRR
#define INPUT_FEATURE_ENABLE_VRR			(1 << 3)
#endif
#ifndef INPUT_FEATURE_ENABLE_SYSINPUT_ENABLED
#define INPUT_FEATURE_ENABLE_SYSINPUT_ENABLED		(1 << 5)
#endif
#ifndef INPUT_FEATURE_ENABLE_PROX_LP_SCAN_ENABLED
#define INPUT_FEATURE_ENABLE_PROX_LP_SCAN_ENABLED	(1 << 6)
#endif
#ifndef INPUT_FEATURE_SUPPORT_OPEN_SHORT_TEST
#define INPUT_FEATURE_SUPPORT_OPEN_SHORT_TEST		(1 << 8)
#endif
#ifndef INPUT_FEATURE_SUPPORT_MIS_CALIBRATION_TEST
#define INPUT_FEATURE_SUPPORT_MIS_CALIBRATION_TEST	(1 << 9)
#endif
#ifndef INPUT_FEATURE_SUPPORT_INPUT_MONITOR
#define INPUT_FEATURE_SUPPORT_INPUT_MONITOR		(1 << 14)
#endif

#ifndef input_info
#define input_dbg(_mode, dev, fmt, ...)	dev_dbg(dev, "[sec_input] " fmt, ##__VA_ARGS__)
#define input_info(_mode, dev, fmt, ...)	dev_info(dev, "[sec_input] " fmt, ##__VA_ARGS__)
#define input_err(_mode, dev, fmt, ...)	dev_err(dev, "[sec_input] " fmt, ##__VA_ARGS__)
#define input_raw_info(mode, dev, fmt, ...)	input_info(mode, dev, fmt, ##__VA_ARGS__)
#define input_log_fix()			do { } while (0)
#define input_raw_data_clear()		do { } while (0)
#endif

#ifndef sec_debug_tsp_command_history
#define sec_debug_tsp_command_history(fmt, ...) do { } while (0)
#endif
#endif /* _SEC_CMD_H_ */
