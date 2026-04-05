#include "../libTSDevBase/usr_inc/tsdev_host_lib_c.h"
#include <string.h>
#include <stdio.h>

static void tsdev_log_out_callback(tsdev_handle_t handle, void *usr_arg, tsdev_log_lvl_t lvl, const char *msg)
{
    // do nothing
}

static tsdev_handle_t handle = nullptr;
static tsdev_err_t ret = tsdev_err_ok;
int main(const int argc, const char *argv[])
{
    /**
     * 1. parameters for tsdev library
     */
    static struct tsdev_host_usr_in_params_t params{};
    params.version = 0;
    // message receive fifo depth, default is 50
    params.defs.v0.fifo_depth = 100000;
    /**
     * 2. context for device handle (e.g. USB interface)
     */
    struct tsdev_context_t ctx{};
    ctx.dev_type = tsdev_devtype_usb_legacy_tc1017;
    ctx.com = tsdev_com_usb;
    ctx.min_print_lvl = tsdev_log_trace;
    ctx.com_par.usb.config0 = 0;
    ctx.usr_arg = nullptr;
    ctx.log_callback = tsdev_log_out_callback;
    /**
     * 3. create a handle for next operation of devices
     */
    ret = tsdev_api_create(&ctx, &handle, &params);
    if (ret != tsdev_err_ok)
    {
        printf("tsdev_api_create fail.\n\r");
        return -1;
    }
    /**
     * 4. scan available devices
     */
    uint16_t scan_cnt = 0;
    ret = tsdev_api_scan(handle, &scan_cnt, 1000, 1);
    if (scan_cnt == 0)
    {
        tsdev_api_destroy(handle);
        printf("tsdev_api_scan fail.\n\r");
        return -1;
    }
    for (uint16_t i = 0; i < scan_cnt; ++i)
    {
        struct tsdev_info_t info{};
        tsdev_api_get_info(handle, i, &info);
        printf("index: %d\n\r", i);
        printf("info.basic_info.dev_type: %d\n\r", info.basic_info.dev_type);
        printf("info.uid: ");
        for (uint8_t j = 0; j < 8; ++j)
        {
            printf("%2x", info.uid[j]);
        }
        printf("\n\r");
    }
    /**
     * 5. select device by index and open it (e.g. index == 0)
     */
    uint16_t index = 0;
    struct tsdev_info_t info{};
    tsdev_api_get_info(handle, index, &info);
    ret = tsdev_api_open(handle, info.uid, nullptr, 1000);
    if (ret != tsdev_err_ok)
    {
        tsdev_api_destroy(handle);
        printf("tsdev_api_open fail.\n\r");
        return -1;
    }
    /**
     * 6. run example here
     */
    extern void tsdev_api_can_example(tsdev_handle_t handle);
    tsdev_api_can_example(handle);
    /**
     * 7. close device and destroy handle
     */
    tsdev_api_close(handle);
    tsdev_api_destroy(handle);
    return 0;
}