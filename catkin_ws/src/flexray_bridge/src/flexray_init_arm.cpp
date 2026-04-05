#include <iostream>
#include <cstring>

// ARM64 TSDevBase SDK headers (from libTSDevBase/usr_inc)
#include "tsdev_host_lib_c.h"
#include "tsdev_api_flexray.h"
#include "tsdev_api_flexray_types.h"


// 说明：把原来基于 TSCAN(x86) 的 InitFlexrayNode，改成基于 TSDevBase(arm64) 的版本。
// 这里把 x86 的 controllerConfig 55 个字段全部迁移，保证行为一致。
// 帧触发器列表（原 TLibTrigger_def[]）在新 SDK 里并入 tsdev_flexray_frame_config 的扁平数组里。

static inline void setTrigger(struct tsdev_flexray_frame_config& fc,
                              int idx,
                              uint8_t frame_idx,
                              uint16_t slot_id,
                              uint8_t cycle_code,
                              uint8_t config_byte)
{
    fc.frame_length_idx[idx] = frame_idx;
    fc.slot_id[idx]          = slot_id;
    fc.cycle_code[idx]       = cycle_code;
    fc.config_byte[idx]      = config_byte;
    fc.rev_byte[idx]         = 0;
}

void InitFlexrayNode(tsdev_handle_t handle, int node_idx)
{
    tsdev_TPC_FlexrayConfig cfg{};
    std::memset(&cfg, 0, sizeof(cfg));
    cfg.node_idx = static_cast<uint8_t>(node_idx);
    cfg.type     = 0; // 0=两者(控制器+帧)，按文档定义

    // ---------------- controller config（完全对齐 x86） ----------------
    auto& controllerConfig = cfg.controllerConfig;

    controllerConfig.NETWORK_MANAGEMENT_VECTOR_LENGTH = 0;
    controllerConfig.PAYLOAD_LENGTH_STATIC            = 14;
    controllerConfig.LATEST_TX                        = 110;

    controllerConfig.T_S_S_TRANSMITTER        = 11;
    controllerConfig.CAS_RX_LOW_MAX           = 87;
    controllerConfig.SPEED                    = 1;
    controllerConfig.WAKE_UP_SYMBOL_RX_WINDOW = 151;

    // x86 里最终使用 33（未区分通道）
    controllerConfig.WAKE_UP_PATTERN = 33;

    controllerConfig.WAKE_UP_SYMBOL_RX_IDLE = 29;
    controllerConfig.WAKE_UP_SYMBOL_RX_LOW  = 25;
    controllerConfig.WAKE_UP_SYMBOL_TX_IDLE = 90;
    controllerConfig.WAKE_UP_SYMBOL_TX_LOW  = 30;

    controllerConfig.channelAConnectedNode     = 1;
    controllerConfig.channelBConnectedNode     = 1;
    controllerConfig.channelASymbolTransmitted = 1;
    controllerConfig.channelBSymbolTransmitted = 1;
    controllerConfig.ALLOW_HALT_DUE_TO_CLOCK   = 1;
    controllerConfig.SINGLE_SLOT_ENABLED       = 0;
    controllerConfig.wake_up_idx               = 0;

    controllerConfig.ALLOW_PASSIVE_TO_ACTIVE = 0;
    controllerConfig.COLD_START_ATTEMPTS     = 0;
    controllerConfig.synchFrameTransmitted   = 0;
    controllerConfig.startupFrameTransmitted = 0;

    controllerConfig.LISTEN_TIMEOUT = 802404;
    controllerConfig.LISTEN_NOISE   = 2;

    controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE = 4;
    controllerConfig.MAX_WITHOUT_CLOCK_CORRECTION_FATAL   = 8;

    controllerConfig.MICRO_PER_CYCLE = 400000;
    controllerConfig.Macro_Per_Cycle = 5000;

    // 
    controllerConfig.SYNC_NODE_MAX = 12;
    controllerConfig.MICRO_INITIAL_OFFSET_A = 48;
    controllerConfig.MICRO_INITIAL_OFFSET_B = 48;
    controllerConfig.MACRO_INITIAL_OFFSET_A = 7;
    controllerConfig.MACRO_INITIAL_OFFSET_B = 7;
    controllerConfig.N_I_T = 39;
    controllerConfig.OFFSET_CORRECTION_START = 4993;
    controllerConfig.DELAY_COMPENSATION_A = 1;
    controllerConfig.DELAY_COMPENSATION_B = 1;
    controllerConfig.CLUSTER_DRIFT_DAMPING = 2;
    controllerConfig.DECODING_CORRECTION = 111;
    controllerConfig.ACCEPTED_STARTUP_RANGE = 212;
    controllerConfig.MAX_DRIFT = 1202;
    controllerConfig.STATIC_SLOT = 50;
    controllerConfig.NUMBER_OF_STATIC_SLOTS = 80;
    controllerConfig.MINISLOT = 8;
    controllerConfig.NUMBER_OF_MINISLOTS = 120;
    controllerConfig.DYNAMIC_SLOT_IDLE_PHASE = 1;
    controllerConfig.ACTION_POINT_OFFSET = 5;
    controllerConfig.MINISLOT_ACTION_POINT_OFFSET = 4;
    controllerConfig.OFFSET_CORRECTION_OUT = 186;
    controllerConfig.RATE_CORRECTION_OUT = 1202;
    controllerConfig.EXTERN_OFFSET_CORRECTION = 0;
    controllerConfig.EXTERN_RATE_CORRECTION = 0;
    controllerConfig.config_byte1 = 1;
    controllerConfig.config_byte = 0xbF;

    // ---------------- frame config（对齐 x86：frameLen=28，slot=11/70，cycle=2） ----------------
    auto& frameConfig = cfg.frameConfig;

    frameConfig.frame_cnt   = 2;
    frameConfig.trigger_cnt = 2;

    frameConfig.frame_length[0] = 28;
    frameConfig.frame_length[1] = 28;

    // 触发器 0：slot 11, cycle_code=2, config=0x03
    setTrigger(frameConfig, 0, /*frame_idx*/0, /*slot*/11, /*cycle*/2, /*cfg*/0x03);

    // 触发器 1：slot 70, cycle_code=2, config=0x43
    setTrigger(frameConfig, 1, /*frame_idx*/1, /*slot*/70, /*cycle*/2, /*cfg*/0x43);

    // ---------------- apply to device ----------------
    tsdev_err_t ret = tsdev_api_flexray_set_controller_frametrigger(handle, &cfg);
    if (ret == 0)
        std::cout << "✓ Config FlexRay node " << node_idx << " Success!" << std::endl;
    else
        std::cout << "✗ Config FlexRay node " << node_idx << " Failed, ret=" << ret << std::endl;
}
