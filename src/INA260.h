/*
 * INA260.h
 *
 *  Created on: Mar 6, 2019
 *      Author: bryan
 */

#ifndef INA260_H_
#define INA260_H_

#include <stdint.h>

struct INA260_options{
	// Address Options
	uint8_t default_address = 0b1000000;
	uint8_t GND = 0;
	uint8_t VS = 1;
	uint8_t SDA = 2;
	uint8_t SCL = 3;

	// Registers
	enum registers: uint8_t {
		configuration_register = 0x00,
		current_register = 0x01,
		voltage_register = 0x02,
		power_register = 0x03,
		enable_register = 0x06,
		alert_register = 0x07,
	};

	enum AVG: uint8_t {
		AVG1 = 0b000,
		AVG4 = 0b001,
		AVG16 = 0b010,
		AVG64 = 0b011,
		AVG128 = 0b100,
		AVG256 = 0b101,
		AVG512 = 0b110,
		AVG1024 = 0b111,
	};

	enum VBUSCT: uint8_t {
		VBUSCT140us = 0b000,
		VBUSCT204us = 0b001,
		VBUSCT332us = 0b010,
		VBUSCT588us = 0b011,
		VBUSCT1100us = 0b100,
		VBUSCT2116us = 0b101,
		VBUSCT4156us = 0b110,
		VBUSCT8244us = 0b111,
	};

	enum ISHCT: uint8_t {
		ISHCT140us = 0b000,
		ISHCT204us = 0b001,
		ISHCT332us = 0b010,
		ISHCT588us = 0b011,
		ISHCT1100us = 0b100,
		ISHCT2116us = 0b101,
		ISHCT4156us = 0b110,
		ISHCT8244us = 0b111,
	};
};
// Share the address options across translation units in C++11 and later.
inline INA260_options& ina260Options(){
    static INA260_options options{};
    return options;
}

static INA260_options& ina260 = ina260Options();

template <typename i2c_ptr> class INA260{
public:
    INA260();
    INA260(i2c_ptr p_i2c_);
    INA260(i2c_ptr p_i2c_, uint8_t A0, uint8_t A1);
    virtual ~INA260();

    i2c_ptr p_i2c;

    // Methods
    void setDeviceAddress(uint8_t device_address_);
    uint16_t readConfiguration(void);
    float readCurrent(void);
    float readRawCurrent(void);
    float readVoltage(void);
    float readPower(void);
    void reset(void);
    void setOperatingMode(bool shutdown_, bool continuous_current, bool continuous_voltage);
    void setAverages(uint8_t n_averages_);
    void setVoltageConversionTime(uint8_t conversion_time);
    void setCurrentConversionTime(uint8_t conversion_time);

    // Members

    // Accessors
    uint8_t getDeviceAddress(void);

private:
    float current;
    float raw_current;
    float voltage;
    float power;

    uint8_t device_address;
    uint16_t configuration;
    bool shutdown;
    bool continuous_current;
    bool continuous_voltage;
    uint8_t n_averages;
    float current_conversion_time;
    float voltage_conversion_time;
};

// Constructors and Destructors
template <typename i2c_ptr> INA260<i2c_ptr>::INA260(){}

template <typename i2c_ptr> INA260<i2c_ptr>::INA260(i2c_ptr p_i2c_){
	p_i2c = p_i2c_;
    device_address =  ina260Options().default_address;
	//configuration = 0b0110000100100111;
    configuration = 0;
}

template <typename i2c_ptr> INA260<i2c_ptr>::INA260(i2c_ptr p_i2c_, uint8_t A0, uint8_t A1){
	// TODO: correct setting of device addresses for if A0/A1 are connected to SCLK or SDA
    p_i2c = p_i2c_;
    device_address =  ina260Options().default_address | A1 << 2 | A0;
    //configuration = 0b0110000100100111;           // default configuration
    configuration = 0;
}

template <typename i2c_ptr> INA260<i2c_ptr>::~INA260(){}

// Methods
template <typename i2c_ptr> void INA260<i2c_ptr>::setDeviceAddress(uint8_t device_address_){device_address = device_address_;}

template <typename i2c_ptr> uint16_t INA260<i2c_ptr>::readConfiguration(void){
    uint8_t rx_msg[2] = {};
    p_i2c->i2cMasterRead(device_address, INA260_options::configuration_register, rx_msg, 2);
    configuration = rx_msg[0] << 8 | rx_msg[1];
    return configuration;
}

template <typename i2c_ptr> float INA260<i2c_ptr>::readCurrent(void){
    uint8_t rx_msg[2] = {};
    p_i2c->i2cMasterRead(device_address, INA260_options::current_register, rx_msg, 2);

    int val = (int8_t)rx_msg[0];
    val = ((val) << 8 | (rx_msg[1]));

    current = val * 1.25/1000;              // lsb value = 1.25 mA
    return current;
}

template <typename i2c_ptr> float INA260<i2c_ptr>::readRawCurrent(void){
	//TODO
}

template <typename i2c_ptr> float INA260<i2c_ptr>::readVoltage(void){
    uint8_t rx_msg[2] = {};
    p_i2c->i2cMasterRead(device_address, INA260_options::voltage_register, rx_msg, 2);

    int val = (int8_t)rx_msg[0];
    val = ((val) << 8 | (rx_msg[1]));

    voltage = val * 1.25/1000;              // lsb value = 1.25 mV

    return voltage;
}

template <typename i2c_ptr> float INA260<i2c_ptr>::readPower(void){
    uint8_t rx_msg[2] = {};
    p_i2c->i2cMasterRead(device_address, INA260_options::power_register, rx_msg, 2);

    int val = (int8_t)rx_msg[0];
    val = ((val) << 8 | (rx_msg[1]));

    power = val * 10/1000;              // lsb value = 10 mW

    return power;
}

template <typename i2c_ptr> void INA260<i2c_ptr>::reset(void){
	// TODO
}

template <typename i2c_ptr> void INA260<i2c_ptr>::setOperatingMode(bool shutdown_, bool continuous_current_, bool continuous_voltage_){
    shutdown = shutdown_;
    continuous_current = continuous_current_;
    continuous_voltage = continuous_voltage_;
}

template <typename i2c_ptr> void INA260<i2c_ptr>::setAverages(uint8_t n_averages_){
	// TODO
	n_averages = n_averages_;
}

template <typename i2c_ptr> void INA260<i2c_ptr>::setVoltageConversionTime(uint8_t voltage_conversion_time_){
	// TODO
	voltage_conversion_time = voltage_conversion_time_;
}

template <typename i2c_ptr> void INA260<i2c_ptr>::setCurrentConversionTime(uint8_t current_conversion_time_){
	// TODO
	current_conversion_time = current_conversion_time_;
}

// Accessors
template <typename i2c_ptr> uint8_t INA260<i2c_ptr>::getDeviceAddress(void){return device_address;}

#endif /* INA260_H_ */
