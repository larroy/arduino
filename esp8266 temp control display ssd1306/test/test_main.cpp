#ifdef ARDUINO
#include <Arduino.h>
#endif
#include <unity.h>
#include <iostream>
#include <array>
#include "pid.h"
#include "power_cycler.h"

using namespace std;

void test_clamp(void) 
{
  TEST_ASSERT_EQUAL(clamp<int>(3, 0, 2), 2);
}

void test_power_cycler(void)
{
  PowerCycler power_cycler(1000, 32);
  power_cycler.set_duty_cycle(0.8);
  double next_ms = 0;
  array<double, 15> expect_next_ms = {5000,6000,10000,11000,16000,17000,21000,22000,26000,27000, 31000,32000,37000,38000, 42000};
  for (size_t i = 0; i < 15; ++i) {
    next_ms = power_cycler.heartbeat_next_ms(next_ms);
    cout << "next_ms: " << next_ms << " expect: " << expect_next_ms[i] << endl;
    //TEST_ASSERT_EQUAL(next_ms, expect_next_ms[i]);
  }
}


#ifndef ARDUINO

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_clamp);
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