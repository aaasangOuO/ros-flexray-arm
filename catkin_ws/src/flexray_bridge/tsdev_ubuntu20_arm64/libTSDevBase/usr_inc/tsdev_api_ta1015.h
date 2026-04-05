#ifndef __TSDEV_API_TA1015_H
#define __TSDEV_API_TA1015_H
#include "tsdev_types.h"

#ifdef __cplusplus
extern "C"
{
#endif
#include <stdint.h>	
    // ----------------------------------------------------------arinc429------------------------------------------------ -
    // arinc429 api
    TSDEV_API tsdev_api_arinc429_send_tx_cmd_req(tsdev_handle_t handle, const struct tsdev_arinc429_tx_cmd_req_rsp_t* tx_cmd);
    TSDEV_API tsdev_api_arinc429_send_rx_cmd_req(tsdev_handle_t handle, const struct tsdev_arinc429_rx_cmd_req_rsp_t* rx_cmd);
    TSDEV_API tsdev_api_arinc429_tx_frm(tsdev_handle_t handle, const struct tsdev_arinc429_frm_tx_t* tx_frm);

    // arinc429 callback func
    TSDEV_API tsdev_api_arinc429_tx_cmd_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_tx_cmd_event_t event);
    TSDEV_API tsdev_api_arinc429_tx_cmd_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_tx_cmd_event_t event);
    TSDEV_API tsdev_api_arinc429_tx_cmd_unreg_events(tsdev_handle_t handle);

    TSDEV_API tsdev_api_arinc429_rx_cmd_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_rx_cmd_event_t event);
    TSDEV_API tsdev_api_arinc429_rx_cmd_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_rx_cmd_event_t event);
    TSDEV_API tsdev_api_arinc429_rx_cmd_unreg_events(tsdev_handle_t handle);

    TSDEV_API tsdev_api_arinc429_frm_done_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_frm_done_event_t event);
    TSDEV_API tsdev_api_arinc429_frm_done_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_arinc429_frm_done_event_t event);
    TSDEV_API tsdev_api_arinc429_frm_done_unreg_events(tsdev_handle_t handle);

    // ----------------------------------------------------------1553B-------------------------------------------------
    // 1553B api
    TSDEV_API tsdev_api_1553B_cmd_req(tsdev_handle_t handle, const struct tsdev_mil1553b_cmd_req_rsp_t* req_cmd);
    TSDEV_API tsdev_api_1553B_frm_tx(tsdev_handle_t handle, const struct tsdev_mil1553b_frm_tx_t* tx_frm);

    // 1553B callback func
    TSDEV_API tsdev_api_1553B_cmd_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_1553B_cmd_event_t event);
    TSDEV_API tsdev_api_1553B_cmd_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_1553B_cmd_event_t event);
    TSDEV_API tsdev_api_1553B_cmd_unreg_events(tsdev_handle_t handle);

    TSDEV_API tsdev_api_1553B_frm_done_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_1553B_frm_done_event_t event);
    TSDEV_API tsdev_api_1553B_frm_done_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_1553B_frm_done_event_t event);
    TSDEV_API tsdev_api_1553B_frm_done_unreg_events(tsdev_handle_t handle);

    // ----------------------------------------------------------uart-------------------------------------------------
    // uart api
    TSDEV_API tsdev_api_uart_cmd_req(tsdev_handle_t handle, const struct tsdev_uart_cmd_req_rsp_t* req_cmd);
    TSDEV_API tsdev_api_uart_frm_tx(tsdev_handle_t handle, const struct tsdev_uart_frm_tx_t* tx_frm);

    // uart callback func
    TSDEV_API tsdev_api_uart_cmd_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_uart_cmd_event_t event);
    TSDEV_API tsdev_api_uart_cmd_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_uart_cmd_event_t event);
    TSDEV_API tsdev_api_uart_cmd_unreg_events(tsdev_handle_t handle);

    TSDEV_API tsdev_api_uart_frm_done_reg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_uart_frm_done_event_t event);
    TSDEV_API tsdev_api_uart_frm_done_unreg_event(tsdev_handle_t handle, void* usr_arg, const tsdev_uart_frm_done_event_t event);
    TSDEV_API tsdev_api_uart_frm_done_unreg_events(tsdev_handle_t handle);

#ifdef __cplusplus
}
#endif

#endif