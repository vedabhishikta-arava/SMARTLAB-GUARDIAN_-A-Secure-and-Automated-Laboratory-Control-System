# SmartLab Guardian

### Secure and Automated Laboratory Control System

![Platform](https://img.shields.io/badge/Platform-LPC2148-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-orange)
![IDE](https://img.shields.io/badge/IDE-Keil%20µVision-green)
![Interface](https://img.shields.io/badge/Interface-Keypad%20%7C%20RTC%20%7C%20IR-purple)

**SmartLab Guardian** is an Embedded C-based laboratory access and
equipment-control project built around the **LPC2148 ARM7
microcontroller**. It combines keypad password authentication, RTC-based
operating-hour checks, infrared remote control, LCD status display, and
external-interrupt-based control for emergency handling and RTC editing.

------------------------------------------------------------------------

## Table of contents

-   [Project overview](#project-overview)
-   [Key features](#key-features)
-   [System architecture](#system-architecture)
-   [System operation](#system-operation)
-   [Hardware requirements](#hardware-requirements)
-   [Software requirements](#software-requirements)
-   [Module overview](#module-overview)
-   [IR remote command mapping](#ir-remote-command-mapping)
-   [External interrupts](#external-interrupts)
-   [Build and run](#build-and-run)
-   [Important implementation notes](#important-implementation-notes)

## Project overview

The project is designed to help manage access to laboratory equipment in
a controlled way. A user enters a password through the keypad. After
successful authentication, the controller checks the current RTC time
against the configured laboratory operating window. Equipment outputs
can then be controlled using an IR TV remote.

The LCD provides user feedback such as time, date, prompts, and access
or emergency messages. External interrupts provide quick access to the
menu/RTC-edit operation and the emergency shutdown routine.

## Key features

-   **Keypad password authentication** before laboratory access is
    granted.
-   **RTC-based time control** to allow operation only during configured
    laboratory hours.
-   **IR remote supervisory control** using a TSOP1738 receiver and a TV
    remote.
-   **Two independently controlled outputs**, represented in the project
    by Device 1 (LED1) and Device 2 (LED2).
-   **Emergency interrupt handling** to switch off the controlled
    outputs and activate the buzzer warning.
-   **RTC/menu interrupt** to enter the menu and edit RTC or laboratory
    timings.
-   **LCD interface** for displaying time, date, prompts, and system
    status.
-   **Reusable peripheral drivers** for LCD, keypad, delay, RTC,
    password, and interrupt handling.

## System architecture

The following diagrams are written in Mermaid. GitHub renders Mermaid
diagrams directly when this README is viewed in the repository.

### Hardware block diagram

``` mermaid
flowchart LR
    KP["4 × 4 Keypad"] -->|Password / key input| MCU
    RTC["Real-Time Clock"] <-->|Date and time| MCU
    IR["TV Remote"] -. "IR commands" .-> TSOP["TSOP1738 IR Receiver"]
    TSOP --> MCU
    E0["RTC / Menu Switch"] -->|EINT0| MCU
    E1["Emergency Switch"] -->|EINT1| MCU
    subgraph CORE["Controller"]
      MCU["LPC2148 ARM7"]
    end
    MCU -->|Display data| LCD["16 × 2 LCD"]
    MCU -->|Control output 1| D1["Device 1 / LED1"]
    MCU -->|Control output 2| D2["Device 2 / LED2"]
    MCU -->|Warning signal| BZ["Buzzer"]
    classDef controller fill:#173B63,color:#fff,stroke:#0D2845,stroke-width:2px;
    classDef input fill:#E7F1FF,color:#173B63,stroke:#4A90D9;
    classDef output fill:#E8F7EE,color:#14532D,stroke:#39A96B;
    class MCU controller;
    class KP,RTC,IR,TSOP,E0,E1 input;
    class LCD,D1,D2,BZ output;
```

### Functional workflow

``` mermaid
flowchart TD
    A([Power ON]) --> B["Initialize GPIO, LCD, keypad, RTC, IR and interrupts"]
    B --> C["Display system information"]
    C --> D["User enters password through keypad"]
    D --> E{"Password valid?"}
    E -- No --> F["Display password failure"]
    F --> D
    E -- Yes --> G["Check current RTC time"]
    G --> H{"Within configured lab hours?"}
    H -- No --> I["Display LAB CLOSED<br/>Keep device outputs OFF"]
    I --> J["Wait and check time again"]
    J --> H
    H -- Yes --> K["Allow normal equipment control"]
    K --> L["Decode IR remote command"]
    L --> M["Switch Device 1 / Device 2 ON or OFF"]
    M --> K
    K -. "EINT0" .-> N["Enter menu / edit RTC or lab timings"]
    N --> K
    K -. "EINT1" .-> O["Emergency handling"]
    O --> P["Turn controlled outputs OFF<br/>Activate buzzer / show warning"]
    P --> Q["Return to the main control flow"]
```

## System operation

1.  **Initialization:** The LPC2148 initializes the LCD, keypad, RTC,
    GPIO outputs, IR receiver, and external interrupts.
2.  **Password entry:** The user enters a numeric password using the
    keypad. Entered digits are masked on the LCD.
3.  **Authentication:** The entered password is checked. An incorrect
    password is rejected.
4.  **Time validation:** After successful authentication, the RTC time
    is checked against the configured laboratory start and end times.
5.  **Access control:** If the laboratory is closed, the controlled
    outputs remain OFF and the system continues checking the time. If
    the laboratory is open, normal control is permitted.
6.  **Remote operation:** IR commands from the TV remote are received
    through the TSOP1738 receiver and used to control Device 1 and
    Device 2.
7.  **Interrupt operations:** EINT0 is used for menu/RTC editing. EINT1
    is used for emergency handling and switching the controlled outputs
    OFF.

## Hardware requirements

  Component                      Purpose
  ------------------------------ ------------------------------------------
  LPC2148 ARM7 microcontroller   Main controller
  LCD                            Displays time, date, prompts, and status
  Matrix keypad                  Password entry and menu selection
  RTC                            Maintains date and time
  TSOP1738                       Receives infrared remote signals
  TV remote                      Sends supervisory control commands
  LEDs                           Represent Device 1 and Device 2 outputs
  Buzzer                         Provides an audible warning
  Switches                       RTC/menu and emergency interrupt inputs

## Software requirements

-   Embedded C
-   Keil µVision C compiler
-   Flash Magic (for programming the target board)

## Module overview

The project is organized into peripheral drivers, application logic, and
configuration/header files.

  -----------------------------------------------------------------------
  Module / file group                 Responsibility
  ----------------------------------- -----------------------------------
  `main.c`                            System initialization and main
                                      application flow

  `lcd.c`, `lcd.h`                    LCD command, character, string, and
                                      numeric display functions

  `lcd_defines.h`                     LCD commands and pin definitions

  `kpm.c`, `kpm.h`                    Keypad initialization, scanning,
                                      and numeric input

  `kpm_defines.h`                     Keypad row and column pin
                                      definitions

  `password.c`, `password.h`          Keypad password entry

  `password_test.c`                   Password comparison/test logic, if
                                      included in the submitted source

  `rtc.c`, `rtc.h`                    RTC initialization, read, write,
                                      and display functions

  `rtc_defines.h`                     RTC control and prescaler
                                      definitions

  `time_edit.c`, `time_edit.h`        RTC and laboratory start/end time
                                      editing and time-boundary check

  `interrupts0and1.c`,                EINT0/EINT1 configuration and
  `interrupts0and1.h`                 interrupt service routines

  `delay.c`, `delay.h`                Software delay routines

  `defines.h`, `types.h`              Register bit-manipulation macros
                                      and common data types

  IR/RC5 source and header files      IR frame decoding and
                                      remote-command handling
  -----------------------------------------------------------------------

> Keep the filenames in this table aligned with the actual files
> committed to the repository. The IR/RC5 filenames may differ depending
> on how that module is saved in your project.

## IR remote command mapping

The application code uses the following command mapping:

    Remote command value Operation
  ---------------------- --------------
                     `1` Device 1 ON
                     `2` Device 1 OFF
                     `3` Device 2 ON
                     `4` Device 2 OFF

The IR receiver module receives the remote signal, decodes the command,
and the application updates the corresponding output.

## External interrupts

  -----------------------------------------------------------------------
  Interrupt               Input pin               Project operation
  ----------------------- ----------------------- -----------------------
  EINT0                   P0.1                    Opens the menu for RTC
                                                  editing and laboratory
                                                  timing configuration

  EINT1                   P0.3                    Emergency handling;
                                                  controlled outputs are
                                                  switched OFF and the
                                                  buzzer warning is
                                                  activated
  -----------------------------------------------------------------------

The interrupt service routines set software flags. The main application
checks those flags and performs the corresponding operations.

## Build and run

1.  Open the project in **Keil µVision**.
2.  Add the project `.c` files to the target and ensure the required
    header files are in the include path.
3.  Select the LPC2148 target and verify the clock and project
    configuration for your hardware.
4.  Build the project and resolve any compiler errors or warnings that
    affect operation.
5.  Connect the LPC2148 board and the required peripherals.
6.  Use **Flash Magic** to program the generated HEX file into the
    controller.
7.  Reset the board and test keypad authentication, RTC time checking,
    IR commands, LCD messages, and both external-interrupt operations.

## Important implementation notes

-   The current password test source shown during development compares
    the entered password with the string `1234`. Change this before
    using the project in a real installation; do not treat a hard-coded
    demonstration password as secure authentication.
-   The current time-boundary check compares the RTC **hour** against
    the configured start and end hours. It does not compare minutes, so
    the access window is hour-granular in the current implementation.
-   The project source controls LED outputs as Device 1 and Device 2
    indicators. Do not connect mains-powered laboratory equipment
    directly to microcontroller GPIO pins. Any real equipment must use
    correctly rated, isolated driver circuitry and appropriate
    electrical protection.
-   Verify the actual pin connections, oscillator/RTC configuration, IR
    remote codes, and interrupt polarity against the hardware used for
    testing.
-   This is an educational embedded control project. Emergency behavior
    should be independently validated before any real-world deployment.

------------------------------------------------------------------------

## Project summary

**SmartLab Guardian** demonstrates how an ARM7-based embedded system can
combine password-based access, RTC scheduling, infrared remote
operation, LCD feedback, and interrupt-driven emergency control in one
application.
