# Arduino Airplane Project

A RC airplane built with Arduino and nRF24L01 radios.
Two firmware targets:

airplane – runs on an Arduino Nano with an integrated nRF24 (flight controller)

ground_station – runs on an Arduino Uno and transmits Playstation 5 controller inputs to the airplane

Work in progress...

## Hardware

## Build

+ Edit [platformio.ini](/platformio.ini) to match your devices.
    - We are using an *Arduino Nano* with an integrated NRF24 radio for the airplane and an *Arduino Uno* for the ground station
+ Flash 
```bash
# Airplane
pio run -e airplane -t upload

# Ground station
pio run -e ground_station -t upload
```
```bash
# Add -t monitor to see logs
pio run -e airplane -t monitor
pio run -e ground_station -t monitor
```