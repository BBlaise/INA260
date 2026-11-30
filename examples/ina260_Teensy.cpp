// Read two INA260 configuration registers, then print current from the first sensor once per second.
// Use an i2c_t3-compatible Teensy with SCL on pin 19 and SDA on pin 18.

#include "Arduino.h"
#include "i2c_t3.h"

#include "TeensyI2C.h"
#include "INA260.h"

TeensyI2C i2c0(&Wire);
// Tie A0 to VS on both sensors. Tie A1 to GND for 0x41 and to VS for 0x45.
INA260<TeensyI2C*> current_sensor0(&i2c0, ina260.VS, ina260.GND);
INA260<TeensyI2C*> current_sensor1(&i2c0, ina260.VS, ina260.VS);

// Start I2C and print both configuration words after the serial monitor connects.
void setup(){
    Wire.begin(I2C_MASTER, 0x00, I2C_PINS_18_19, I2C_PULLUP_EXT, 100000);
    Serial.begin(115200);
    while(!Serial){}

    Serial.println(current_sensor0.readConfiguration());
    Serial.println(current_sensor1.readConfiguration());
}

// Print current in amperes and wait one second before sampling again.
void loop(){
    float current = current_sensor0.readCurrent();
    Serial.println(current, 4);
    delay(1000);
}
