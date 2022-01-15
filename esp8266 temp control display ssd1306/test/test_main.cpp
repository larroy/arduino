#ifdef ARDUINO
#include <Arduino.h>
#endif
#include <unity.h>
#include <iostream>
#include "pid.h"
#include "power_cycler.h"

using namespace std;

void test_pid(void) 
{
  TEST_ASSERT_EQUAL(Pid::clamp(3, 0, 2), 2);
}

void test_power_cycler(void)
{
  PowerCycler power_cycler(1000, 32);
  power_cycler.set_duty_cycle(0.8);
  double next_ms = power_cycler.heartbeat_next_ms(0);
  for (size_t i = 0; i < 10; ++i) {
    cout << "next_ms: " << next_ms << endl;
    next_ms = power_cycler.heartbeat_next_ms(next_ms);
  }
}


#ifndef ARDUINO

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_pid);
  RUN_TEST(test_power_cycler);
  UNITY_END();
}

#else

void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_pid);
  RUN_TEST(test_power_cycler);
}

void loop() {
  UNITY_BEGIN();
  UNITY_END();
}
#endif