# INA260

Header-only C++ driver for the INA260 current, bus voltage, and power monitor. The driver handles INA260 registers and takes a pointer to the application's I2C bus object, so the same driver can run on different MCUs.

## Install

Add [`src/INA260.h`](src/INA260.h) to your project's include path. Use a bus with the `i2cMasterRead(address, register, buffer, length)` method, such as [TeensyI2C](https://github.com/BBlaise/TeensyI2C), [MSP432I2C](https://github.com/BBlaise/MSP432I2C), or [STM32I2C](https://github.com/BBlaise/STM32I2C).

## Usage

With both INA260 address pins tied low, the sensor uses address `0x40`. Pass your initialized bus to the driver and read forward current in amperes.

```cpp
#include "INA260.h"

INA260<STM32I2C*> current_sensor(&i2c);  // i2c is an initialized STM32I2C object.
float current = current_sensor.readCurrent();
```

## Examples

- [Teensy](examples/ina260_Teensy.cpp) prints the configuration of two sensors on one bus, then streams current from the first.
- [MSP432](examples/ina260_MSP432.cpp) prints current once per second through stdout.
- [STM32L476RG](examples/ina260_STM32L476RG.cpp) prints current over USART2 and reports I2C read failures.

The examples use forward current. Reverse-current decoding and configuration writes are pending.
