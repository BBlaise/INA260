// Read the configurations of two INA260 sensors and print current from the first.
#include "Arduino.h"

// Teensy/Arduino Libraries
#include "i2c_t3.h"

// C/C++ Libraries

// Custom Libraries
#include "TeensyI2C.h"
#include "INA260.h"

// Function Prototypes
void timer0ISR(void);

// Objects
IntervalTimer timer0;
uint32_t timer0_period = 1000;		// timer period [ms]
TeensyI2C i2c0(&Wire);
//INA260 <TeensyI2C*> current_sensor(&i2c0);
INA260 <TeensyI2C*> current_sensor0(&i2c0, ina260.VS, ina260.GND);
INA260 <TeensyI2C*> current_sensor1(&i2c0, ina260.VS, ina260.VS);
//INA260 <TeensyI2C*> current_sensor2(&i2c0, ina260.GND, ina260.GND);
//INA260 <TeensyI2C*> current_sensor3(&i2c0, ina260.GND, ina260.VS);

// Pin Assignments

// Global Variables
uint16_t configuration = 0;
float current = 0;
float voltage = 0;

// TODO

void setup(){
	Wire.begin(I2C_MASTER, 0x00, I2C_PINS_18_19, I2C_PULLUP_EXT, 100000); // SCL = 19, SDA = 18, 100 kHz

	Serial.begin(115200);
	while(!Serial);

    Serial.println(current_sensor0.readConfiguration());
    Serial.println(current_sensor1.readConfiguration());

	timer0.priority(100);
	timer0.begin(timer0ISR, timer0_period*1000);  // start program/timer ISR
}

void loop(){}

void timer0ISR(void){
	//Serial.println("loop");

	current = current_sensor0.readCurrent();
	Serial.println(current, 4);
}
