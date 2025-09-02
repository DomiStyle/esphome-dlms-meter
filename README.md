# Overview

A rewrite of the custom component for ESPHome for reading meter data sent by the Kaifa MA309M via M-Bus in 2025.

# Features

* Exposes all data sent from the smart meter as sensors
* Allows grouping data together in a single report for storing in InfluxDB or similar

# Supported meters

* Kaifa MA309M

# Supported providers

* [TINETZ-Tiroler Netze GmbH](https://www.tinetz.at)
* [Salzburg Netz GmbH](https://www.salzburgnetz.at)
* [Innsbrucker Kommunalbetriebe Aktiengesellschaft](https://www.ikb.at)
* [Vorarlberger Energienetze GmbH](https://www.vorarlbergnetz.at)

# Exposed sensors

* Voltage L1
* Voltage L2
* Voltage L3
* Amperage L1
* Amperage L2
* Amperage L3
* Active Power Plus
* Active Power Minus
* Active Energy Plus
* Active Energy Minus
* Reactive Energy Plus
* Reactive Energy Minus

# Requirements

* ESP32 ([supported by ESPHome](https://esphome.io/#devices))
* RJ11 cable
* M-Bus to UART board (e.g. https://www.mikroe.com/m-bus-slave-click)
* RJ11 breakout board **or** soldering iron with some wires
* ESPHome 2025 or newer

# Notes

* Tested with ESP32dev and esphome:2025.8.2

# Software installation

This software installation guide assumes some familiarity with ESPHome.

* Clone this repository into your ESPHome config file
* Edit secrets.yaml and smartmeter2025.yaml 
* **Don't forget to add your decryption key in smartmeter2025.yaml**
* Connect your ESP
* let esphome install the smartmeter2025.yaml
* Disconnect the ESP and continue with hardware installation

Make sure your directory structure looks like this:
<br/><br/>
 secrets.yaml<br/>
 smartmeter2025.yaml<br/>
 components/<br/>
└── dlms/<br/>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;    ├── /_/_init/_/_.py<br/>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;    ├── sensor.py<br/>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;    ├── text_sensor.py<br/>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;    ├── dlms.h<br/>
&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;    └── dlms.cpp<br/>
    
# Hardware installation

* Cut one end of the RJ11 cable and connect wires to pin 1 & 3 **OR** Plug RJ11 into a breakout board
* Connect everything according to this table:

| **ESP32** | **M-Bus Board**           | **RJ11** | **Notes** |
| --------- | ------------- | ---------------- | ----------- |
| 3.3V        | 3V3 | - | 3.3V power |
| GND      | GND | - | Ground |
| GPIO03       | RX    | - | Connect RX from the M-Bus board to TX from the ESP |
| GPIO01    | TX    | - | Connect TX from the M-Bus board to RX from the ESP |
| -    | MBUS1    | 3 | Connect M-Bus board to smart meter, polarity does not matter |
| -    | MBUS2    | 4 | Connect M-Bus board to smart meter, polarity does not matter |
