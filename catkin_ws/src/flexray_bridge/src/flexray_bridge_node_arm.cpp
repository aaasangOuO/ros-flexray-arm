#include <ros/ros.h>
#include <thread>
#include <atomic>
#include <cmath>
#include <cstring>
#include <mutex>
#include <unistd.h>

#include <sensor_msgs/Imu.h>
#include <sensor_msgs/NavSatFix.h>

#include "flexray_bridge/GetECUReport.h"
#include "flexray_bridge/SteerCmd.h"
#include "flexray_bridge/GpswithHeading.h"
#include "tsdev_host_lib_c.h"
#include "tsdev_api_flexray.h"
#include "tsdev_api_flexray_types.h"

// 把原来的 flexray_init.cpp 替换为 flexray_init_arm.cpp，或者把这个声明指向新实现
void InitFlexrayNode(tsdev_handle_t handle, int node_idx);

namespace {
using u8  = uint8_t;
using u16 = uint16_t;
using u32 = uint32_t;
using s16 = int16_t;
using s32 = int32_t;

// ======= AMDC_1 payload 字节布局（保持与x86 版本一致）=======
// 下面三个 offset 与 x86 的定义一致
constexpr int AMDC1_LON_BYTE     = 1;  // 1-based
constexpr int AMDC1_LAT_BYTE     = 5;  // 1-based
constexpr int AMDC1_HEADING_BYTE = 9;  // 1-based

// =======  slot id（保持一致）=======
constexpr u16 SLOT_AMDC1 = 11;   


// ================= 小工具：大端写 16/32 =================
inline void put_u16_be(u8 *data, int byte_index_1based, u16 value)
{
    const int i = byte_index_1based - 1;
    data[i]     = static_cast<u8>((value >> 8) & 0xFF);
    data[i + 1] = static_cast<u8>(value & 0xFF);
}

inline void put_s16_be(u8* data, int byte_index_1based, s16 value)
{
    put_u16_be(data, byte_index_1based, static_cast<u16>(value));
}

inline void put_s32_be(u8* data, int byte_index_1based, s32 value)
{
    const int i = byte_index_1based - 1;
    const u32 u = static_cast<u32>(value);
    data[i]     = static_cast<u8>((u >> 24) & 0xFF);
    data[i + 1] = static_cast<u8>((u >> 16) & 0xFF);
    data[i + 2] = static_cast<u8>((u >>  8) & 0xFF);
    data[i + 3] = static_cast<u8>(u & 0xFF);
}

inline u16 get_u16_be(const u8 *data, int byte_index_1based)
{
    const int i = byte_index_1based - 1;
    return (static_cast<u16>(data[i]) << 8) |
           static_cast<u16>(data[i + 1]);
}

inline s16 get_s16_be(const u8 *data, int byte_index_1based)
{
    return static_cast<s16>(get_u16_be(data, byte_index_1based));
}

// lon/lat(deg) -> int32(deg*1e7)（与 x86 保持一致）
inline s32 degToS32_1e7(double deg)
{
    return static_cast<s32>(std::lround(deg * 1e7));
}

// IMU quaternion -> yaw (rad)（与 x86 保持一致）
static inline double imuToYawRad(const sensor_msgs::Imu& imu)
{
    const double x = imu.orientation.x;
    const double y = imu.orientation.y;
    const double z = imu.orientation.z;
    const double w = imu.orientation.w;
    return std::atan2(2.0 * (w * z + x * y), 1.0 - 2.0 * (y * y + z * z));
}

// yaw(rad) -> uint16(0.01deg, [0,36000))（与 x86 保持一致）
static inline u16 yawRadToU16_0p01deg(double yaw_rad)
{
    double yaw_deg = yaw_rad * 180.0 / M_PI;
    yaw_deg = std::fmod(yaw_deg, 360.0);
    if (yaw_deg < 0.0) yaw_deg += 360.0;

    int v = static_cast<int>(std::lround(yaw_deg * 100.0)); // 0.01 deg
    v %= 36000;
    if (v < 0) v += 36000;
    return static_cast<u16>(v);
}

// TSDevBase 示例里用的日志回调（也可以改成 ROS_DEBUG 输出）
static void tsdev_log_out_callback(tsdev_handle_t, void*, tsdev_log_lvl_t, const char*)
{
    // 有需要可补充
}

} // namespace

