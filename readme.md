# RTOS_10_QueueSet

## Introduction

This project is built for the **STM32F103** series MCU (Cortex-M3) based on the STM32 HAL library and **FreeRTOS Kernel V10.3.1** using the **CMSIS-RTOS v2** API wrapper along with native FreeRTOS **Queue Sets (队列集)**.

In standard FreeRTOS applications, a task can only block on a single queue or semaphore at any given time. This project demonstrates how to use a **FreeRTOS Queue Set (`QueueSetHandle_t`)** to allow a single consumer task (`DataPrcsTask`) to monitor and block on multiple queues simultaneously (multiplexed event handling, similar to `select()` in POSIX), waking up immediately when any member queue receives data.

---

## Key Features

- **FreeRTOS Queue Sets (`xQueueCreateSet`, `xQueueAddToSet`, `xQueueSelectFromSet`)**:
  - Configured with `configUSE_QUEUE_SETS = 1` in `FreeRTOSConfig.h`.
  - Aggregates multiple message queues into a unified queue set.
  - Enables a single worker thread to pend on multiple event sources simultaneously without busy polling.
- **Multi-Source Event Queues**:
  - **`BtnCntQueue`**: Holds 16-bit button press counts (`sizeof(uint16_t)`), capacity 5 items.
  - **`UARTMsgQueue`**: Holds single-character serial commands/messages (`sizeof(char)`), capacity 5 items.
  - **`QueueSetHandle`**: Combined event queue set with a capacity of 10 items (sum of member queue capacities).
- **Data Processing Task (`DataPrcsTask` - Multiplexed Consumer)**:
  - Blocks on `xQueueSelectFromSet(QueueSetHandle, osWaitForever)`.
  - Determines which member queue triggered the wake-up and dequeues the item.
  - Dispatches tasks, updates OLED display status, and logs telemetry via USART1.
- **Hardware Interrupt Triggers**:
  - **Button EXTI**: Configured on pin `PB13` (External Interrupt `EXTI15_10_IRQn`).
  - **UART Interrupt**: Configured on USART1 (`USART1_IRQn`) with priority 5 for non-blocking serial communication.
- **OLED Display Interface**: 0.96" SSD1306 (128×64) driven via software I2C (`PB8` = SCL, `PB9` = SDA, slave address `0x78`).
- **UART Serial Logging**: Status telemetry output via USART1 (`PA9` = TX, `PA10` = RX, `115200 8N1`).
- **Dedicated HAL Timebase**: `TIM4` is used as the HAL timebase source (`HAL_IncTick`) to avoid conflict with the FreeRTOS SysTick timer.
- **System Clock**: 72 MHz from HSE (8 MHz) × PLL ×9; FreeRTOS tick rate 1000 Hz.

---

## Task, Queue & Queue Set Specifications

### Tasks

| Task Name | Priority | Stack Size | Entry Function | Description |
| :--- | :--- | :--- | :--- | :--- |
| **`DataPrcsTask`** | `osPriorityNormal` (24) | 128 words (512 B) | `StartDataPrcsTask` | Waits on `QueueSetHandle`, dequeues data from the ready member queue, and processes events. |

### Message Queues

| Queue Identifier | Capacity | Message Item Size | Producer / Source | Consumer |
| :--- | :--- | :--- | :--- | :--- |
| **`BtnCntQueue`** | 5 items | `sizeof(uint16_t)` (2 Bytes) | Button EXTI ISR / Button Handler | `DataPrcsTask` |
| **`UARTMsgQueue`** | 5 items | `sizeof(char)` (1 Byte) | USART1 RX ISR / Serial Handler | `DataPrcsTask` |

### Queue Set

| Queue Set Identifier | Combined Capacity | Member Queues | Description |
| :--- | :--- | :--- | :--- |
| **`QueueSetHandle`** | 10 items | `BtnCntQueue`, `UARTMsgQueue` | Multiplexes both queues; unblocks `DataPrcsTask` when any member queue receives data. |

---

## File Structure

