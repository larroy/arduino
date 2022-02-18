#include <Thermistor.h>                        
#include <NTC_Thermistor.h>                    
#include "thermistor.h"
#include "utils.h"


static const int adc_pin = 35;                        
static const double Rth = 4700.0;                     
static const double adc_vref = 3.3;                   
static const double alpha = 0.8;                      
                                               
static const double REFERENCE_RESISTANCE = 10000;            
static const double NOMINAL_RESISTANCE = 111085;
static const double NOMINAL_TEMPERATURE = 25;
static const double B_VALUE = 3950;
static const int ANALOG_RESOLUTION = 4095;

namespace thermistor {

class ThermistorImpl {
public:
    ThermistorImpl(int adc_pin, double tau_s) :
        _ntc_thermistor(adc_pin,
            REFERENCE_RESISTANCE,
            NOMINAL_RESISTANCE,
            NOMINAL_TEMPERATURE,
            B_VALUE, 
            ANALOG_RESOLUTION),
        _tau_s(tau_s),
        _alpha(_dt_s / (_tau_s + _dt_s)),
        _celsius_lpf(celsius_sma()),
        _last_call_ms(millis()),
        _failure_detected()
    {

    }
    double celsius_raw() {
        return _ntc_thermistor.readCelsius();
    }
    double celsius_sma(size_t n=5) {
        double acc = 0;
        for (size_t i = 0; i < n; ++i) {
            delay(50);
            acc += celsius_raw();
        }
        return acc / n;
    }
    double celsius_filtered() {
        _dt_s = (millis() - _last_call_ms) / 1e3;
        _alpha = _dt_s / (_tau_s + _dt_s);
        _celsius_lpf = _alpha * celsius_raw() + (1-alpha) * _celsius_lpf;
        if (_celsius_lpf < -200)
            _failure_detected = true;
        return _celsius_lpf;
    }
    bool failure_detected() {
        return _failure_detected;
    }

    NTC_Thermistor _ntc_thermistor;    
    double _tau_s;
    double _dt_s;
    double _alpha;
    double _celsius_lpf;
    unsigned long _last_call_ms;
    bool _failure_detected;
};
                                               
Thermistor::Thermistor(int adc_pin, double lpf_tau_s) {
    _pimpl = new ThermistorImpl(adc_pin, lpf_tau_s);
}

Thermistor::~Thermistor() {
    delete _pimpl;
}

double Thermistor::celsius() {
    return _pimpl->celsius_filtered();
}

bool Thermistor::failure_detected() {
    return _pimpl->failure_detected();
}

} // end ns