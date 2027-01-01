#pragma once

#include <Arduino.h>

void initTemperature();
void takeCurrentThermocoupleReading();
float getCurrentTemperature();
char *getTemperatureString(char *str, float temperature, boolean displayInCelsius);
