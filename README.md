::: {align="center"}
# 🔐 SmartLab Guardian

### Secure and Automated Laboratory Control System

**An ARM7 Embedded C project for secure laboratory access, scheduled
equipment control, IR-based operation and interrupt-driven emergency
handling.**

![LPC2148](https://img.shields.io/badge/MCU-LPC2148%20ARM7-123B66?style=for-the-badge)
![Embedded
C](https://img.shields.io/badge/Language-Embedded%20C-0B7285?style=for-the-badge)
![Keil](https://img.shields.io/badge/IDE-Keil%20µVision-5C3D99?style=for-the-badge)
![Status](https://img.shields.io/badge/Project-Embedded%20Systems-16865B?style=for-the-badge)
:::

------------------------------------------------------------------------

## ✨ Project at a glance

SmartLab Guardian is built around the **LPC2148 ARM7 microcontroller**.
It combines keypad-based password authentication, Real-Time Clock (RTC)
scheduling, infrared remote control, LCD status display and two
external-interrupt inputs.

The system checks whether a user is authorized and whether the
laboratory is within its configured operating period. During permitted
hours, an IR TV remote can control two output indicators. An emergency
switch invokes the emergency handling routine, while a separate switch
opens the menu for RTC and laboratory-time editing.

## 🧩 Key features

  -----------------------------------------------------------------------
  Feature                             What it does
  ----------------------------------- -----------------------------------
  🔑 Keypad authentication            Accepts a numeric password; entered
                                      digits are masked on the LCD

  🕒 RTC scheduling                   Checks the current time against
                                      configured laboratory start/end
                                      hours

  📺 IR remote control                Receives RC5 remote commands
                                      through the TSOP1738 receiver

  💡 Two output channels              Controls Device 1 and Device 2
                                      indicators independently

  🚨 Emergency interrupt              Switches both controlled outputs
                                      OFF and activates the buzzer
                                      warning

  ⚙️ RTC/menu interrupt               Opens the menu to edit RTC and
                                      laboratory timings

  🖥️ LCD feedback                     Displays time, date, weekday,
                                      access messages and device status
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 🔌 Hardware connection diagram

The diagram below is based on the pin assignments in the project
source/header files. The TSOP1738 signal pin is intentionally labelled
by the project's `RXD_PIN` configuration rather than guessing a GPIO
number.

![SmartLab Guardian hardware
connections](assets/smartlab-hardware-connections.png)

### Verified GPIO pin map

  -----------------------------------------------------------------------
  Peripheral / signal     LPC2148 connection      Source definition
  ----------------------- ----------------------- -----------------------
  LCD D0--D7              P0.8--P0.15             `LCD_DATA = 8`

  LCD RS                  P0.16                   `LCD_RS = 16`

  LCD EN                  P0.17                   `LCD_EN = 17`

  LCD RW                  P0.18                   `LCD_RW = 18`

  Keypad rows R0--R3      P1.16--P1.19            `ROW0`--`ROW3`

  Keypad columns C0--C3   P1.20--P1.23            `COL0`--`COL3`

  Device 1 / LED1         P0.5                    `D1_LED = 5`

  Device 2 / LED2         P0.6                    `D2_LED = 6`

  Buzzer                  P0.25                   `BUZZ = 25` used with
                                                  `IOSET0` / `IOCLR0`

  RTC/menu switch         P0.1 / EINT0            `EINT0_PIN_0_1`

  Emergency switch        P0.3 / EINT1            `EINT1_PIN_0_3`

  TSOP1738 signal         GPIO input selected by  TSOP/RC5 configuration
                          `RXD_PIN`               
  -----------------------------------------------------------------------

**RTC note:** The LPC2148 has an on-chip RTC peripheral. The RTC
time/date registers are accessed by software; it is not shown as a
separate external GPIO device in the pin map.

> **Pin-map clarification:** The LED and buzzer pins above are
> interpreted from the actual port-0 register accesses in `main.c`
> (`IODIR0`, `IOSET0`, `IOCLR0`) together with the bit definitions. This
> means the buzzer bit 25 is **P0.25** in this implementation.

------------------------------------------------------------------------

## 🧠 System architecture

``` mermaid
flowchart LR
    KP["4×4 Keypad<br/>P1.16–P1.23"] --> MCU["LPC2148 ARM7"]
    IR["TV Remote"] --> TSOP["TSOP1738<br/>IR Receiver"]
    TSOP --> MCU
    E0["RTC / Menu Switch<br/>P0.1 · EINT0"] --> MCU
    E1["Emergency Switch<br/>P0.3 · EINT1"] --> MCU
    RTC["On-chip RTC"] <--> MCU

    MCU --> LCD["16×2 LCD<br/>P0.8–P0.18"]
    MCU --> D1["Device 1 / LED1<br/>P0.5"]
    MCU --> D2["Device 2 / LED2<br/>P0.6"]
    MCU --> BZ["Buzzer<br/>P0.25"]

    classDef core fill:#123B66,color:#fff,stroke:#082747,stroke-width:2px;
    classDef input fill:#EAF2FF,color:#173B63,stroke:#4682C4;
    classDef output fill:#E8F7EE,color:#14532D,stroke:#38A169;
    class MCU core;
    class KP,IR,TSOP,E0,E1,RTC input;
    class LCD,D1,D2,BZ output;
```

## 🔄 System workflow

``` mermaid
flowchart TD
    A([Power ON]) --> B["Initialize LCD, keypad, RTC,<br/>GPIO, IR receiver and interrupts"]
    B --> C["Prompt user for password"]
    C --> D{"Password correct?"}
    D -- No --> E["Display access denied"]
    E --> C
    D -- Yes --> F["Check RTC against<br/>laboratory operating hours"]
    F --> G{"Within permitted hours?"}
    G -- No --> H["Keep Device 1 and Device 2 OFF<br/>Display LAB CLOSED"]
    H --> F
    G -- Yes --> I["Permit normal operation"]
    I --> J["Receive and decode IR command"]
    J --> K["Update Device 1 / Device 2 state"]
    K --> I
    I -. "EINT0" .-> L["Open menu:<br/>edit RTC / lab timings"]
    L --> I
    I -. "EINT1" .-> M["Emergency handling"]
    M --> N["Switch both outputs OFF<br/>Activate buzzer and display warning"]
```

## 🎮 IR remote command mapping

The main application uses the decoded RC5 command value as follows:

    RC5 command Action
  ------------- --------------
            `1` Device 1 ON
            `2` Device 1 OFF
            `3` Device 2 ON
            `4` Device 2 OFF

## ⚡ External interrupt mapping

  -----------------------------------------------------------------------
  Interrupt               LPC2148 pin             Application role
  ----------------------- ----------------------- -----------------------
  EINT0                   P0.1                    Opens the menu for RTC
                                                  and laboratory timing
                                                  edits

  EINT1                   P0.3                    Emergency handling:
                                                  turns both controlled
                                                  outputs OFF and
                                                  activates the buzzer
                                                  warning
  -----------------------------------------------------------------------

The ISR routines set flags. The main application checks those flags and
performs the corresponding menu or emergency operation.

------------------------------------------------------------------------

## 🧰 Hardware requirements

-   LPC2148 ARM7 development board
-   16×2 LCD
-   4×4 matrix keypad
-   RTC (on-chip LPC2148 peripheral)
-   TSOP1738 IR receiver
-   Compatible TV remote
-   Two LEDs with suitable current-limiting resistors (used as device
    indicators)
-   Buzzer
-   Two switches for EINT0 and EINT1
-   Suitable regulated power supply and common ground

## 💻 Software requirements

-   Embedded C
-   Keil µVision
-   Flash Magic (for programming the target board)

## 🗂️ Source-code organization

The following modules were used during project development. Keep the
names in this table aligned with the filenames in your repository.

  -----------------------------------------------------------------------
  File / module                       Responsibility
  ----------------------------------- -----------------------------------
  `main.c`                            Initialization, authentication
                                      flow, time check, IR command
                                      handling and main loop

  `lcd.c`, `lcd.h`                    LCD initialization and
                                      character/string/numeric display
                                      routines

  `lcd_defines.h`                     LCD command and pin definitions

  `kpm.c`, `kpm.h`                    Keypad initialization, row/column
                                      scanning and numeric input

  `kpm_defines.h`                     Keypad row and column pin
                                      definitions

  `password.c`, `password.h`          Password entry through keypad

  `password_test.c`                   Password comparison / validation
                                      test logic, if included

  `rtc.c`, `rtc.h`                    RTC initialization, read, set and
                                      display functions

  `rtc_defines.h`                     RTC control and prescaler
                                      definitions

  `time_edit.c`, `time_edit.h`        RTC editing, lab start/end time
                                      editing and time-boundary check

  `interrupts0and1.c`,                EINT0/EINT1 setup and interrupt
  `interrupts0and1.h`                 service routines

  `delay.c`, `delay.h`                Software delay routines

  `tsop` / RC5 files                  IR receiver input and RC5 frame
                                      decoding

  `defines.h`, `types.h`              Register bit-manipulation macros
                                      and common data types
  -----------------------------------------------------------------------

------------------------------------------------------------------------

## 🛠️ Build and flash

1.  Open the project in **Keil µVision**.
2.  Add the required `.c` source files to the target and make sure the
    header files are available in the include path.
3.  Select the LPC2148 target and verify the clock, startup code and
    project configuration for the board.
4.  Build the project.
5.  Resolve build errors and review compiler warnings.
6.  Generate the HEX output file.
7.  Connect the LPC2148 board and use **Flash Magic** to program the HEX
    file.
8.  Reset the board and test each function individually:
    -   keypad password entry
    -   RTC display and time editing
    -   laboratory time-window check
    -   RC5 remote commands
    -   EINT0 menu operation
    -   EINT1 emergency operation and buzzer

## ⚠️ Implementation notes and safety

-   The password test code shared during development compares against
    the demonstration string `1234`. Replace this with a suitable
    credential-management approach before any real deployment.
-   The current `time_boundary_check()` implementation compares
    **hours** (`HOUR`) against the configured start and end hours; it
    does not perform minute-level boundary checking.
-   The LEDs in this project represent Device 1 and Device 2. **Never
    connect mains-powered laboratory equipment directly to LPC2148 GPIO
    pins.** Real loads require appropriately rated, isolated
    driver/relay circuitry, protection and qualified electrical design.
-   Verify the TSOP1738 signal pin against the actual `RXD_PIN`
    definition in the RC5/TSOP source before wiring.
-   Verify supply voltage, logic levels, pin multiplexing, switch
    polarity and common ground against the actual development board and
    module datasheets.
-   Emergency behavior must be tested and validated independently before
    any real-world use. This is an educational embedded project, not a
    certified safety controller.

------------------------------------------------------------------------

## 📌 Project summary

SmartLab Guardian demonstrates the integration of **Embedded C, GPIO
interfacing, keypad scanning, LCD control, RTC programming, IR/RC5
decoding, software timing and external interrupts** on the LPC2148 ARM7
microcontroller.

::: {align="center"}
**Built with Embedded C · LPC2148 ARM7 · Keil µVision**
:::
