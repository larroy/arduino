#include "MeasTask.h"
#include "Model.h"
#include <iostream>

static const char* LOG_TAG = "MEAS";

MeasTask::MeasTask(Model* model, int ow_bus_pin, int th_pin) : 
    _model(model),
    _ow_wire_pin(ow_bus_pin),
    _th_pin(th_pin),
    _oneWire(_ow_wire_pin),
    _dallas_temp(&_oneWire),
    _thermistor(_th_pin),
    _probe_error(false),
    _ther_error(false)
{
    assert(model);
}

float MeasTask::probe_temp_c() {
    _dallas_temp.requestTemperatures();
    float t = _dallas_temp.getTempCByIndex(0);
    if (t == DEVICE_DISCONNECTED_C) {
        _probe_error = true;
        _model->probe_temp_c = ABS_ZERO_TEMP;
    } else {
        _probe_error = false;
    }
    return t;
}

float MeasTask::ther_temp_c() {
    float t = _thermistor.celsius();
    if (t < -273)
        _ther_error = true;
    else
        _ther_error = false;
    return t;
}

bool MeasTask::in_alarm() {
    return _probe_error || _ther_error;
}

bool MeasTask::probe_error() {
    return _probe_error;
}

bool MeasTask::ther_error() {
    return _ther_error;
}

void MeasTask::send_control_alarm_msg() {
    ControlMsg msg;
    msg.set_alarm_flag();
    assert(!msg.enabled());
    msg.setpoint_temp_c = ABS_ZERO_TEMP;
    auto res = xQueueSendToFront(_model->control_msg_q, &msg, 500 / portTICK_PERIOD_MS);
    if (res != pdTRUE) {
        std::cout << "send_control_alarm_msg(): failed" << std::endl;
        //abort();
    }
}

void MeasTask::run(void* data) {
    while(true) {
        _model->probe_temp_c = probe_temp_c();
        _model->th_temp_c = ther_temp_c();
        _model->in_alarm = in_alarm();
        if (in_alarm())
            send_control_alarm_msg();
        delay(MEAS_TASK_PERIOD_MS);
    }
}