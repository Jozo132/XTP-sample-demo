// #define XTP_14A6_E
#define XTP_ADC_DMA
// #define XTP_NO_BROADCAST
#define XTP_DISPLAY_TICK
#include <xtp-lib.h>

void setup() {
  OTA.setHostname("DemoDevice");
  OTA.setVersion("0.0.1");
  OTA.setBoard(XTP_DEVICE_NAME);
  xtp_setup();
}

void loop() {
  IntervalGlobalLoopCheck();

  bool button = readInput(BUTTON_pin);
  writeOutput(LED_BUILTIN, !button); // inverted LED output

  if (P_100ms) {
    xtpAnalogGetAll();
    char buf[32];

    time_print(buf);
    oled_print(buf, 0, 0);

    float voltage = ((float) xtpAnalogRead(ANALOG_24V_pin)) * _voltageRatio;
    sprintf(buf, "Uin: %5.2fV\n", voltage);
    oled_print(buf, 0, 1);
  }
  xtp_loop();
}
