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

#include "tsdev_host_lib_c.h"
#include <inttypes.h>

#define MAX_FLEXRAY_CHANNEL_COUNT (2U)

class tsdev_api_flexray {
  public:
    tsdev_api_flexray() {}
    ~tsdev_api_flexray() {}

  public:
    struct tsdev_api_flexray_chn {
        int tx_cnt;
        int rx_cnt;
        int er_cnt;
    } chn[MAX_FLEXRAY_CHANNEL_COUNT];
};
static std::unique_ptr<tsdev_api_flexray> api_flexray;

static tsdev_err_t
tsdev_flexray_cmd_resp_event(tsdev_handle_t handle, void *usr_arg,
                             tsdev_tsmsg_t msg, uint16_t rev, uint16_t fsize,
                             const struct tsdev_THW_FlexrayResp *data) {
    printf("tsdev_THW_FlexrayResp: %d\n\r", data->node_idx);
    return 0;
}

static tsdev_err_t
tsdev_flexray_frame_event(tsdev_handle_t handle, void *usr_arg,
                          tsdev_tsmsg_t msg, uint16_t rev, uint16_t fsize,
                          const struct tsdev_flexray_frame *data) {
    return 0;
}

void tsdev_api_flexray_bridge_init(tsdev_handle_t handle) {
    tsdev_err_t err = tsdev_err_ok;

    struct tsdev_TPC_FlexrayCmdReq cmd_req = {0};
    struct tsdev_TPC_FlexrayConfig cfg_req = {0};

    memset(&cmd_req, 0, sizeof(cmd_req));
    memset(&cfg_req, 0, sizeof(cfg_req));

    /** stop flexrays */
    for (int i = 0; i < 2; ++i) {
        cmd_req.node_idx = i;
        cmd_req.action = 0;
        tsdev_api_flexray_cmdreq(handle, &cmd_req);
    }

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));

    // VGM - CHN_0
    cfg_req.node_idx = 0;
    cfg_req.type = 0;
    cfg_req.controllerConfig.NETWORK_MANAGEMENT_VECTOR_LENGTH = 8;
    cfg_req.controllerConfig.PAYLOAD_LENGTH_STATIC = 16;
    cfg_req.controllerConfig.REVERS_16 = 0;
    cfg_req.controllerConfig.LATEST_TX = 124;
    // __ prtc1Control
    cfg_req.controllerConfig.T_S_S_TRANSMITTER = 9;
    cfg_req.controllerConfig.CAS_RX_LOW_MAX = 87;
    cfg_req.controllerConfig.SPEED = 0;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_WINDOW = 301;
    cfg_req.controllerConfig.WAKE_UP_PATTERN = 43;
    // __ prtc2Control
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_IDLE = 59;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_LOW = 55;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_TX_IDLE = 180;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_TX_LOW = 60;
    // __ succ1Config
    cfg_req.controllerConfig.channelAConnectedNode = 1;
    cfg_req.controllerConfig.channelBConnectedNode = 1;
    cfg_req.controllerConfig.channelASymbolTransmitted = 1;
    cfg_req.controllerConfig.channelBSymbolTransmitted = 1;
    cfg_req.controllerConfig.ALLOW_HALT_DUE_TO_CLOCK = 1;
    cfg_req.controllerConfig.SINGLE_SLOT_ENABLED = 0; // FALSE_0, TRUE_1
    cfg_req.controllerConfig.wake_up_idx = 0;
    cfg_req.controllerConfig.ALLOW_PASSIVE_TO_ACTIVE = 2;
    cfg_req.controllerConfig.COLD_START_ATTEMPTS = 10;
    cfg_req.controllerConfig.synchFrameTransmitted = 1;
    cfg_req.controllerConfig.startupFrameTransmitted = 1;
    // __ succ2Config
    cfg_req.controllerConfig.LISTEN_TIMEOUT = 401202;
    cfg_req.controllerConfig.LISTEN_NOISE = 2; // 2_16
    // __ succ3Config
    cfg_req.controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE = 10;
    cfg_req.controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_FATAL = 14;
    cfg_req.controllerConfig.REVERS0 = 0;
    // __ gtuConfig
    // __ gtu01Config
    cfg_req.controllerConfig.MICRO_PER_CYCLE = 200000;
    // __ gtu02Config
    cfg_req.controllerConfig.Macro_Per_Cycle = 5000;
    cfg_req.controllerConfig.SYNC_NODE_MAX = 8;
    cfg_req.controllerConfig.REVERS1 = 0;
    // __ gtu03Config
    cfg_req.controllerConfig.MICRO_INITIAL_OFFSET_A = 31;
    cfg_req.controllerConfig.MICRO_INITIAL_OFFSET_B = 31;
    cfg_req.controllerConfig.MACRO_INITIAL_OFFSET_A = 11;
    cfg_req.controllerConfig.MACRO_INITIAL_OFFSET_B = 11;
    // __ gtu04Config
    cfg_req.controllerConfig.N_I_T = 44;
    cfg_req.controllerConfig.OFFSET_CORRECTION_START = 4981;
    // __ gtu05Config
    cfg_req.controllerConfig.DELAY_COMPENSATION_A = 1;
    cfg_req.controllerConfig.DELAY_COMPENSATION_B = 1;
    cfg_req.controllerConfig.CLUSTER_DRIFT_DAMPING = 2;
    cfg_req.controllerConfig.DECODING_CORRECTION = 48;
    // __ gtu06Config
    cfg_req.controllerConfig.ACCEPTED_STARTUP_RANGE = 212;
    cfg_req.controllerConfig.MAX_DRIFT = 601;
    // __ gtu07Config
    cfg_req.controllerConfig.STATIC_SLOT = 61;
    cfg_req.controllerConfig.NUMBER_OF_STATIC_SLOTS = 60;
    // __ gtu08Config
    cfg_req.controllerConfig.MINISLOT = 10;
    cfg_req.controllerConfig.REVERS2 = 0;
    cfg_req.controllerConfig.NUMBER_OF_MINISLOTS = 129;
    // __ gtu09Config
    cfg_req.controllerConfig.DYNAMIC_SLOT_IDLE_PHASE = 0;
    cfg_req.controllerConfig.ACTION_POINT_OFFSET = 9;
    cfg_req.controllerConfig.MINISLOT_ACTION_POINT_OFFSET = 3;
    cfg_req.controllerConfig.REVERS3 = 0;
    // __ gtu10Config
    cfg_req.controllerConfig.OFFSET_CORRECTION_OUT = 378;
    cfg_req.controllerConfig.RATE_CORRECTION_OUT = 601;
    // __ gtu11Config
    cfg_req.controllerConfig.EXTERN_OFFSET_CORRECTION = 0;
    cfg_req.controllerConfig.EXTERN_RATE_CORRECTION = 0;

    cfg_req.controllerConfig.config_byte1 = 1;
    cfg_req.controllerConfig.config_byte = 191;

    // frame config
    cfg_req.frameConfig.frame_cnt = 1;
    cfg_req.frameConfig.trigger_cnt = 1;
    cfg_req.frameConfig.frame_length[0] = 32;
    cfg_req.frameConfig.slot_id[0] = 1;
    cfg_req.frameConfig.frame_length_idx[0] = 0;
    cfg_req.frameConfig.cycle_code[0] = 1;
    cfg_req.frameConfig.config_byte[0] = 49;

    tsdev_api_flexray_set_controller_frametrigger(handle, &cfg_req);

    // VDDM - CHN_1
    cfg_req.node_idx = 1;
    cfg_req.type = 0;
    cfg_req.controllerConfig.NETWORK_MANAGEMENT_VECTOR_LENGTH = 8;
    cfg_req.controllerConfig.PAYLOAD_LENGTH_STATIC = 16;
    cfg_req.controllerConfig.REVERS_16 = 0;
    cfg_req.controllerConfig.LATEST_TX = 124;
    // __ prtc1Control
    cfg_req.controllerConfig.T_S_S_TRANSMITTER = 9;
    cfg_req.controllerConfig.CAS_RX_LOW_MAX = 87;
    cfg_req.controllerConfig.SPEED = 0;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_WINDOW = 301;
    cfg_req.controllerConfig.WAKE_UP_PATTERN = 42;
    // __ prtc2Control
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_IDLE = 59;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_RX_LOW = 55;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_TX_IDLE = 180;
    cfg_req.controllerConfig.WAKE_UP_SYMBOL_TX_LOW = 60;
    // __ succ1Config
    cfg_req.controllerConfig.channelAConnectedNode = 1;
    cfg_req.controllerConfig.channelBConnectedNode = 1;
    cfg_req.controllerConfig.channelASymbolTransmitted = 1;
    cfg_req.controllerConfig.channelBSymbolTransmitted = 1;
    cfg_req.controllerConfig.ALLOW_HALT_DUE_TO_CLOCK = 1;
    cfg_req.controllerConfig.SINGLE_SLOT_ENABLED = 0; // FALSE_0, TRUE_1
    cfg_req.controllerConfig.wake_up_idx = 0;
    cfg_req.controllerConfig.ALLOW_PASSIVE_TO_ACTIVE = 2;
    cfg_req.controllerConfig.COLD_START_ATTEMPTS = 10;
    cfg_req.controllerConfig.synchFrameTransmitted = 1;
    cfg_req.controllerConfig.startupFrameTransmitted = 1;
    // __ succ2Config
    cfg_req.controllerConfig.LISTEN_TIMEOUT = 401202;
    cfg_req.controllerConfig.LISTEN_NOISE = 2; // 2_16
    // __ succ3Config
    cfg_req.controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE = 10;
    cfg_req.controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_FATAL = 14;
    cfg_req.controllerConfig.REVERS0 = 0;
    // __ gtuConfig
    // __ gtu01Config
    cfg_req.controllerConfig.MICRO_PER_CYCLE = 200000;
    // __ gtu02Config
    cfg_req.controllerConfig.Macro_Per_Cycle = 5000;
    cfg_req.controllerConfig.SYNC_NODE_MAX = 8;
    cfg_req.controllerConfig.REVERS1 = 0;
    // __ gtu03Config
    cfg_req.controllerConfig.MICRO_INITIAL_OFFSET_A = 31;
    cfg_req.controllerConfig.MICRO_INITIAL_OFFSET_B = 31;
    cfg_req.controllerConfig.MACRO_INITIAL_OFFSET_A = 11;
    cfg_req.controllerConfig.MACRO_INITIAL_OFFSET_B = 11;
    // __ gtu04Config
    cfg_req.controllerConfig.N_I_T = 44;
    cfg_req.controllerConfig.OFFSET_CORRECTION_START = 4981;
    // __ gtu05Config
    cfg_req.controllerConfig.DELAY_COMPENSATION_A = 1;
    cfg_req.controllerConfig.DELAY_COMPENSATION_B = 1;
    cfg_req.controllerConfig.CLUSTER_DRIFT_DAMPING = 2;
    cfg_req.controllerConfig.DECODING_CORRECTION = 48;
    // __ gtu06Config
    cfg_req.controllerConfig.ACCEPTED_STARTUP_RANGE = 212;
    cfg_req.controllerConfig.MAX_DRIFT = 601;
    // __ gtu07Config
    cfg_req.controllerConfig.STATIC_SLOT = 61;
    cfg_req.controllerConfig.NUMBER_OF_STATIC_SLOTS = 60;
    // __ gtu08Config
    cfg_req.controllerConfig.MINISLOT = 10;
    cfg_req.controllerConfig.REVERS2 = 0;
    cfg_req.controllerConfig.NUMBER_OF_MINISLOTS = 129;
    // __ gtu09Config
    cfg_req.controllerConfig.DYNAMIC_SLOT_IDLE_PHASE = 0;
    cfg_req.controllerConfig.ACTION_POINT_OFFSET = 9;
    cfg_req.controllerConfig.MINISLOT_ACTION_POINT_OFFSET = 3;
    cfg_req.controllerConfig.REVERS3 = 0;
    // __ gtu10Config
    cfg_req.controllerConfig.OFFSET_CORRECTION_OUT = 378;
    cfg_req.controllerConfig.RATE_CORRECTION_OUT = 601;
    // __ gtu11Config
    cfg_req.controllerConfig.EXTERN_OFFSET_CORRECTION = 0;
    cfg_req.controllerConfig.EXTERN_RATE_CORRECTION = 0;

    cfg_req.controllerConfig.config_byte1 = 1;
    cfg_req.controllerConfig.config_byte = 191;

    // frame config
    cfg_req.frameConfig.frame_cnt = 1;
    cfg_req.frameConfig.trigger_cnt = 1;
    cfg_req.frameConfig.frame_length[0] = 32;
    cfg_req.frameConfig.slot_id[0] = 2;
    cfg_req.frameConfig.frame_length_idx[0] = 0;
    cfg_req.frameConfig.cycle_code[0] = 22;
    cfg_req.frameConfig.config_byte[0] = 49;

    tsdev_api_flexray_set_controller_frametrigger(handle, &cfg_req);

    // should start 2 nodes at same time
    for (int i = 0; i < 2; ++i) {
        tsdev_api_flexray_start_net(handle, i);
    }
}

void tsdev_api_flexray_demo(tsdev_handle_t handle) {
    tsdev_api_flexray_cmd_register_event(handle, (void *)0x123,
                                         tsdev_flexray_cmd_resp_event);
    tsdev_api_flexray_bridge_init(handle);

    std::this_thread::sleep_for(std::chrono::milliseconds(1000));
    // flexray frame rx thread
    bool thread_exit = false;
    auto thread = std::thread([&]() {
        while (!thread_exit) {
            tsdev_api_flexray_receive(handle, (void *)0x123, 100000,
                                      tsdev_flexray_frame_event);
            std::this_thread::sleep_for(std::chrono::milliseconds(5));
        }
    });
    // CLI
    do {
        printf("Input 'q' to exit:");
        char cmd;
        std::cin >> cmd;
        if (cmd == 'q') {
            thread_exit = true;
            if (thread.joinable()) {
                thread.join();
            }
            break;
        } else {
            printf("Error command.\n\r");
        }
    } while (true);
    // show result
}