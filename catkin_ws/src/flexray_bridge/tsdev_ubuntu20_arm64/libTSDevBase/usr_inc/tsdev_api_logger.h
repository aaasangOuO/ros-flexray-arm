#ifndef __TSDEV_API_LOGGER_H
#define __TSDEV_API_LOGGER_H
#include "tsdev_types.h"

#ifdef __cplusplus
extern "C"
{
#endif

    TSDEV_API tsdev_api_logger_reg_event(tsdev_handle_t handle, void *usr_arg, uint16_t FCommand, tsdev_logger_event_t event);

    TSDEV_API tsdev_api_logger_unreg_event(tsdev_handle_t handle, void *usr_arg, uint16_t FCommand, tsdev_logger_event_t event);

    TSDEV_API tsdev_api_logger_gps_reg_event(tsdev_handle_t handle, void* usr_arg, tsdev_logger_gps_event_t event);

    TSDEV_API tsdev_api_logger_gps_unreg_event(tsdev_handle_t handle, void* usr_arg, tsdev_logger_gps_event_t event);

    TSDEV_API tsdev_api_logger_unreg_events(tsdev_handle_t handle);

    /**
     * @brief set logger mode
     * @param[in] handle pointer to device handle
     * @param[in] cmd_p struct tsdev_logger_mode_pars_t
     * @return if 0, ok, else nok.
     * @note FCommand = 15
     */
    TSDEV_API tsdev_api_logger_set_mode(tsdev_handle_t handle, const struct tsdev_logger_mode_pars_t* pars_p);
    /**
     * @brief get record list, max nums is 128
     * @param[in] handle pointer to device handle
     * @return if 0, ok, else nok.
     * @note FCommand = 11, cmd response data (struct tsdev_logger_record_info_t)
     */
    TSDEV_API tsdev_api_logger_get_record(tsdev_handle_t handle, uint8_t index);
    /**
     * @brief delete record list
     * @param[in] handle pointer to device handle
     * @return if 0, ok, else nok.
     * @note FCommand = 11
     */
    TSDEV_API tsdev_api_logger_delete_record(tsdev_handle_t handle);
    /**
     * @brief start export
     * @param[in] handle pointer to device handle
     * @return if 0, ok, else nok.
     * @note FCommand = 13, cmd response data (struct tsdev_logger_record_info_t), to check progress
     */
    TSDEV_API tsdev_api_logger_start_export(tsdev_handle_t handle, uint8_t record_idx);
    /**
     * @brief stop export
     * @param[in] handle pointer to device handle
     * @return if 0, ok, else nok.
     * @note FCommand = 13, cmd response data (struct tsdev_logger_record_info_t)
     */
    TSDEV_API tsdev_api_logger_stop_export(tsdev_handle_t handle);
    /**
     * @brief set rtc date and time
     * @param[in] handle pointer to device handle
     * @param[in] config struct tsdev_rtc_config_t
     * @return if 0, ok, else nok.
     * @note FCommand = 16
     */
    TSDEV_API tsdev_api_logger_set_rtc(tsdev_handle_t handle, const struct tsdev_rtc_data_t* data);
    /**
     * @brief get rtc date and time
     * @param[in] handle pointer to device handle
     * @param[in] config struct tsdev_rtc_config_t
     * @return if 0, ok, else nok.
     * @note FCommand = 17
     */
    TSDEV_API tsdev_api_logger_get_rtc(tsdev_handle_t handle);
    /**
     * @brief set gps config param
     * @param[in] handle pointer to device handle
     * @param[in] config struct tsdev_gps_config_t
     * @return if 0, ok, else nok.
     * @note FCommand = 14
     */
    TSDEV_API tsdev_api_logger_set_gps(tsdev_handle_t handle, const struct tsdev_gps_config_t *config);

#ifdef __cplusplus
}
#endif

#endif