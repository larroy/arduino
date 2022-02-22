#pragma once


#include "FreeRTOS.h"

#define ABS_ZERO_TEMP -273.15
#define INITIAL_TEMP ABS_ZERO_TEMP
#define INITIAL_SETPOINT_TEMP 35 
#define INITIAL_TEMP_PROBE 10 

struct ControlMsg {
    double setpoint_temp_c = -273.15;
    bool in_alarm = false;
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
        in_alarm()
    {}
    void change_setpoint(float x) {
        setpoint_temp_c = x;
        ControlMsg msg;
        msg.setpoint_temp_c = setpoint_temp_c;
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
};