class FlexrayRosBridge
{
public:
    explicit FlexrayRosBridge(ros::NodeHandle& nh)
        : nh_(nh), running_(false), handle_(nullptr)
    {
        // ROS I/O
        cmd_sub_ = nh_.subscribe("steercmd", 10, &FlexrayRosBridge::cmdCallback, this);
        chassis_pub_ = nh_.advertise<flexray_bridge::GetECUReport>("chassis_report", 10);

        // ===== 订阅 GPS / IMU + 发布 gps_with_heading（与原 x86 保持一致）=====
        gps_sub_ = nh_.subscribe("/gps/fix", 10, &FlexrayRosBridge::gpsCallBack, this);
        imu_sub_ = nh_.subscribe("/gps/imu", 50, &FlexrayRosBridge::imuCallBack, this);
        gps_heading_pub_ = nh_.advertise<flexray_bridge::GpswithHeading>("gps_with_heading", 10);

        // ---------------- TSDevBase: create -> scan -> open (ARM64) ----------------
        tsdev_host_usr_in_params_t params{};
        params.version = 0;
        params.defs.v0.fifo_depth = 100000; // 与官方示例一致，可按吞吐调大/调小

        tsdev_context_t ctx{};
        ctx.dev_type = tsdev_devtype_e::TSDEV_DEVTYPE_TSCAN; // 以SDK 定义为准
        ctx.log_cfg.enable = 1;
        ctx.log_cfg.log_level = TSDEV_LOG_LVL_INFO;
        ctx.log_cfg.log_out = tsdev_log_out_callback;

        tsdev_err_t ret = tsdev_api_create(&ctx, &params, &handle_);
        if (ret != 0 || !handle_) {
            throw std::runtime_error("tsdev_api_create failed");
        }

        // 设备扫描/打开：
        // ---------------- TSDevBase: create -> scan -> open (ARM64) ----------------
        tsdev_host_usr_in_params_t params{};
        params.version = 0;
        params.defs.v0.fifo_depth = 100000; // 可按吞吐调

        // ================= TSDevBase ARM SDK 正确初始化模板 =================
        tsdev_context_t ctx{};
        ctx.com = tsdev_com_usb;
        ctx.user = nullptr;

        tsdev_host_usr_in_params_t params{};
        params.version = 0;
        params.defs.v0.fifo_depth = 100000;

        tsdev_err_t ret = tsdev_api_create(&ctx, &handle_, &params);
        if (ret != 0 || handle_ == nullptr)
        {
            throw std::runtime_error("tsdev_api_create failed");
        }

        uint16_t scan_cnt = 0;
        ret = tsdev_api_scan(handle_, &scan_cnt, 1000, 1);
        if (ret != 0 || scan_cnt == 0)
        {
            tsdev_api_destroy(handle_);
            handle_ = nullptr;
            throw std::runtime_error("tsdev_api_scan found no device");
        }

        tsdev_info_t info{};
        ret = tsdev_api_get_info(handle_, 0, &info);
        if (ret != 0)
        {
            tsdev_api_destroy(handle_);
            handle_ = nullptr;
            throw std::runtime_error("tsdev_api_get_info failed");
        }

        ret = tsdev_api_open(handle_, info.uid, nullptr, 1000);
        if (ret != 0)
        {
            tsdev_api_destroy(handle_);
            handle_ = nullptr;
            throw std::runtime_error("tsdev_api_open failed");
        }
        ROS_INFO("FlexRay device opened, uid=%llu", (unsigned long long)info.uid);

        // 与 x86 一致：通常 node_idx=0
        InitFlexrayNode(handle_, 0);

        // 启动 RX 线程
        running_.store(true);
        rx_thread_ = std::thread(&FlexrayRosBridge::rxLoop, this);
    }

    ~FlexrayRosBridge()
    {
        running_.store(false);
        if (rx_thread_.joinable()) rx_thread_.join();

        if (handle_) {
            (void)tsdev_api_destroy(handle_);
            handle_ = nullptr;
        }
    }

private:
    void imuCallBack(const sensor_msgs::Imu::ConstPtr& msg)
    {
        const double yaw = imuToYawRad(*msg);
        last_yaw_rad_.store(yaw, std::memory_order_relaxed);
        has_imu_.store(true, std::memory_order_relaxed);

        std::lock_guard<std::mutex> lk(gps_mtx_);
        gpswithheading_.heading = static_cast<float>(yaw); // 与 x86 一致：存 yaw(rad)
    }

