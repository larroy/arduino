#ifdef ARDUINO
#include <Arduino.h>
#endif
#include <unity.h>
#include "pid.h"

void test_pid(void) 
{
  TEST_ASSERT_EQUAL(Pid::clamp(3, 0, 2), 2);
}


#ifndef ARDUINO

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_pid);
  UNITY_END();
}

#else

void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_pid);
}

void loop() {
  UNITY_BEGIN();
  UNITY_END();
}
#endif