# Detailed Design Document

| **Author**              | `Noureldien Elsayed`                                 |
|:------------------------|:-----------------------------------------------------|
| **Status**              | `Approved`                                           |
| **Version**             | `1.0`                                                |
| **Date**                | `17/10/2025`                                         |

## Introduction
This Project presents a low-level software design for UART-based application. This project is intended for execution on an Arduino Uno, typically utilized in an Arduino IDE platform. The fundamental function of the system is the management of bi-directional UART communication to facilitate control over an external LED and to concurrently monitor the state of an external push button input.

### Purpose
The project main purpose is the control of a LED using the UART communication between my laptop and the Arduino Uno. In addition, Observing the state of a push button whether It's pressed or released by receiving a message from Arduino Uno stating this.

### Scope
The scope encompasses the design and the implementation of the Application Layer logic, which holds responsibility for the following core activities:

1. Initializing the UART communication between the laptop and Arduino Uno board and GPIO pins.

2. Accurate parsing of predefined serial commands from the laptop to the board to control the LED(led_on, led_off).

3. Continuous measuring the state of the digital input pin for the button to detect its state.

4. Transmition of the button state from the board to the laptop.




## Architectural Overview

```plantuml
@startuml
title High-Level System Architecture

skinparam style strictuml
skinparam rectangle {
  BorderColor #585858
  FontColor #111111
  shadowing true
}

rectangle "PC" as MONITOR #lightblue {
    [Serial_monitor]
}

rectangle "Arduino Uno" as ARDUINO #green {
    [ATmega328P Microcontroller]
}

rectangle "Devices" as DEVICES #orange {
    [LED (Output)] as LED
    [Button (Input)] as BUTTON
}

' ----------------------------------------------------
' Control Flow: Serial monitor -> Arduino uno -> led
' ----------------------------------------------------
MONITOR --> ARDUINO : led_on/led_off
ARDUINO --> LED : High/LOW

' ----------------------------------------------------
' Status Flow: Button -> Arduino uno -> Serial monitor
' ----------------------------------------------------
BUTTON --> ARDUINO : State Change
ARDUINO --> MONITOR : Button State

@enduml
```

### Assumptions & Constraints
Assumptions:

Microcontroller: Arduino Uno.

LED Pinout: Port B, Pin 0 (LED_PIN).

Button Pinout: Port B, Pin 1 (BUTTON_PIN) with internal pull-up.

Constraints:

Termination: Commands require explicit termination by \r or \n.

```plantuml
@startuml
title UartApp Control Flow
start
:Uart_Init (9600 Baud);

' Define the main loop entry point
label MainLoop

if (Rx Data Available?) then (Yes)
  :Read User Message;
  
  if (message == "led_on"?) then (Yes)
    :Turn on the LED;
    :Uart_SendString("LED is ON\\n");
  else
    if (message == "led_off"?) then (Yes)
      :Turn off the led;
      :Uart_SendString("LED is OFF\\n");
    else (No Match)
      :Message Ignored;
    endif
  endif
  
else (No)
  :Check Button State (Read PINB);
  
  if (State Changed?) then (Yes)
    :Update button_last_state;
    
    if (Current State == HIGH?) then (HIGH / Not Pressed)
      :Uart_SendString("button_pressed\\n");
    else (LOW / Pressed)
      :Uart_SendString("button_released\\n");
    endif
  endif
endif

--> MainLoop
@enduml
```

## Functional Description
- Command Handling (Input)

The Arduino board receives and parses commands, controlling the LED state and reporting status.

- Button Monitoring (Output)
Button state detection reports state changes through a UART message whether "button_pressed" or "button_released".

- LED control
LED control using the UART message from the PC (Serial monitor) whether "led_on" or "led_off" to control the led state.

## Implementation of the Module
The code implementation for this project is divided into two modules. The Application Module (UartApp.ino) contains the main execution loop, manages flow control, needed functions, and directly manipulates the registers for LED and button. The UART Module (uart.ino, .h) provides the low-level, synchronous functions to be able to read and write messeged from/to the PC and handles the 9600 bps Baud Rate calculation and configuration.

## Integration and Configuration
### Static Files

| File name | Contents                             |
|-----------|--------------------------------------|
|UartApp.ino| Source code for the main app logic   |
|Uart.h     | Define all the functions for UART    |
|Uart.ino   | Source code for the UART functions   |

### Include Structure

```plantuml
@startuml
package "UART_Module_Files" {
  [UartApp.ino] .-> [Uart.h] : includes (for UART)
  [uart.ino] .-> [Uart.h] : includes (for self-reference)
  note left of UartApp.ino: Application Layer
}
@enduml
```
### Configuration
| *Name*            | *Value Range / Default*   | *Description*                     |
| ------------------| ------------------------- | --------------------------------- |
| LED_PIN           | PB0                       | Pin connected to LED output       |
| BUTTON_PIN        | PB1                       | Pin connected to Pushbutton input |
| BAUD_RATE         | 9600                      | UART communication speed (bps)    |
| DEBOUNCE_DELAY_MS | 50 ms                     | Button debounce delay             |