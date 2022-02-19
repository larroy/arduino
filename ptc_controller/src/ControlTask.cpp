#include "ControlTask.h"
#include "Arduino.h"
#include <iostream>



ControlTask::ControlTask(int ssr_pin, int thermistor_pin):
    _control_msg_q_sz(5),
    _state_msg_q_sz(5),
    _control_msg_q(xQueueCreate(_control_msg_q_sz, sizeof(ControlMsg))),
    _state_msg_q(xQueueCreate(_state_msg_q_sz, sizeof(StateMsg))),
    _pid_Kp(1/4.0),
    _ssr_pin(ssr_pin),
    _thermistor_pin(thermistor_pin),
    _thermistor(_thermistor_pin),
    _pid(_control_state.temp_setpoint_c, _pid_Kp, 0, 0, 0, 1),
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
    _control_state(),
    _pid_last_update_ms(millis()),
    _ssr_control(),
    _ssr_enabled()
{

}

void ControlTask::run(void *data) {
    while (true) {
        while (xQueueReceive(_control_msg_q, &_control_state, 0)) {
        }
        _pid.change_setpoint(_control_state.temp_setpoint_c);
        pid_tick();
        double next_cycle_ms = _proportional_controller.heartbeat_next_ms(millis());
        double next_cycle_delta_ms = max(next_cycle_ms - millis(), 0.0);
        //delay(min(PID_PERIOD_MS, next_cycle_delta_ms));
        StateMsg state_msg;
        state_msg.ssr_control = _ssr_control;
        state_msg.ssr_enabled = _ssr_enabled;
        xQueueSend(_state_msg_q, &state_msg, 0);
        double th_temp_c = _thermistor.celsius();
        std::cout << th_temp_c << std::endl;
        delay(next_cycle_delta_ms);
    }
}

void ControlTask::pid_tick() {
    double delta_ms = millis() - _pid_last_update_ms;
    _ssr_control = _pid.update_ms(_control_state.temp_meas_c, delta_ms);
    _pid_last_update_ms = millis();
    _proportional_controller.set_duty_cycle(_ssr_control);
}

void ControlTask::ssr_enable() {
    _ssr_enabled = true;
    digitalWrite(_ssr_pin, HIGH);
}

void ControlTask::ssr_disable() {
    _ssr_enabled = false;
    digitalWrite(_ssr_pin, LOW);
}