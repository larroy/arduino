
namespace thermistor {

class ThermistorImpl;

class Thermistor {
public:
    Thermistor(int adc_pin);
    ~Thermistor();
    double celsius();
private:
    ThermistorImpl* _pimpl=nullptr;
};

} // end ns