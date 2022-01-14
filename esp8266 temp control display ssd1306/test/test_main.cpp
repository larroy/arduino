#include <unity.h>
#include "pid.h"

void test_pid(void) 
{
  TEST_ASSERT_EQUAL(Pid::clamp(3, 0, 2), 2);
}
void setup() {
  UNITY_BEGIN();
  RUN_TEST(test_pid);
}

void loop() {
  UNITY_BEGIN();
  UNITY_END();
}