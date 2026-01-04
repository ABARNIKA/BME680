# Interfacing BME680 Sensor with STM32F446RE for Environmental Monitoring

## Introduction
The **BME680** is a multi-sensor device from **Bosch Sensortec** that measures temperature, humidity, pressure, and gas resistance to estimate air quality. It is widely used in IoT and embedded applications for environmental monitoring.

---

## Software Requirements
- **STM32CubeIDE** – Coding, compiling, and debugging  
- **STM32CubeMX** – Peripheral initialization  
- **HAL Driver Libraries**
  - GPIO
  - I2C
  - UART
  - EXTI
- **BME680 Custom Driver**
  - Located under `Drivers/BME680`

---

## Task Implementation

### Project Setup in STM32CubeIDE

**Step 1:**  
Open STM32CubeIDE and create a new project:  
In the Board Selector window, search and select **NUCLEO-F446RE (STM32F446RET6)**.

**Step 2:**  
Provide a project name and click **Finish**. STM32CubeIDE will generate the project successfully.

---

## Peripheral Configuration

**Step 3: I2C Configuration**  
Open the `.ioc` file and enable **I2C1**. STM32CubeMX will automatically assign the pins:

| STM32 Pin | Function |
|---------|----------|
| PB8 | I2C1_SCL |
| PB9 | I2C1_SDA |

---

**Step 4: USART1 Configuration**  
Enable **USART1** and set the mode to **Asynchronous**.

| STM32 Pin | Function |
|---------|----------|
| PA9 | USART1_TX |
| PA10 | USART1_RX |

---

**Step 5:**  
Enable **RCC (Reset and Clock Control)** to ensure proper clock configuration.

**Step 6:**  
Save the `.ioc` file and allow automatic code generation.

---

## Adding the BME680 Library

**Step 7:**  
Download the BME680 driver library from GitHub.

**Step 8:**  
Create a folder named:

---

**Step 9: Include Path Configuration**  
Go to:

**Step 10:**  
Apply changes, rebuild the project, and include the BME680 header files in your source code.

---

## Build the Project

**Step 11:**  
Click **Build** in STM32CubeIDE.

**Step 12:**  
Ensure there are no compilation errors.

---

## Hardware Connections

Connect the **BME680 sensor** to the **STM32 NUCLEO-F446RE** as follows:

| BME680 | STM32 |
|------|-------|
| GND | GND |
| VCC | 3.3V |
| SCL | PB8 (I2C1_SCL) |
| SDA | PB9 (I2C1_SDA) |

---

## Debug and Run

**Step 18:**  
Start a debug session in STM32CubeIDE and click **Resume (▶)** to run the program.

**Step 19:**  
The BME680 initializes and displays the following values on the console:
- Temperature
- Humidity
- Pressure
- Gas Resistance

---

## Output
Environmental sensor readings are displayed in real time via UART.

---

## Reference
BME680 STM32 Driver Source:  
https://github.com/martinius96/BME680-STM32
