#include "ControlTask.h"
#include "Arduino.h"
#include <iostream>
#include "Model.h"
#include "FreeRTOS.h"

static const char* LOG_TAG = "CONTROL";


ControlTask::ControlTask(int ssr_pin, int thermistor_pin, Model* model):
    _model(model),
    _pid_Kp(1/4.0),
    _ssr_pin(ssr_pin),
    _thermistor_pin(thermistor_pin),
    _thermistor(_thermistor_pin),
    _setpoint_temp_c(INITIAL_TEMP),
    _pid(_setpoint_temp_c, _pid_Kp, 0, 0, 0, 1),
    PID_PERIOD_MS(2000),
    PROP_CONTROL_CYCLE_DUR_MS(500.0),
    PROP_CONTROL_NUM_CYCLES(26),
    _proportional_controller(
        PROP_CONTROL_CYCLE_DUR_MS,
        PROP_CONTROL_NUM_CYCLES,
        std::bind(&ControlTask::ssr_enable, this),
        std::bind(&ControlTask::ssr_disable, this),
        0.0,
        std::bind(&ControlTask::pid_tick, this)),
    _pid_last_update_ms(millis()),
    _ssr_control(),
    _ssr_enabled()
{
    setCore(1);
    assert(model);
}

void ControlTask::run(void *data) {
    int next_cycle_delta_ms = 0;
    while (true) {
        ControlMsg msg{};
        while (xQueueReceive(_model->control_msg_q, &msg, next_cycle_delta_ms / portTICK_PERIOD_MS)) {
            _setpoint_temp_c = msg.setpoint_temp_c;
            _pid.change_setpoint(_setpoint_temp_c);
            ESP_LOGD(LOG_TAG, "Setpoint changed %f", _setpoint_temp_c);
        }
        pid_tick();
        unsigned long next_cycle_ms = _proportional_controller.heartbeat_next_ms(millis());
        next_cycle_delta_ms = std::max(next_cycle_ms - millis(), 0UL);
        double th_temp_c = _thermistor.celsius();
        ESP_LOGD(LOG_TAG, "next_cycle_delta_ms: %d", next_cycle_delta_ms);

        //delay(min(PID_PERIOD_MS, next_cycle_delta_ms));
        //delay(static_cast<int>(next_cycle_delta_ms));
    }
}

void ControlTask::pid_tick() {
    double delta_ms = millis() - _pid_last_update_ms;
    _ssr_control = _pid.update_ms(_model->probe_temp_c, delta_ms);
    _pid_last_update_ms = millis();
    _proportional_controller.set_duty_cycle(_ssr_control);
    _model->ssr_control = _ssr_control;
}

void ControlTask::ssr_enable() {
    _ssr_enabled = true;
    _model->ssr_enabled = _ssr_enabled;
    digitalWrite(_ssr_pin, HIGH);
}

void ControlTask::ssr_disable() {
    _ssr_enabled = false;
    _model->ssr_enabled = _ssr_enabled;
    digitalWrite(_ssr_pin, LOW);
}