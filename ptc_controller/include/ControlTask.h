#pragma once

#include "FreeRTOS.h"
#include "Task.h"
#include "pid.h"
#include "proportional_controller.h"
#include "thermistor.h"


struct ControlMsg {
    double temp_setpoint_c = -273.15;
    double temp_meas_c = 1e3;
};

struct StateMsg {
    double ssr_control = 0;
    bool ssr_enabled = false;
};

class ControlTask : public Task {
public:
  ControlTask(int ssr_pin, int thermistor_pin);
  virtual void run(void* data=nullptr) override;
  void pid_tick();
  xQueueHandle _control_msg_q;
  xQueueHandle _state_msg_q;
  void ssr_enable();  
  void ssr_disable();

private:
  const size_t _control_msg_q_sz = 5;
  const size_t _state_msg_q_sz = 5;
  const double _pid_Kp = 1/4.0;
  int _ssr_pin;
  int _thermistor_pin;
  thermistor::Thermistor _thermistor;
  PID _pid;
  ProportionalController _proportional_controller;
  ControlMsg _control_state;
  double _pid_last_update_ms;
  double _ssr_control = 0;
  bool _ssr_enabled = false;
  const double PID_PERIOD_MS = 2000;
  const double PROP_CONTROL_CYCLE_DUR_MS = 500.0;
  const double PROP_CONTROL_NUM_CYCLES = 26;
};