# Index of Controleo3 Forks with Useful Features

## General Notes

The MCU is an Atmel ATSAMD21J18A-AU, and the board runs Arduino zeroUSB code.

It has 256K flash (91% full) and 32K RAM (23% full).

The servo driver in the base Controleo3 code is software+interrupts.  On the teensy
you can use the TC3 timer to do this in hardware.  IMO it doesn't really matter
because the servo isn't active when we are doing anything important to the process
that is CPU intensive, unless you are logging to the SD card.

### Hardware Issues

The README for the `stevenj` fork points out that the Controleo3 board has some things miswired
in a way that prevents use of a hardware SERCOM for the SD card interface.  The result is a bunch
of manual bit-banging code with attendant timing and throughput issues.  However his solution
was to write assembler code for the bit-banging...IMO not a great answer vs fixing the hardware.

Another issue is that the Controleo3 board firmware is built with the zeroUSB board type but actually
uses a different microcontroller with more IO pins, thus requiring custom versions of some standard Arduino libraries.

The base Controleo3 firmware uses _no_ external libraries, but has modified and frozen versions of
* ArduinoSdFat
* Sparkfun wrapper for SdFat
* ILI9488 LCD controller (not clear what this may have been derived from)
* MAX31856 thermocouple amplifier interface (makes timing assumptions based on cpu speed, NOT processor independent)
   * Adafruit has an [official MAX31856 library](https://learn.adafruit.com/adafruit-max31856-thermocouple-amplifier/wiring-and-test)

At present, as in the coldridj fork, all of those modified libs are crammed into one library subfolder, lib/Controleo3/.
That works but it masks the fact that there ought to be 3 or 4 different libraries for the SdFat, SdCard, MAX31856,
and the ILI9488 display.

The LCD library code contains atrocities like using hardcoded pin numbers for the IO port in the constructor.
It really should just use the standard and maintained Arduino_GFX library but at present the code size is too
big (it added about 33KB when I tested baking it in).

All of this nonsense makes me look more favorably on the idea of making a replacement Teensy 4.1 based board
with much higher resources instead of trying to make major improvements in the existing software with only
20KB of code space left.

The Teensy 4.1 offers vastly improved capability out of the box
* Dedicated hardware SD card interface
* Onboard USB connector
* Dedicated Ethernet interface
* PWM support (servos)
* 8MB flash, 512K RAM, 600 MHz
* Only costs $40 including Ethernet

A Teensy board needs nothing more than the Teensy, 5V power, MAX31856 thermocouple amplifier, LCD, case, and maybe 
some output drivers for the SSRs and fan relays.  Not a complicated board by any means, and it would enable us
to trivially add Ethernet, and (with a little more work) WiFi support.  We ought to be able to breadboard this
quickly on a Protoboard.

--------------------------------

## Order of Battle - Firmware Sanity

Objectives
* Switch build to PlatformIO in vscode.  I am quite opinionated about this - the Arduino IDE is awful and it
  is far better to work in the most prevalent IDE with code assistant support and general robustness.
  Arduino IDE support will be dropped once the PlatformIO build has a little mileage on it.
  No functional changes in this phase except as needed to get a clean compile.
  It's already working.
* Do a code style/format cleanup pass, without making any functional changes.
* Clean up objectively bad coding (uncomplicated issues).
   
1. [DONE] Get code to build under platformIO
    * Started with the coldridj commit for this
    * Migrated from C++11 to C++17
    * Mem usage: RAM 23.1%, FLASH 90.8%
    * Clean compile achieved (fixed 1 minor bug revealed by warnings)
1. [DONE] Test ability to flash the code
1. [DONE] Inject firmware version string from platformio.ini
1. General re-format to a consistent style
    * Would like to use vscode styler with Google format (cmd-, c_cpp:clang_xxx).  Defaults need adjustment though.
       * Default column limit is way too short - fixed with `{ColumnLimit: 0}`
       * It doesn't preserve alignment of #define constants, just uses 1 space, making them ragged. \
         Soln: use `{AlignConsecutiveMacros: AcrossEmptyLinesAndComments}` \
         This doesn't work perfectly if there is a long struct element name halfway down the list \
         `{AlignTrailingComments: Always}` didn't fix that in ReflowWizard.h
    * How Clang_format works
       1. Set c_cpp:Clang_format_style to `file`.  Thus it starts by looking for .clang_format in ./ or ../, or prepend a path to the filename. \
          It can also be an explicit format, in which case Clang_format_fallback_style is ignored. \
          But it is more general to leave it as `file` so that the format can be specified on a per-project basis if desired.
       1. Set c_cpp:Clang_format_fallback_style to `{ BasedOnStyle: Google, IndentWidth: 4, ColumnLimit: 0, AlignConsecutiveMacros: AcrossEmptyLinesAndComments}` \
          This example override is used when Clang_format_style doesn't find `file`.
1. Move header files to the include/ directory
1. Code quality pass
    * Eliminate gotos (agrier)
    * sprintf -> snprintf everywhere (no forks examined yet have this)

--------------------------------

## The Forks

Forks not mentioned are behind the upstream master and don't seem to offer interesting features.

## Dexus-forks

PlatformIO support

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
This is the commit I actually brought in, and it works.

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

* Notes HW design errors preventing the SD card from being read/written via hardware SERCOM0
* Massive number of changes
* Uses FreeRTOS instead of Arduino runtime
* Notes that temp measurements are averaged over 3 sec which greatly inhibits PID response (doh!)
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

