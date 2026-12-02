// SenseAir S8 CO2 Sensor Sketch
// This sketch reads the CO2 in ppm from the SenseAir S8 004-0053 Sensor
// Author: Claude.AI Sonnet 5.5 Medium
// Date: 02-Dec-26
// Librarie(s): None
// Datasheets: https://senseair.com/product/s8/

//         ___________________
//   G+  -|   _____           |- DVCC_out
//   G0  -|  |     |          |- UART_RxD
//   OC  -|  |____/           |- UART_TxD
//   1KHz-|                   |- UART_R/T
//        |___________________|- bCAL_in/CAL

// Connections: S8 -- Uno
// G+ -- +5V
// G0 - GND
// TxD -- D2
// RxD -- LEVEL SHIFTER TO 3.3V -- D3

// Settings are 9600 baud, 8N1

#include <SoftwareSerial.h>  

SoftwareSerial s8(2, 3);  // Uno RX = pin 2 (from S8 TxD), Uno TX = pin 3 (to S8 RxD via level shifter)

// Modbus: read input register 4 (CO2 ppm)
const byte readCO2[] = {0xFE, 0x04, 0x00, 0x03, 0x00, 0x01, 0xD5, 0xC5};

void setup() {
  Serial.begin(9600); // Start the Serial Monitor
  s8.begin(9600);     // Start the SoftwareSerial Monitor for the S8
}

void loop() {
  while (s8.available()) s8.read();  // clear stale bytes
  s8.write(readCO2, sizeof(readCO2));
  delay(200);

  byte resp[7];
  if (s8.readBytes(resp, 7) == 7 && resp[0] == 0xFE && resp[1] == 0x04) {
    int ppm = (resp[3] << 8) | resp[4];
    Serial.print("CO2: ");
    Serial.print(ppm);
    Serial.println(" ppm");
  } else {
    Serial.println("No/bad response");
  }
  delay(4000);  // S8 updates about every 4 s
}
