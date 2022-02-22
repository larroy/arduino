#pragma once
#include "Task.h"
#include <DallasTemperature.h>
#include "thermistor.h"

#define MEAS_TASK_PERIOD_MS 1000

struct Model;

class MeasTask : public Task {
public:
    MeasTask(Model* model, int ow_wire_pin, int th_pin);
    virtual void run(void* data=nullptr) override;
    float probe_temp_c();
    float ther_temp_c();
    bool in_alarm();
    bool probe_error();
    bool ther_error();
    void send_control_alarm_msg();

    Model* _model;
    int _ow_wire_pin;
    int _th_pin;
    OneWire _oneWire;
    DallasTemperature _dallas_temp;
    thermistor::Thermistor _thermistor;
    bool _probe_error;
    bool _ther_error;
};