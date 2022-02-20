#pragma once

#include <functional>
#include <memory>
#include <vector>
#include <cmath>
#include <cassert>
#include <iostream>
#include <algorithm>
#include "common.h"
#include "esp_log.h"


/**
 * @brief A Time Proportional controller for ON/OFF actuators
 */
class ProportionalController {
public:
  typedef std::function<void(void)> callback_function_t;

  /**
   * @brief Construct a new Proportional Controller object
   *
   * @param cycle_dur_ms cycle duration in milliseconds
   * @param num_cycles desired number of cycles for control
   * @param enable_cb  callback to enable actuator
   * @param disable_cb callback to disable actuator
   * @param duty_cycle target duty cycle [0,1]
   */
  ProportionalController(
    double cycle_dur_ms,
    uint32_t num_cycles,
    callback_function_t enable_cb = {},
    callback_function_t disable_cb = {},
    double duty_cycle = 0,
    callback_function_t begin_burst_cb = {}
  ) :
    _cycle_dur_ms(cycle_dur_ms),
    _num_cycles(num_cycles),
    _enable_cb(enable_cb),
    _disable_cb(disable_cb),
    _duty_cycle(duty_cycle),
    _begin_burst_cb(begin_burst_cb),
    _desired_cycle_state(num_cycles),
    _burst_start_ms(0),
    _last_run_ms(),
    _on_cycles(),
    _next_cycle_expected(),
    _next_cycle_change_ms(),
    _BURST_START_MAX_MS(std::numeric_limits<uint32_t>::max()),
    _LOG_TAG("PROPC")
  {
    assert(num_cycles > 0);
    set_duty_cycle(duty_cycle);
    _desired_cycle_state.resize(num_cycles);
  }


  /**
   * @brief Set the duty cycle object
   *
   * @param duty duty cycle [0, 1]
   */
  void set_duty_cycle(double duty)
  {
    assert(duty <= 1 && duty >= 0);
    _duty_cycle = duty;
    uint32_t new_on_cycles = duty * _num_cycles;
    if (new_on_cycles == _on_cycles)
      return;
    _on_cycles = new_on_cycles;
    for (auto& x: _desired_cycle_state)
      x = 0;
    if (_on_cycles > 0) {
      const double fincr = _num_cycles / static_cast<double>(_on_cycles);
      //std::cout << "fincr: " << fincr << std::endl;
      uint32_t on_cycles_set = 0;
      double fi = 0;
      while (static_cast<size_t>(fi) < _desired_cycle_state.size() && on_cycles_set < _on_cycles) {
        _desired_cycle_state[static_cast<size_t>(fi)] = 1;
        fi += fincr;
        ++on_cycles_set;
      }
    }
    show_cycle_state();
  }

  double duty_cycle() const {
    return _duty_cycle;
  }

  void show_cycle_state() {
    std::cout << "On cycles: " << _on_cycles << "/" << _num_cycles << " cycle state: ";
    for (auto& x: _desired_cycle_state)
      std::cout << (int)x << " ";
    std::cout << std::endl;
  }

  uint32_t heartbeat_next_ms(uint32_t cur_ms) {
    if (cur_ms < burst_start_ms() || cur_ms > burst_end_ms()) {
      ESP_LOGW(_LOG_TAG, "reset burst");
      _burst_start_ms = cur_ms;
      begin_burst_call();
    }

    if (_on_cycles == 0) {
      disable_call();
      _next_cycle_expected = 0;
      _next_cycle_change_ms = burst_end_ms();
      return _next_cycle_change_ms;
    } else if (_on_cycles == _num_cycles) {
      enable_call();
      _next_cycle_expected = 0;
      _next_cycle_change_ms = burst_end_ms();
      return _next_cycle_change_ms;
    } else {
      //std::cout << "cur_ms: " << cur_ms << " start: " << burst_start_ms() << " end: " << burst_end_ms() << " cur_ms_clamp: ";
      cur_ms = static_cast<uint32_t>(std::clamp(cur_ms, burst_start_ms(), burst_end_ms() - _cycle_dur_ms));
      //std::cout << cur_ms;
      size_t cur_cycle = static_cast<size_t>(range_map(cur_ms, burst_start_ms(), burst_end_ms() - _cycle_dur_ms, 0.0, static_cast<double>(_num_cycles-1)));
      std::cout << "PROPC: cur_cycle: " << cur_cycle << " / " << cycle_max() << std::endl;
      if (cur_cycle == 0) {
        show_cycle_state();
      } else if (cur_cycle < _next_cycle_expected) {
        // Too early, no action
        return _next_cycle_change_ms;
      } else if (cur_cycle == _next_cycle_expected) {
        // on time, continue below
      } else {
        // missed cycles
        const double next_change_expected_ms = range_map(static_cast<double>(_next_cycle_expected), 0.0, static_cast<double>(_num_cycles-1), static_cast<double>(burst_start_ms()), static_cast<double>(burst_end_ms()-_cycle_dur_ms));
        ESP_LOGE(_LOG_TAG, "MISSED CYCLE: cur %u expected %u next change ms: %f", cur_cycle, _next_cycle_expected, next_change_expected_ms);
      }

      assert(cur_cycle <= cycle_max());
      const uint8_t desired_cycle_cur = _desired_cycle_state[cur_cycle];
      if (desired_cycle_cur)
        enable_call();
      else
        disable_call();

      // calculate time of next change
      size_t next_cycle_change = cur_cycle;
      while (next_cycle_change < _desired_cycle_state.size() && desired_cycle_cur == _desired_cycle_state[next_cycle_change])
        ++next_cycle_change;
      if (next_cycle_change < _num_cycles) {
        _next_cycle_expected = next_cycle_change;
        _next_cycle_change_ms = range_map(static_cast<double>(next_cycle_change), 0.0, static_cast<double>(_num_cycles-1), static_cast<double>(burst_start_ms()), static_cast<double>(burst_end_ms()-_cycle_dur_ms));
        return static_cast<uint32_t>(_next_cycle_change_ms);
      } else {
        _next_cycle_expected = _desired_cycle_state.size() -1;
        return burst_end_ms();
      }
    }
  }

  uint32_t full_burst_duration_ms() {
    return _cycle_dur_ms * _num_cycles;
  }

  uint32_t burst_start_ms() {
    return _burst_start_ms;
  }

  uint32_t burst_end_ms() {
    return burst_start_ms() + full_burst_duration_ms();
  }

  void enable_call() {
    if (_enable_cb)
      _enable_cb();
  }

  void disable_call() {
    if (_disable_cb)
      _disable_cb();
  }

  void begin_burst_call() {
    if (_begin_burst_cb)
      _begin_burst_cb();
  }

  void cycle_max() {
    return _desired_cycle_state.size() - 1;
  }

  uint32_t _cycle_dur_ms;
  uint32_t _num_cycles;
  callback_function_t _enable_cb;
  callback_function_t _disable_cb;
  double _duty_cycle;
  callback_function_t _begin_burst_cb;
  std::vector<uint8_t> _desired_cycle_state;
  uint32_t _burst_start_ms;
  uint32_t _last_run_ms;
  uint32_t _on_cycles;
  uint32_t _next_cycle_expected;
  uint32_t _next_cycle_change_ms;
  const uint32_t _BURST_START_MAX_MS = std::numeric_limits<uint32_t>::max();
  const char* _LOG_TAG;
};