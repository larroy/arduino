#include "ControlTask.h"
#include "Arduino.h"
#include <iostream>
#include "Model.h"
#include "FreeRTOS.h"

static const char* LOG_TAG = "CONTROL";

static const int CONTROL_PERIOD_MS = 500;

ControlTask::ControlTask(int ssr_pin, Model* model):
    _model(model),
    _pid_Kp(1/4.0),
    _ssr_pin(ssr_pin),
    _setpoint_temp_c(_model->setpoint_temp_c),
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
        //std::bind(&ControlTask::pid_tick, this)),
        nullptr),
    _pid_last_update_ms(millis()),
    _shutdown(false),
    _enabled(false)
{
    setCore(1);
    assert(model);
    pinMode(_ssr_pin, OUTPUT);
}


void ControlTask::run(void *data) {
    int64_t next_cycle_delta_ms = 0;
    while (!_shutdown) {
        ControlMsg msg{};
        assert(next_cycle_delta_ms < std::numeric_limits<int>::max());
        int recv_wait = std::min(static_cast<int>(next_cycle_delta_ms), CONTROL_PERIOD_MS);
        while (xQueueReceive(_model->control_msg_q, &msg, recv_wait / portTICK_PERIOD_MS) == pdTRUE) {
            _setpoint_temp_c = msg.setpoint_temp_c;
            _pid.change_setpoint(_setpoint_temp_c);
            ESP_LOGD(LOG_TAG, "Setpoint changed %f", _setpoint_temp_c);
            if (! msg.enabled()) {
                ssr_disable();
                _enabled = false;
            } else {
                pid_tick();
                _enabled = true;
            }
            if (msg.in_alarm()) {
                _shutdown = true;
                goto SHUTDOWN;
            }
        }
        if (_enabled) {
            pid_tick();
            unsigned long heartbeat_t0 = millis();
            unsigned long next_cycle_ms = _proportional_controller.heartbeat_next_ms(heartbeat_t0);
            next_cycle_delta_ms = next_cycle_ms;
            next_cycle_delta_ms = std::max(next_cycle_delta_ms - static_cast<int64_t>(heartbeat_t0), 0LL);
            ESP_LOGD(LOG_TAG, "next_cycle_delta_ms: %d control: %f pid_set: %f", next_cycle_delta_ms, _model->ssr_control, _pid.setpoint);
        }
        //delay(min(PID_PERIOD_MS, next_cycle_delta_ms));
        //delay(static_cast<int>(next_cycle_delta_ms));
    }
SHUTDOWN:
    std::cout << "ControlTask shutdown due to alarm" << std::endl;
    ssr_disable();
}

void ControlTask::pid_tick() {
    ESP_LOGD(LOG_TAG, "pid_tick()");
    unsigned long delta_ms = millis() - _pid_last_update_ms;
    _model->ssr_control = _pid.update_ms(_model->probe_temp_c, delta_ms);
    _pid_last_update_ms = millis();
    _proportional_controller.set_duty_cycle(_model->ssr_control);
}

void ControlTask::ssr_enable() {
    _model->ssr_enabled = true;
    digitalWrite(_ssr_pin, HIGH);
}

void ControlTask::ssr_disable() {
    _model->ssr_enabled = false;
    digitalWrite(_ssr_pin, LOW);
}