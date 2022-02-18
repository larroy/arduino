#pragma once
namespace thermistor {

class ThermistorImpl;

class Thermistor {
public:
    Thermistor(int adc_pin, double lpf_tau_s = 0.100);
    ~Thermistor();
    double celsius();
    bool failure_detected();
private:
    ThermistorImpl* _pimpl=nullptr;
};

} // end ns