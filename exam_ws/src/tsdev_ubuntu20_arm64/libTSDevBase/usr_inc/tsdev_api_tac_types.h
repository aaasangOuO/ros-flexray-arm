#ifndef __TSDEV_API_TAC_TYPES_H
#define __TSDEV_API_TAC_TYPES_H
#include "tsdev_api_base_types.h"

enum tsdev_tac_cmd_idx_t
{
    tsdev_tac_cmd_read_hw_info = 0,
    tsdev_tac_cmd_dowload_image,
    tsdev_tac_cmd_run_image,
    tsdev_tac_cmd_stop_image,
    tsdev_tac_cmd_del_image,
};

struct tsdev_tac_cmd_t
{
    uint16_t cmd_idx;
    uint16_t err_code; // tsdev_err_t
    uint8_t rev2[12];
};

typedef tsdev_err_t(*tsdev_tac_cmd_event_t)(tsdev_handle_t handle, void* usr_arg, tsdev_tsmsg_t msg,
    uint16_t rev, uint16_t fsize, const struct tsdev_tac_cmd_t* cmd);

// total_len: total len of transmit (TX/RX)
// data: data trans complete of this callback
typedef void (*tsdev_tac_data_event_t)(tsdev_handle_t handle,
                                       void* usr_arg,
                                       uint64_t total_len,
                                       const uint8_t *data,
                                       uint16_t len,
                                       tsdev_err_t err);

#endif
