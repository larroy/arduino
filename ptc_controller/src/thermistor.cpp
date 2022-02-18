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
    ThermistorImpl(int adc_pin) :
        _ntc_thermistor(adc_pin,
            REFERENCE_RESISTANCE,
            NOMINAL_RESISTANCE,
            NOMINAL_TEMPERATURE,
            B_VALUE, 
            ANALOG_RESOLUTION) 
    {

    }
    NTC_Thermistor _ntc_thermistor;    
};
                                               
Thermistor::Thermistor(int adc_pin) {
    _pimpl = new ThermistorImpl(adc_pin);
}

Thermistor::~Thermistor() {
    delete _pimpl;
}

double Thermistor::celsius() {
    return _pimpl->_ntc_thermistor.readCelsius();
}

} // end ns