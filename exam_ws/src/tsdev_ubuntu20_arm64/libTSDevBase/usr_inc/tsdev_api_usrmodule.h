/**
 * Copyright (c) 2025:Shanghai TOSUN Technology Ltd.
 */
#ifndef __TSDEV_API_USRMODULE_H
#define __TSDEV_API_USRMODULE_H

#include "tsdev_types.h"
#include "tsdev_api_usrmodule_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    TSDEV_API tsdev_api_usrmodule_download_image(tsdev_handle_t handle,
                                           const uint8_t *image,
                                           uint64_t length,
                                           void* usr_arg,
                                           tsdev_dev_usrmodule_cmd_event_t cmd_evt,
                                           tsdev_usrmodule_data_trans_callback_t data_evt,
                                           uint32_t timeout_ms);

    TSDEV_API tsdev_api_usrmodule_send_cmd(tsdev_handle_t handle,
                                    uint8_t cmd_type, 
                                    uint32_t image_runtime);
                                    
    TSDEV_API tsdev_api_dev_usrmodule_cmd_reg_event(tsdev_handle_t handle,
        void* usr_arg,
        tsdev_dev_usrmodule_cmd_event_t event);

#ifdef __cplusplus
}
#endif

#endif
