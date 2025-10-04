#include <Arduino.h>
#include <Arduino_FreeRTOS.h>
#include <MemoryUsage.h>
#include <arduino-timer.h>
#include <queue.h>

static const unsigned long WATERING_PERIOD_MS = 86400000UL;
//static const unsigned long WATERING_PERIOD_MS = 6000UL;
//static const unsigned long WATERING_PERIOD_MS = 1*60*60*1000UL;
//static const unsigned long WATERING_PERIOD_MS = 12*3600*1000UL;
//static const unsigned long WATERING_PERIOD_MS = 24*3600*1000UL;
static const TickType_t TIMER_POLL_PERIOD_MS = 1000U;
static const int PUMP_PIN = 4;
static const int BUTTON_PIN = 5;
static const TickType_t PUMP_ON_TIME_MS = 30*60*1000UL;
//static const TickType_t PUMP_ON_TIME_MS = 2*1000UL;

bool water(void *arg) {
  digitalWrite(PUMP_PIN, HIGH);
  vTaskDelay(PUMP_ON_TIME_MS/portTICK_PERIOD_MS);
  digitalWrite(PUMP_PIN, LOW);
  Serial.println("water giveth!");
  return true;
}

static_assert(sizeof(TickType_t) >= 4);

void show_mem_usage() {
  MEMORY_PRINT_START
  MEMORY_PRINT_HEAPSTART
  MEMORY_PRINT_HEAPEND
  MEMORY_PRINT_STACKSTART
  MEMORY_PRINT_END
  MEMORY_PRINT_HEAPSIZE
}

void TaskTimers(void *p) {
  Serial.println("Task timers start");
  Serial.println(portTICK_PERIOD_MS);
  Serial.println(sizeof(TickType_t));
  auto timer = timer_create_default();
  timer.every(WATERING_PERIOD_MS, water);
  Serial.println("Water timer created");
  show_mem_usage();
  while(true) {
    vTaskDelay(TIMER_POLL_PERIOD_MS/portTICK_PERIOD_MS);
    auto next = timer.tick();
    Serial.print("(TaskTimers) Next event:");
    Serial.print(next);
    Serial.println(" ms.");
  }
}

void TaskBlink(void *p) {
  while(true) {
    digitalWrite(LED_BUILTIN, HIGH);
    vTaskDelay(1000/portTICK_PERIOD_MS);
    digitalWrite(LED_BUILTIN, LOW);  
    vTaskDelay(1000/portTICK_PERIOD_MS);
  }
}

void button_act() {
  xQueueSendFromISR();
}

void setup() {
  // initialize digital pin LED_BUILTIN as an output.
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(PUMP_PIN, OUTPUT);
  Serial.begin(115200);
  while (!Serial) {

  }
  xTaskCreate(TaskTimers, "Water", 512, NULL, 3, NULL);
  xTaskCreate(TaskBlink, "Blink", 128, NULL, 3, NULL);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), button_act, RISING)
}

// the loop function runs over and over again forever
void loop() {
}
