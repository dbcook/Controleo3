# Index of Controleo3 Forks with Useful Features

## General Notes

The MCU is an Atmel ATSAMD21J18A-AU, and the board runs Arduino Zero code.

It has 256K flash and 32K RAM.

The servo driver in the base Controleo3 code is software+interrupts.  On the teensy
you can use the TC3 timer to do this in hardware.  IMO it doesn't really matter
because the servo isn't active when we are doing anything important to the process
that is CPU intensive.

### Order of Battle

1. Get code to build and run under platformIO (Dexus-forks + own work)
    * Do we stay with C++ 11 ?
    * What is current memory usage?
    * Add in Teensy support (coldridj)
1. General re-format to consistent style
1. Code quality pass
    * Eliminate gotos (agrier)
    * sprintf -> snprintf everywhere (no forks examined yet have this)
    * Code versioning

## The Forks

Forks not mentioned are behind the upstream master and don't seem to offer interesting features.

## Dexus-forks

PlatformIO support - this is #1 for takeoff.

* Restructures source tree for PlatformIO (include, src, lib, test) and adds a platformio.ini
  with
  * framework arduino
  * platform atmelsam
  * board zeroUSB
* The branch with the platformio structure was never merged to main.  It incorrectly moved some files
   to lib/Controleo3/
  * LICENSE
  * README.md
  * library.properties for the Arduino IDE build
  * syntax coloring keywords.txt
* The branch also inserts a default platformIO README at root level.
* There is one compile warning showing a minor bug in Learn.cpp with an improperly guarded debug print stmt
* Memory stats:
  * RAM 23.1% out of 32K
  * Flash 90.8% out of 256K
* Adds a travis CI .yml but it's all commented out
* Refactors ReflowWizard/*.h files with multi-include guards (but should be #pragma once)

Here is the whole platformio.ini
```
[platformio]
default_envs = zeroUSB

[common_env_data]
lib_deps_external =
build_flags = 
  -std=gnu++11

[env:zeroUSB]
platform = atmelsam
board = zeroUSB
framework = arduino
lib_ldf_mode=deep+
build_flags = 
  ${common_env_data.build_flags}
lib_deps = 
  ${common_env_data.lib_deps_external}
```

## coldridj

Another one with PlatformIO support, but old.  Possibly the basis for the Dexus-forks version.

* Adds platformIO support with both zeroUSB and teensy 3.1 (mislabeled as teensy32) targets
* There is some teensy specific conditional code
  * port nums are unit8_t instead of unit32_t, don't use digitalPinToPort in portOutputRegister calls
  * clock control and init
  * timer driven servo control
  * NVIC system
* Has a travis.yml but it is all commented out (just like in Dexus-forks)

Here is the platformio.ini:
```
platformio]
default_envs = teensy32

[common_env_data]
lib_deps_external =
build_flags = 
  -std=gnu++11

[env:zeroUSB]
platform = atmelsam
board = zeroUSB
framework = arduino
lib_ldf_mode=deep+
build_flags = 
  ${common_env_data.build_flags}
lib_deps = 
  ${common_env_data.lib_deps_external}

[env:teensy32]
platform = teensy
board = teensy31
framework = arduino
lib_ldf_mode=deep+
build_flags = 
  ${common_env_data.build_flags}
lib_deps = 
  ${common_env_data.lib_deps_external}
  Arduino Low Power
  ;Adafruit Arduino Zero ASF Core Library
```

## stevenj

A very interesting fork with a lot of info about the hardware implementation and problems in
the original software.  It is quite old however.  The README is required reading!

* Massive number of changes
* Uses FreeRTOS instead of Arduino runtime
* Notes that temp measurements are averaged over 3 sec which greatly inhibits PID response (doh!)
* Notes HW design errors preventing the SD card from being read via hardware SERCOM0
* Uses assembler code to help with the bit-banging (yikes, I wouldn't have made that choice probably)
* Notes weirdness of the timer code being run in the servo module (ugh!)

## atgrier

This is a pretty big fork that has had a fair amount of work done.

* Adds output inversion feature to support toaster ovens that have inverted relay drive control.
  * stored in prefs
  * UI to change
* Eliminates "goto done" style logic in a few places
* Inverts outputs 3 and 4 at boot time (DONT WANT THIS - boost element is output 3 in standard build)
* Renames .ino files to .cpp
* Refactors some things into their own .h files
* Reformats code to consistent style (DONT WANT HERE, will do separately in its own PR)

## fitch22

This one doesn't help us much.

* Moves all regular .cpp and .h files to src/. Does not affect wizard examples dir .ino/.h
* Changes architecture in library.properties (Arduino IDE) from * to samd

## pingpongmury

Want this for screen sleep function

* Adds screen sleep timer logic

## sre

* Turns off SerialUSB debug output of screen XY coords when TOUCH_DEBUG is set (main code)
* Adds a debug output line when each screen is displayed in ReflowWizrd .ino's
* Hardcodes output types to TOP/BOTTOM/BOOST/FAN in ReflowWizard/Outputs.ino (was this a bug?)

## TitusLabs

-- no changes committed

## unstable-studios

Interesting specialized feature but we probably won't implement

* streams oven status over a spare relay output to an ESP32 running ESPHome, which can report
  to Home Assistant.  This avoids consuming the USB port.

## YuriyKo

The oven build guide arguably belongs in a repo.

* Adds PDF of the build guide to the repo.

## farixembedded

* Plays Spanish Flea tune at startup instead of plain 2-beep.

## MorganSandercock

Old fork but may be helpful.

* Adds a dedicated time-above-temperature feature with C/F units switching
* Adds many serial debug msgs tracking progress of the Learn mode.

