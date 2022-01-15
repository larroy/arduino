#pragma once

#include <algorithm>
#include <limits>



class Pid {
public: 
  /**
   * @brief Construct a new Pid object
   * 
   * @param setpoint desired setpoint
   * @param kp proportional constant
   * @param ki integral constant
   * @param kd derivative constant
   * @param tau_s time constant of LPF for derivator (RC)
   * @param integ_upper_limit
   * @param integ_lower_limit
   * @param control_upper_limit
   * @param control_lower_limit
   */
  Pid(double setpoint,
      double kp,
      double ki=0,
      double kd=0,
      double tau_s=1,
      double integ_upper_limit=0,
      double integ_lower_limit=0,
      double control_upper_limit=std::numeric_limits<double>::max(),
      double control_lower_limit=std::numeric_limits<double>::min()
      ) :

    kp(kp),
    ki(ki),
    kd(kd),
    tau_s(tau_s),
    setpoint(setpoint),
    integ_upper_limit(integ_upper_limit),
    integ_lower_limit(integ_lower_limit),
    control_upper_limit(control_upper_limit),
    control_lower_limit(control_lower_limit)
  {
  }

  /**
   * @brief Update measure and return new control target
   *  
   * @param measure 
   * @param dt_s delta seconds since last update
   * @return double 
   */
  double update(double measure, double dt_s=1) {
    double err = setpoint - measure;    
    double control = kp * err + ki * integral(err) + kd * derivative(err, dt_s);
    return clamp(control, control_lower_limit, control_upper_limit);
  }

protected:
  double integral(double err) {

    if (ki == 0)
      return 0;
    integ_err += err;
    integ_err = clamp(err, integ_lower_limit, integ_upper_limit);
    return integ_err;
  }

  double derivative(double err, double dt_s) {
    if (kd==0.0)
      return 0.0;
    double alpha = dt_s / ((tau_s) + dt_s);
    double err_lpf =  alpha * err + (1 - alpha) * err_lpf_prev;
    double d_err_lpf = err_lpf - err_lpf_prev;
    err_lpf_prev = err_lpf;
    return kd * d_err_lpf;
  }

//private:
public:
  static double clamp(double x, double lo, double hi) {
    return std::max(std::min(x, hi), lo);
  }

public:
  double setpoint;
  double kp;
  double ki;
  double kd;
  double tau_s;
  double integ_upper_limit;
  double integ_lower_limit;
  double control_upper_limit;
  double control_lower_limit;

protected:
  double err_lpf_prev=0;
  double integ_err=0;
};
