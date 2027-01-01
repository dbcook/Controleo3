#pragma once

#include <Arduino.h>

void getPrefs();
void savePrefs();
void checkIfPrefsShouldBeWrittenToFlash();
void writePrefsToFlash();
void factoryReset(boolean saveTouchCalibrationData);
