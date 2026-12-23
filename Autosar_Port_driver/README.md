# AUTOSAR Port & Low-Level Driver Abstraction Layer

Modular AUTOSAR-compliant PORT and DIO driver implementation designed for layered embedded software architectures, enabling hardware abstraction and clean separation between application logic and microcontroller registers.

## Key Features
- Standardized AUTOSAR PORT and DIO APIs for pin initialization, direction control, and digital I/O
- Register-level hardware abstraction using memory-mapped I/O and modular configuration headers
- Portable structure aimed at reuse across embedded C projects and MCU targets

## Error Handling & Validation
Integrated with **Development Error Tracer (DET)** reporting to catch misconfigurations and invalid API calls during development:
- **Uninitialized Module (`PORT_E_UNINIT`):** Reported when an API is called before `Port_Init()`.
- **Invalid Pin ID (`PORT_E_PARAM_PIN`):** Reported when an out-of-range or unconfigured pin ID is passed.
- **Direction Unchangeable (`PORT_E_DIRECTION_UNCHANGEABLE`):** Reported when attempting to change the direction of a pin configured as fixed.
- **Null Pointer (`PORT_E_PARAM_POINTER`):** Reported when a `NULL` pointer is passed to `Port_GetVersionInfo()`.
- **Invalid Mode (`PORT_E_PARAM_INVALID_MODE`):** Reported when an unsupported pin mode is requested.
- **Mode Unchangeable (`PORT_E_MODE_UNCHANGEABLE`):** Reported when attempting to change the mode of a pin configured as fixed.

## Tools & Concepts
- **Language:** Embedded C
- **Architecture:** AUTOSAR Layered Software Architecture, Hardware Abstraction Layer (HAL)
- **Interfaces:** GPIO, PORT, DIO, DET, Memory-Mapped I/O