    void gpsCallBack(const sensor_msgs::NavSatFix::ConstPtr& gps)
    {
        last_lon_.store(gps->longitude, std::memory_order_relaxed);
        last_lat_.store(gps->latitude,  std::memory_order_relaxed);
        has_fix_.store(true, std::memory_order_relaxed);

        std::lock_guard<std::mutex> lk(gps_mtx_);
        gpswithheading_.header.stamp = ros::Time::now();
        gpswithheading_.header.frame_id = "gps";
        gpswithheading_.gps = *gps;
        gpswithheading_.roll  = 0.0f;
        gpswithheading_.pitch = 0.0f;
        gpswithheading_.mode  = 0;
    }

    // 与 x86 一致：把经纬度/航向角写进 AMDC_1 的后续字节（必须在 transmit 之前）
    void packGpsImuIntoAmdc1(u8* d)
    {
        if (!d) return;

        if (has_fix_.load(std::memory_order_relaxed)) {
            const s32 lon_i = degToS32_1e7(last_lon_.load(std::memory_order_relaxed));
            const s32 lat_i = degToS32_1e7(last_lat_.load(std::memory_order_relaxed));
            put_s32_be(d, AMDC1_LON_BYTE, lon_i);
            put_s32_be(d, AMDC1_LAT_BYTE, lat_i);
        }
        if (has_imu_.load(std::memory_order_relaxed)) {
            const u16 hdg = yawRadToU16_0p01deg(last_yaw_rad_.load(std::memory_order_relaxed));
            put_u16_be(d, AMDC1_HEADING_BYTE, hdg); // 大端
        }

        // 发布 gps_with_heading（用锁保护的最新快照）
        {
            std::lock_guard<std::mutex> lk(gps_mtx_);
            gpswithheading_.header.stamp = ros::Time::now();
            gps_heading_pub_.publish(gpswithheading_);
        }
    }

    void cmdCallback(const flexray_bridge::SteerCmd::ConstPtr& msg)
    {
        if (!handle_) return;

        // ---- AMDC_1：把需要的控制量放入 payload，并发到 SLOT_AMDC1 ----
        tsdev_flexray_frame frame{};
        frame.FIdxChn              = 0;
        frame.FChannelMask         = 3;   // A+B
        frame.FDir                 = 1;   // Tx
        frame.FSlotId              = SLOT_AMDC1;
        frame.FFrameType           = 0;
        frame.FPayloadLength       = 28;
        frame.FActualPayloadLength = 28;
        frame.FCycleNumber         = 0;

        u8* d = frame.pars.FData;
        std::memset(d, 0, 254);

        //保持原来逻辑
        const s16 v_six  = static_cast<s16>(std::lround(msg->vel_six / 0.001f));
        const s16 v_max  = static_cast<s16>(std::lround(msg->vl / 0.001f));
        const s16 v_diff = static_cast<s16>(std::lround((msg->vl - msg->vr) / 0.001f));

        put_s16_be(d, 3, v_six);
        put_s16_be(d, 5, v_max);
        put_s16_be(d, 7, v_diff);

        // === 补齐 x86 的 GPS/IMU 打包 ===
        packGpsImuIntoAmdc1(d);

        // 发送
        (void)tsdev_api_flexray_transmit_async(handle_, &frame);
    }

