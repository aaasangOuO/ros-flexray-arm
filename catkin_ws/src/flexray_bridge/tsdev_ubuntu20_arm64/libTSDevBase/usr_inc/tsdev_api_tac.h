/**
 * Copyright (c) 2025:Shanghai TOSUN Technology Ltd.
 */
#ifndef __TSDEV_API_TAC_H
#define __TSDEV_API_TAC_H

#include "tsdev_types.h"
#include "tsdev_api_tac_types.h"

#ifdef __cplusplus
extern "C"
{
#endif
    // in json format
    TSDEV_API tsdev_api_tac_read_hw_info(tsdev_handle_t handle,
                                         void* usr_arg,
                                         tsdev_tac_cmd_event_t cmd_evt,
                                         tsdev_tac_data_event_t data_evt,
                                         uint32_t timeout_ms);

    TSDEV_API tsdev_api_tac_download_image(tsdev_handle_t handle,
                                           const uint8_t *image,
                                           uint64_t length,
                                           void* usr_arg,
                                           tsdev_tac_cmd_event_t cmd_evt,
                                           tsdev_tac_data_event_t data_evt,
                                           uint32_t timeout_ms);

#ifdef __cplusplus
}
#endif

#endif
