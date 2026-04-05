#ifndef __TSDEV_API_TH7011_H
#define __TSDEV_API_TH7011_H
#include "tsdev_types.h"
#include "tsdev_api_disturb_can.h"
#include "tsdev_api_dev_th7012.h"

#ifdef __cplusplus
extern "C"
{
#endif

     /**
     * @delivering initialization data.
     * @param[in] handle pointer to tsdev handle.
     * @param[in] conf pointer to application layer specific data.
     * @param[in] timeout timeout in ms.
     * @return refer to tsdev_err_t.
     */
    TSDEV_API tsdev_api_th7011_init(tsdev_handle_t handle, const tsdev_th7011_can_Control_t* conf);

    /**
    * @sampling point test and secondary sampling point(unopen).
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @param[out] sample_point_result returned test results.
    * @return refer to tsdev_err_t.
    */
	TSDEV_API tsdev_api_tsdev_sample_point_test(tsdev_handle_t handle, const tsdev_sample_point_t* conf, tsdev_sample_point_result_t* sample_point_result);
	
    /**
    * @delivery disturb configuration.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_disturb_config(tsdev_handle_t handle, const tsdev_disturb_Frame_t* conf);

    /**
    * @delivery disturb configuration.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_disturb_config_trans(tsdev_handle_t handle, const tsdev_disturb_Frame_t* conf);

    /**
    * @delivering initialization data.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @param[in] timeout timeout in ms.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_send_can_frame(tsdev_handle_t handle, struct tsdev_tx_frame_config_t* conf);

    /**
    * @delivering frame sequence configuration data.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_send_sequence(tsdev_handle_t handle, tsdev_sequence_config_t* conf);

    /**
    * @delivering configuration of port data.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_port_config(tsdev_handle_t handle, tsdev_port_config_t* conf);

    /**
    * @delivering stop jamming command data.
    * @param[in] handle pointer to tsdev handle.
    * @param[in] conf pointer to application layer specific data.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_stop(tsdev_handle_t handle);

    /**
    * @Query Result.
    * @param[in] handle pointer to tsdev handle.
    * @param[out] times returns the result of the number of queries.
    * @return refer to tsdev_err_t.
    */
    TSDEV_API tsdev_api_th7011_query(tsdev_handle_t handle, times_query_t * times_query);
                                          

#ifdef __cplusplus
}
#endif

#endif