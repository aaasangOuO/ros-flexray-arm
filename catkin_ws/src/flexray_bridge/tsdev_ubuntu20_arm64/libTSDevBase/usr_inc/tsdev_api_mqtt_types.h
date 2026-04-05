#ifndef __TSDEV_API_MQTT_TYPES_H__
#define __TSDEV_API_MQTT_TYPES_H__
#include "tsdev_api_base_types.h"

/*******************************************************************************
 * For mqtt API version 0.0
 ******************************************************************************/
struct tsdev_mqtt_client_config_t
{
    uint8_t sw_version; // 0:v0 1:v1
    uint8_t rev[7];
    union tsdev_mqtt_client_config_pars_t
    {
        uint8_t rev[1024];
        struct tsdev_mqtt_client_config_pars_v0_t
        {
            uint16_t sn_len;
            char sn[900];
        } v0;
        struct tsdev_mqtt_client_config_pars_v1_t
        {
            uint8_t http_address_ipv4[4]; // IP address
            uint8_t pad1[4];              // padding

            uint16_t http_address_ipv6[8]; // IP address
            uint16_t http_port;            // port
            uint8_t connect_type;          // 0:4g 1:wifi 2:ethernet
            uint8_t pad2[5];               // padding

            struct tsdev_mqtt_client_config_protocol_t
            {
                uint16_t keep_alive;         // uint:s
                uint8_t protocol_version;    // version first number ex��3, 4, 5
                uint8_t clean_session;       // 0:clean    1:not clean
                uint8_t qos_level;           // 0:at most; 1:at least; 2:just once
                uint8_t pad3[1];             // padding
                uint16_t connection_timeout; // uint:0.5s
            } protocol;

            struct tsdev_mqtt_client_config_topic_t
            {
                uint8_t sub_topic_nums;
                uint8_t pub_topic_nums;
                uint8_t pad4[6]; // padding

                struct tsdev_mqtt_client_config_topic_sub_t
                {
                    uint8_t sub_pub; // 1:sub 2:pub
                    uint8_t topic_len;
                    uint8_t pad5[6];
                    char topic[128];
                    uint8_t qos_level;
                    uint8_t pad6[7]; // padding
                } sub_list[1];
            } topic;
        } v1;
    } pars;
};

#endif