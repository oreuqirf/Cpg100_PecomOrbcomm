/*
 * configuration.h
 *
 *  Created on: Jun 27, 2017
 *      Author: friq
 */

#ifndef CONFIGURATION_H_
#define CONFIGURATION_H_


// void config_SaveModbusConfiguration(void);
// boolean config_RestoreModbusConfiguration(void);
// void config_SaveGprsConfiguration(void);
// void config_RestoreGprsConfiguration(void);
boolean config_RestoreConfigurationControlBytes(void);
void config_SaveConfigurationControlBytes(void);

void config_RestoreDosageConfiguration(void);
void config_SaveDosageConfiguration(void);

void config_SaveLevel(void);
void config_RestoreLevel(void);

void config_RestoreAnalogConfig(void);
void config_SaveAnalogConfig(void);


// void config_RestoreLteConfiguration(void);
// void config_SaveLteConfiguration(void);


#endif /* CONFIGURATION_H_ */
