#ifndef RADAR_H
#define RADAR_H

#include <stdint.h>
#include <stdbool.h>
#include "driver/twai.h"
#include "esp_err.h"

// ---------------- FRAME STRUCT ----------------
typedef struct {
    uint32_t id;
    uint8_t data[8];
} radar_frame_t;

// ---------------- INIT ----------------
static inline esp_err_t radar_init(gpio_num_t tx, gpio_num_t rx)
{
    twai_general_config_t g_config = TWAI_GENERAL_CONFIG_DEFAULT(tx, rx, TWAI_MODE_NORMAL);
    twai_timing_config_t t_config = TWAI_TIMING_CONFIG_500KBITS();

    // ACCEPT ALL IDs
    twai_filter_config_t f_config = TWAI_FILTER_CONFIG_ACCEPT_ALL();

    esp_err_t ret;

    ret = twai_driver_install(&g_config, &t_config, &f_config);
    if (ret != ESP_OK) return ret;

    return twai_start();
}

// ---------------- RECEIVE ----------------
static inline bool radar_receive(radar_frame_t *frame)
{
    twai_message_t msg;

    if (twai_receive(&msg, pdMS_TO_TICKS(10)) == ESP_OK)
    {
        if (msg.data_length_code == 8)
        {
            frame->id = msg.identifier;

            for (int i = 0; i < 8; i++)
                frame->data[i] = msg.data[i];

            return true;
        }
    }
    return false;
}

// ---------------- RAW ACCESS ----------------
static inline uint8_t radar_object_id(const radar_frame_t *f)
{
    return (f->data[6] >> 4) & 0x0F;
}

static inline uint8_t radar_signal_power(const radar_frame_t *f)
{
    return f->data[5];
}

// ---------------- PHYSICAL VALUES ----------------

// Distance (meters)
static inline float radar_distance(const radar_frame_t *f)
{
    return f->data[0] * 0.25f;
}

// Angle (degrees)
static inline float radar_angle(const radar_frame_t *f)
{
    return f->data[1] - 128.0f;
}

// Speed (km/h)
static inline float radar_speed(const radar_frame_t *f)
{
    return (f->data[4] * 0.5f) - 128.0f;
}

// X coordinate (meters)
static inline float radar_x(const radar_frame_t *f)
{
    return f->data[2] * 0.025f;
}


// Y coordinate (meters)
static inline float radar_y(const radar_frame_t *f)
{
    return (f->data[3] * 0.025f) - 128.0f;
}


#endif