#pragma once


#include "FreeRTOS.h"

#define ABS_ZERO_TEMP -273.15
#define INITIAL_TEMP ABS_ZERO_TEMP
#define INITIAL_SETPOINT_TEMP 20
#define INITIAL_TEMP_PROBE 10 

enum ControlFlags: uint32_t {
    CLEAR = 0,
    ALARM = 1,
    ENABLE = 1 << 1
};

struct ControlMsg {
    ControlMsg():
        setpoint_temp_c(-273.15), 
        flags()
    {}
    double setpoint_temp_c = -273.15;
    uint32_t flags;
    void set_alarm_flag() {
        flags |= ControlFlags::ALARM;
    }
    void clear_flags() {
        flags = ControlFlags::CLEAR;
    }
    void set_enable_flag() {
        flags |= ControlFlags::ENABLE;
    }
    bool in_alarm() {
        return flags & ControlFlags::ALARM;
    }
    bool enabled() {
        return flags & ControlFlags::ENABLE;
    }
};


struct Model {
    Model() :
        control_msg_q_sz(8),
        control_msg_q(xQueueCreate(control_msg_q_sz, sizeof(ControlMsg))),
        setpoint_temp_c(INITIAL_SETPOINT_TEMP),
        ssr_enabled(),
        ssr_control(),
        probe_temp_c(INITIAL_TEMP_PROBE),
        th_temp_c(),
        in_alarm(),
        control_enabled()
    {}
    void send_control_enable(float x) {
        ControlMsg msg;
        control_enabled = true;
        setpoint_temp_c = x;
        msg.setpoint_temp_c = setpoint_temp_c;
        msg.set_enable_flag();
        auto res = xQueueSendToBack(control_msg_q, &msg, portMAX_DELAY);
        if (res != pdTRUE) {
            ESP_LOGE(LOG_TAG, "error sending to control queue");
        }
    }
    void send_control_disable() {
        ControlMsg msg;
        msg.setpoint_temp_c = setpoint_temp_c;
        control_enabled = false;
        auto res = xQueueSendToBack(control_msg_q, &msg, portMAX_DELAY);
        if (res != pdTRUE) {
            ESP_LOGE(LOG_TAG, "error sending to control queue");
        }
    }

    void send_change_setpoint(float x) {
        ControlMsg msg;
        setpoint_temp_c = x;
        msg.setpoint_temp_c = setpoint_temp_c;
        if (control_enabled)
            msg.set_enable_flag();
        auto res = xQueueSendToBack(control_msg_q, &msg, portMAX_DELAY);
        if (res != pdTRUE) {
            ESP_LOGE(LOG_TAG, "error sending to control queue");
        }

    }

    size_t control_msg_q_sz;
    xQueueHandle control_msg_q;
    float setpoint_temp_c;
    bool ssr_enabled;
    float ssr_control;
    float probe_temp_c;
    float th_temp_c;
    bool in_alarm;
    bool control_enabled;
};