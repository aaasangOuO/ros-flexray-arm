#ifndef __TSDEV_API_USRMODULE_TYPES_H
#define __TSDEV_API_USRMODULE_TYPES_H
#include "tsdev_types.h"
#include "tsdev_api_base_types.h"

enum usrmodule_cmd_t
{
    USRMODULE_CMD_START_DOWNLOAD_IMAGE = 0,
    USRMODULE_CMD_START_RUN_IMAGE,
    USRMODULE_CMD_SET_RUN_IMAGE_TIME,
    USRMODULE_CMD_SET_CYCLE_IMAGE_TIME,
    USRMODULE_CMD_STOP_RUN_IMAGE,
    USRMODULE_CMD_ENABLE_AUTOSTART,
    USRMODULE_CMD_TYPE_MAX_CNT,
};
struct tsdev_dev_usrmodule_cmd_t
{
    uint8_t cmd_type;
    uint8_t rev[7];
    uint32_t image_runtime;
};
// total_len: total len of transmit (TX/RX)
// data: data trans complete of this callback
typedef void (*tsdev_usrmodule_data_trans_callback_t)(tsdev_handle_t handle,
                                                uint64_t total_len,
                                                const uint8_t *data,
                                                uint16_t len,
                                                tsdev_err_t err);

typedef tsdev_err_t (*tsdev_dev_usrmodule_cmd_event_t)(tsdev_handle_t handle, void* usr_arg, tsdev_tsmsg_t msg,
 uint16_t fdid, uint16_t fsize, const struct tsdev_dev_usrmodule_cmd_t* cmd_p);

#endif
