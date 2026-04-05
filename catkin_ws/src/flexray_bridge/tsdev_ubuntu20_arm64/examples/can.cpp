#include <stdio.h>
#include <string.h>

#include <chrono>
#include <condition_variable>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <sstream>
#include <thread>
#include <vector>

#include "../libTSDevBase/usr_inc/tsdev_host_lib_c.h"
#include <inttypes.h>

#define CAN_CHN_NUMS (4U)

struct can_example_runtime_t
{
    struct can_example_channel_t
    {
        int tx_cnt = 0;
        int rx_cnt = 0;
        int er_cnt = 0;
    } chn[CAN_CHN_NUMS];
};
static struct can_example_runtime_t runtime{};

static tsdev_err_t tsdev_can_cmd_event(tsdev_handle_t handle, void *usr_arg, tsdev_tsmsg_t msg,
                                       uint16_t rev, uint16_t fsize,
                                       const struct tsdev_THW_GetHWFDConf *data)
{
    printf("tsdev can chn {%d} config ok.\n\r", int(data->FIdx));
    return 0;
}

static tsdev_err_t tsdev_can_frame_event(tsdev_handle_t handle, void *usr_arg,
                                         tsdev_tsmsg_t msg, uint16_t rev,
                                         uint16_t fsize,
                                         const struct tsdev_canfd_rx_t *data)
{
    if (data->FStatusGrp & 0x80) // error frame
    {
        ++runtime.chn[data->FIdxChn].er_cnt;
    }
    else
    {
        if ((data->FStatusGrp & 0x01) != 0) // tx complete
        {
            ++runtime.chn[data->FIdxChn].tx_cnt;
        }
        else // rx complete
        {
            ++runtime.chn[data->FIdxChn].rx_cnt;
        }
    }
    return 0;
}
void tsdev_api_can_example(tsdev_handle_t handle)
{
    /**
     * 1. Config CAN channels.
     */
    tsdev_api_can_cmd_reg_event(handle, (void *)0x123, tsdev_can_cmd_event);
    for (int i = 0; i < CAN_CHN_NUMS; ++i)
    {
        tsdev_api_can_configure_baudrate_async(handle, i, 500, 2000, 1, 0, 1);
        // or by: tsdev_api_can_configure_regs_async
        // tsdev_api_can_configure_regs_async(tsdev_handle_t handle, const struct tsdev_TPC_FDHardwareConf* conf);
    }
    // wait some time until all channels are ready
    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // can frame rx thread
    bool rx_thread_exit = false;
    auto rx_fn = [&]()
    {
        while (!rx_thread_exit)
        {
            // try to read frames from receive fifo (max = 10000 in one time).
            tsdev_api_can_frame_receive(handle, (void *)0x123, 10000, tsdev_can_frame_event);
            // sleep some time
            std::this_thread::sleep_for(std::chrono::milliseconds(1));
        }
    };
    auto rx_thread = std::thread(rx_fn);
    // can frame tx thread
    int tx_frame_cnt = 10;
    while (--tx_frame_cnt)
    {
        for (int i = 0; i < CAN_CHN_NUMS; ++i)
        {
            struct tsdev_canfd_tx_t msg = {0};
            msg.FIdentifier = 0x1 + i;
            msg.FIdxChn = (uint8_t)i;
            msg.FCtrlGrp = 0x01;
            msg.FFDProperties = 0;
            msg.FDLC = 8; // DLC = 0, 1, 2 ... 15
            memset(msg.FData, 0xA5, 8);
            tsdev_api_can_transmit_async(handle, &msg);
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    // wait some time until all frames from devices are received
    std::this_thread::sleep_for(std::chrono::milliseconds(2000));
    rx_thread_exit = true;
    if (rx_thread.joinable())
    {
        rx_thread.join();
    }

    for (int i = 0; i < CAN_CHN_NUMS; ++i)
    {
        printf("channel {%d}, tx count %d\n\r", i, runtime.chn[i].tx_cnt);
        printf("channel {%d}, rx count %d\n\r", i, runtime.chn[i].rx_cnt);
        printf("channel {%d}, er count %d\n\r", i, runtime.chn[i].er_cnt);
    }
}