```text
├── CMakeLists.txt              # Root CMake build configuration
├── CMakePresets.json           # Presets for Debug and Release builds
├── config.ioc                  # STM32CubeMX configuration file
├── STM32F103XX_FLASH.ld        # Linker script for STM32F103xB
├── startup_stm32f103xb.s       # Startup assembly file
├── Core/
│   ├── Inc/
│   │   ├── main.h              # Pin assignments and peripheral constants
│   │   ├── FreeRTOSConfig.h    # FreeRTOS kernel configuration (configUSE_QUEUE_SETS = 1)
│   │   ├── stm32f1xx_hal_conf.h# HAL module configuration
│   │   ├── stm32f1xx_it.h      # Interrupt service routine declarations
│   │   ├── OLED.h              # OLED driver API declarations
│   │   ├── OLED_Font.h         # ASCII font bitmaps for OLED display
│   │   ├── usart.h             # USART1 peripheral configuration header
│   │   └── gpio.h              # GPIO peripheral configuration header
│   └── Src/
│       ├── main.c              # System initialization and scheduler launch
│       ├── freertos.c          # Task creation, queue & queue set initialization
│       ├── OLED.c              # Software I2C driver and OLED rendering routines
│       ├── usart.c             # USART1 peripheral initialization
│       ├── gpio.c              # GPIO configuration (Button, OLED)
│       ├── stm32f1xx_hal_timebase_tim.c # TIM4 HAL timebase implementation
│       ├── stm32f1xx_hal_msp.c # HAL MSP (peripheral init/deinit) routines
│       ├── stm32f1xx_it.c      # Interrupt service routines (EXTI, USART)
│       ├── system_stm32f1xx.c  # System clock configuration
│       ├── sysmem.c            # Heap memory management (newlib)
│       └── syscalls.c          # System call stubs (newlib)
├── cmake/
│   ├── user_sources.cmake      # User source file and include directory registration
│   ├── gcc-arm-none-eabi.cmake # Arm GNU toolchain file
│   ├── starm-clang.cmake       # Arm Clang toolchain file
│   └── stm32cubemx/            # CubeMX-generated CMake configurations
├── Drivers/                    # STM32 HAL Driver & CMSIS core
└── Middlewares/
    └── Third_Party/FreeRTOS/   # FreeRTOS kernel source code & CMSIS-RTOS v2 wrapper
```

---

## Hardware Specification & Pinout

| Peripheral / Signal | Pin | Mode / Configuration | Description |
| :--- | :--- | :--- | :--- |
| **User Button (`BTN`)** | `PB13` | GPIO EXTI Rising Edge (`EXTI15_10_IRQn`) | User input trigger for button event count |
| **OLED SCL** | `PB8` | GPIO Output Open-Drain (High-Speed) | Software I2C Clock line |
| **OLED SDA** | `PB9` | GPIO Output Open-Drain (High-Speed) | Software I2C Data line |
| **USART1 TX** | `PA9` | Alternate Function Push-Pull | Serial Transmit (115200 8N1) |
| **USART1 RX** | `PA10` | Input Floating | Serial Receive (`USART1_IRQn`) |

> **Note**: In `OLED.c` the software-I2C macros map `OLED_W_SCL` to `PB8` and `OLED_W_SDA` to `PB9`. The pin names in `main.h` (`OLED_SDA_Pin`/`OLED_SCL_Pin`) are defined accordingly; the macros in `OLED.c` drive the physical display.

---

## Build Environment & Configuration

- **Build System**: CMake 3.22+ with Ninja (`cube-cmake`)
- **Compiler**: Arm GNU Toolchain (`arm-none-eabi-gcc`)
- **RTOS Kernel**: FreeRTOS Kernel V10.3.1 (CMSIS-RTOS v2)
- **FreeRTOS Configuration**:
  - `configUSE_QUEUE_SETS = 1` (Enables Queue Set API in FreeRTOS)
  - `USE_FreeRTOS_HEAP_4` (`configTOTAL_HEAP_SIZE` = 3072 B)

---

## Build & Flash Instructions

### 1. Build using Terminal or VS Code

```bash
# Configure the project with Debug preset
cube-cmake --preset Debug

# Compile and link the target executable
cube-cmake --build --preset Debug
```

### 2. Flashing & Running

1. Flash the compiled ELF file (`build/Debug/config.elf`) to the STM32F103 board using **ST-Link**, **DAP-Link**, or **J-Link**.
2. **Behavior on Run**:
   - Both `BtnCntQueue` and `UARTMsgQueue` are added to `QueueSetHandle`.
   - `DataPrcsTask` blocks waiting on `QueueSetHandle`.
   - When either a button event occurs on `PB13` or a character is received via USART1 (`PA10`), the corresponding queue unblocks the Queue Set.
   - `DataPrcsTask` selects the active queue handle via `xQueueSelectFromSet()`, reads the incoming message, updates the OLED display, and outputs logs over UART.

---

## License

This project is licensed under the **MIT License**.
