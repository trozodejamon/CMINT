/********************************************************************************
 * MINT for Arduino
 * Tested working on:
 * - ESP32 (Tensilica): 0.4s
 * - ESP32-C3 (RISC-V): 0.392s
 * - dsPIC33CK (dsPIC): 0.563s
 * - RP2040 (Pi Pico): 0.612s @ 125MHz
 * - Wio Terminal (ATSAMD51): TBD, but it was really fast
 * - Arduino Nano: 5.4s
 * - Kendryte K210: 0.1557s
 * - Teensy: 0.067s
 ********************************************************************************/
#include "mint.h"
#ifdef __64bit__
#include <time.h>
#endif

int rxAvail(void)
{
  return Serial.available();
}

void txChar(char ch)
{
  Serial.print(ch);
}

BYTE rxChar(void)
{
  return Serial.read();
}

// Only needed on Kendryte K210 else return millis()
CELL_T getMillis(void)
{
#ifdef __64bit__
  return clock();
#else
  return millis();
#endif
}

void setIOPinType(CELL_T pinNo, CELL_T pinType)
{
  // Remember, Arduino pinMode definition looks like this:
  // pinMode(uint8_t pin, uint8_t mode);
  uint8_t arduPinType;
  switch(pinType)
  {
    case PINMODE_OUTPUT:
      arduPinType = OUTPUT;
      break;
    case PINMODE_INPUT:
      arduPinType = INPUT;
      break;
    case PINMODE_PULLUP:
      break;
    case PINMODE_PULLDN:
      break;
    case PINMODE_ANALOG:
      break;
    default:
      arduPinType = OUTPUT;
  }
  pinMode((uint8_t)pinNo, arduPinType);
}

CELL_T getIOPin(CELL_T pinNo)
{
  return digitalRead((uint8_t)pinNo);
}

void setIOPin(CELL_T pinNo, CELL_T pinVal)
{
  uint8_t val = pinVal==0?LOW:HIGH;
  digitalWrite((uint8_t)pinNo, val);
}

CELL_T readAnalogPin(CELL_T pinNo)
{
  return analogRead((uint8_t)pinNo);
}

/*
void display_freeram() {
  Serial.print(F("- SRAM left: "));
  Serial.println(freeRam());
}

int freeRam() {
  extern int __heap_start,*__brkval;
  int v;
  return (int)&v - (__brkval == 0  
    ? (int)&__heap_start : (int) __brkval);  
}
*/
void setup() {
  Serial.begin(115200);
  mintInit();
}

void loop() {
  // put your main code here, to run repeatedly:
  mintRun();
}