        void handleFlexrayFrame(const tsdev_flexray_frame &fr)
    {
        if (fr.FFrameType != 0) return; // 只要普通帧
        // 暂时注释：与原 x86 一致
        // if (fr.FDir != 0) return; // 只要接收帧（0 = Rx）

        static flexray_bridge::GetECUReport state;
        state.header.stamp = ros::Time::now();

        const u8 *d = fr.pars.FData;

        // 打印 28 字节（与原 x86 一致）
        char buf[3 * 28 + 1] = {0};  // "XX " * 28 + '\0'
        char *p = buf;
        for (int i = 0; i < 28; ++i) {
            p += sprintf(p, "%02X ", d[i]);
        }

        // ROS_INFO("FR RX: ch=%d slot=%d cycle=%d len=%d dir=%d data[0..27]=%s",
        //     fr.FIdxChn,
        //     fr.FSlotId,
        //     fr.FCycleNumber,
        //     fr.FActualPayloadLength,
        //     fr.FDir,
        //     buf);

        bool updated = false;

        if (fr.FSlotId == SLOT_MFSW1)
        {
            s16 raw = get_s16_be(d, MFSW1_STEER_BYTE);
            float steering_deg = static_cast<float>(raw) * 0.1f;

            state.steering_deg = steering_deg;
            updated = true;
        }
        else if (fr.FSlotId == SLOT_EMT1 && fr.FCycleNumber % 2 == 0)
        {
            // 读写逻辑中各个字节位置需要冯思环检查
            u8 gear = d[EMT1_GEAR_BYTE - 1];
            u16 v_raw = get_u16_be(d, EMT1_SPEED_BYTE);
            float speed_kph = static_cast<float>(v_raw) * 0.1f;

            state.gear = gear;
            state.speed_kph = speed_kph;
            updated = true;
        }
        else if (fr.FSlotId == SLOT_EMT2)
        {
            u16 left_raw  = get_u16_be(d, EMT2_LEFT_RPM_BYTE);
            u16 right_raw = get_u16_be(d, EMT2_RIGHT_RPM_BYTE);
            float left_rpm  = static_cast<float>(left_raw)  - 10000.0f;
            float right_rpm = static_cast<float>(right_raw) - 10000.0f;

            state.left_rpm  = left_rpm;
            state.right_rpm = right_rpm;
            updated = true;
        }
        else if (fr.FSlotId == SLOT_EMT3 && fr.FCycleNumber % 2 == 0)
        {
            u16 left_wheel_rpm     = get_u16_be(d, EMT3_LEFT_WHEEL_RPM_BYTE);
            u16 right_wheel_rpm    = get_u16_be(d, EMT3_RIGHT_WHEEL_RPM_BYTE);
            u16 left_wheel_torque  = get_u16_be(d, EMT3_LEFT_WHEEL_TORQUE_BYTE);
            u16 right_wheel_torque = get_u16_be(d, EMT3_RIGHT_WHEEL_TORQUE_BYTE);

            float left_mps  = static_cast<float>(left_wheel_rpm)  * 0.001f - 25.0f;
            float right_mps = static_cast<float>(right_wheel_rpm) * 0.001f - 25.0f;

            // 你这里扭矩到底要不要做 offset/scale 取决于协议表
            // 先按你现在“直接读原始值”的写法塞进 state
            float left_nm  = static_cast<float>(left_wheel_torque) * 2.0f - 65535;
            float right_nm = static_cast<float>(right_wheel_torque) * 2.0f - 65535;

            state.left_wheel_speed_mps  = left_mps;
            state.right_wheel_speed_mps = right_mps;
            state.left_wheel_torque_nm  = left_nm;
            state.right_wheel_torque_nm = right_nm;
            updated = true;
        }

        if (updated)
        {
            chassis_pub_.publish(state);
            ROS_INFO("publish successful");
        }
    }


        static void flexray_rx_event(tsdev_handle_t,
                                void* usr_arg,
                                tsdev_tsmsg_t,
                                uint16_t,
                                uint16_t,
                                const struct tsdev_flexray_frame* data)
        {
        auto* self = static_cast<FlexrayRosBridge*>(usr_arg);
        if (!self || !data) return;
        self->handleFlexrayFrame(*data);
        }

        void rxLoop()
        {
            while (ros::ok() && running_.load())
            {
                (void)tsdev_api_flexray_receive(handle_, this, 128, flexray_rx_event);
                usleep(1000);
            }
        }


private:
    ros::NodeHandle nh_;
    ros::Subscriber cmd_sub_;
    ros::Subscriber gps_sub_;
    ros::Subscriber imu_sub_;
    ros::Publisher  chassis_pub_;
    ros::Publisher  gps_heading_pub_;

    std::atomic<bool> running_;
    std::thread rx_thread_;

    // 与 x86 版本保持一致：原子缓存最新定位/姿态，打包 AMDC_1 时用
    std::atomic<double> last_lon_{0.0};
    std::atomic<double> last_lat_{0.0};
    std::atomic<double> last_yaw_rad_{0.0};
    std::atomic<bool>   has_fix_{false};
    std::atomic<bool>   has_imu_{false};

    tsdev_handle_t handle_;

    std::mutex gps_mtx_;
    flexray_bridge::GpswithHeading gpswithheading_;
};

int main(int argc, char** argv)
{
    ros::init(argc, argv, "flexray_bridge_node");
    ros::NodeHandle nh;
    try
    {
        FlexrayRosBridge node(nh);
        ros::spin();
    }
    catch (const std::exception& e)
    {
        ROS_ERROR("Init failed: %s", e.what());
        return 1;
    }
    return 0;
}
