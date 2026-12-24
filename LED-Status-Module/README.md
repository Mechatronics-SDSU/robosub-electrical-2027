# Sion LED Status Module

STM32 firmware for the Sion submarine LED status module.

## Hardware

- MCU: STM32G031K8Tx
- LED: WS2812B
- LED data output: PA0 / TIM2_CH1
- I²C peripheral: I2C1
- I²C SCL: PB6
- I²C SDA: PB7
- Debug interface: PA13 / PA14
- System clock: 64 MHz

## Firmware

The STM32 receives LED commands over I²C and generates the WS2812B waveform locally using:

- TIM2 PWM
- DMA1_Channel1
- WS2812B-compatible 800 kHz timing
- RGB color presets and wrapper functions

The firmware is organized as an STM32CubeIDE project.

## Project Structure

```text
LED-Status-Module/
├── Core/
│   ├── Inc/
│   │   ├── dma_led.h
│   │   └── i2c_protocol.h
│   └── Src/
│       ├── dma_led.c
│       ├── i2c_protocol.c
│       └── main.c
├── Drivers/
├── Startup/
├── docs/
├── SLED MCU CONFIG.ioc
└── STM32G031K8TX_FLASH.ld
