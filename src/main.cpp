#include <Arduino.h>

// Variables compartides entre ISR i loop → volatile
volatile int interruptCounter = 0;
int totalInterruptCounter = 0;

hw_timer_t *timer = NULL;
portMUX_TYPE timerMux = portMUX_INITIALIZER_UNLOCKED;

// ISR del timer: s'executa cada segon
void IRAM_ATTR onTimer() {
  portENTER_CRITICAL_ISR(&timerMux);
  interruptCounter++;
  portEXIT_CRITICAL_ISR(&timerMux);
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  // API v2: timerBegin(num_timer, prescaler, countUp)
  // 80 MHz / 80 = 1 MHz → tick cada 1 µs
  timer = timerBegin(0, 80, true);
  timerAttachInterrupt(timer, &onTimer, true);
  timerAlarmWrite(timer, 1000000, true);   // 1.000.000 µs = 1 segon
  timerAlarmEnable(timer);

  Serial.println("Practica 2B - Timer interrupt iniciada");
}

void loop() {
  if (interruptCounter > 0) {
    portENTER_CRITICAL(&timerMux);
    interruptCounter--;
    portEXIT_CRITICAL(&timerMux);

    totalInterruptCounter++;
    Serial.print("Interrupcio! Total: ");
    Serial.println(totalInterruptCounter);
  }
}