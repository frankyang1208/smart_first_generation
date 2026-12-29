# PIC32 Industrial Smart I/O Platform

## Overview

This repository contains the first-generation industrial Smart I/O firmware platform based on the Microchip PIC32 microcontroller.

The platform is developed using a bare-metal firmware architecture (without an operating system). It integrates digital I/O, network communication, industrial protocol stacks, an embedded web server, and custom firmware-update functionality.

A key engineering feature of this platform is the in-house development of DNP3, Modbus, and SNMP protocol implementations from scratch rather than integration of third-party application-layer protocol stacks.

## Core Capabilities

| Component | Implementation |
| --- | --- |
| Microcontroller | Microchip PIC32 |
| Firmware architecture | Bare-metal embedded firmware |
| Industrial communication | Custom DNP3 and Modbus implementations |
| Network management | Custom SNMP implementation |
| Embedded web server | HTTP and HTTPS server |
| Device firmware update | Custom PIC32-side bootloader |
| Host firmware update | PC-side firmware upload application |
| Product interfaces | Industrial digital I/O and fiber optic communication |

## System Architecture

```text
+------------------------------------------------------------+
|                  Device Application Layer                  |
|       Digital I/O Monitoring / Output Control              |
+------------------------------------------------------------+
|              Network Application Services                  |
|   DNP3   |   Modbus   |   SNMP   |   HTTP / HTTPS          |
+------------------------------------------------------------+
|         Networking and Hardware Interface Layer            |
+------------------------------------------------------------+
|          Microchip PIC32 Bare-Metal Firmware               |
+------------------------------------------------------------+
|         Product Hardware / Digital I/O / Fiber Link        |
+------------------------------------------------------------+

Separate maintenance path:

 PC Firmware Upload Application <----> PIC32 Bootloader
```

The diagram is a conceptual representation of the system capabilities rather than a literal software task or protocol-layer hierarchy.

## Industrial Protocol Development

### DNP3 (Distributed Network Protocol)

Custom DNP3 firmware developed for industrial monitoring and control applications. The implementation integrates industrial data communication with the PIC32 device application.

### Modbus

Custom Modbus firmware developed to exchange industrial I/O data with compatible equipment and monitoring systems.

### SNMP (Simple Network Management Protocol)

Custom SNMP firmware developed for network-based device monitoring and management.

All three protocols were implemented in-house from scratch on the PIC32 platform. Exact protocol versions, transport variants, supported functions, and interoperability requirements are product-specific.

## Embedded HTTP/HTTPS Server

The device firmware includes an embedded HTTP/HTTPS server running on the PIC32 platform.

The web server provides a foundation for network-accessible device management and interaction with the embedded application. HTTPS enables encrypted web communication through TLS.

## Custom Firmware Update System

The firmware update solution consists of two complementary software components developed for the target device and the host PC.

| Component | Responsibility |
| --- | --- |
| PIC32-side bootloader | Receives firmware image data and supports programming device firmware. |
| PC-side firmware upload application | Selects and transfers firmware images to the PIC32 device through the supported update interface. |

```text
+-----------------------+     +----------------------+
|       Host PC         |     |     PIC32 Device     |
|                       |     |                      |
| Firmware Image        |     | PIC32 Bootloader     |
|         |             |     |         |            |
| Firmware Upload Tool  |<--->| Firmware Programming |
|                       |     |         |            |
|                       |     | Device Application   |
+-----------------------+     +----------------------+
```

The two-sided implementation enables device firmware maintenance without relying solely on an external hardware programmer. Transport, firmware image format, and validation procedures depend on the particular bootloader implementation.

## Repository Structure

Selected project directories on the repository's `main` branch:

### Fiber optic I/O projects

- [PIC32_FIBER_INPUT_4CH](PIC32_FIBER_INPUT_4CH/)
- [PIC32_FIBER_INPUT_8CH](PIC32_FIBER_INPUT_8CH/)
- [PIC32_FIBER_OUTPUT_48CH](PIC32_FIBER_OUTPUT_48CH/)
- [PIC32_FIBER_OUTPUT_4CH_SINGLE](PIC32_FIBER_OUTPUT_4CH_SINGLE/)
- [PIC32_FIBER_SMART_IO](PIC32_FIBER_SMART_IO/)

### Networked I/O projects

- [PIC32_INPUT_4CH_TLS_TRAP_DNP](PIC32_INPUT_4CH_TLS_TRAP_DNP/)
- [PIC32_INPUT_8CHS_TLS_DNP](PIC32_INPUT_8CHS_TLS_DNP/)
- [PIC32_OUTPUT_4CH_TLS_DNP](PIC32_OUTPUT_4CH_TLS_DNP/)
- [PIC32_OUTPUT_8CHS_TLS_DNP](PIC32_OUTPUT_8CHS_TLS_DNP/)

Directory names are preserved as they appear in the source repository. Product-specific features may differ between projects.

## Engineering Development Scope

- Bare-metal embedded firmware architecture for Microchip PIC32.
- Low-level hardware/software integration and digital I/O control.
- In-house industrial protocol development and application integration.
- Embedded networking and HTTP/HTTPS server development.
- PIC32 bootloader design and PC-side firmware update software.
- Firmware integration across multiple industrial I/O products.
- Device-level debugging, functional testing, and firmware maintenance.

## Development and Deployment

Use the project-specific source files, MCU configuration, toolchain settings, and firmware update procedure for the selected hardware variant. The exact build configuration, compiler version, supported MCU part number, and programming steps should be documented with the corresponding project.

## Applications

- Industrial digital I/O monitoring and control
- Remote I/O over fiber optic communication links
- Industrial data acquisition and telemetry
- Network-based device management
- Field firmware maintenance

## Source Repository

[smart_first_generation](https://github.com/frankyang1208/smart_first_generation)
