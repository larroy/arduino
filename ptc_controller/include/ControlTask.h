#pragma once

#include "Task.h"
#include "pid.h"
#include "proportional_controller.h"


struct Model;



class ControlTask : public Task {
public:
  ControlTask(int ssr_pin, Model* model);
  virtual void run(void* data=nullptr) override;
  void pid_tick();

  void ssr_enable();
  void ssr_disable();

private:
  Model* _model;
  const double _pid_Kp;
  int _ssr_pin;
  double _setpoint_temp_c;
  PID _pid;
  const double PID_PERIOD_MS;
  const double PROP_CONTROL_CYCLE_DUR_MS;
  const double PROP_CONTROL_NUM_CYCLES;
  ProportionalController _proportional_controller;
  unsigned long _pid_last_update_ms;
  bool _shutdown;
  bool _enabled;
};