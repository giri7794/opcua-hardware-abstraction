# OPC UA Hardware Abstraction Layer (HAL)

## Description

A C++ implementation of a Hardware Abstraction Layer (HAL) with OPC UA integration, allowing remote control of hardware devices like ADCs via polymorphic base class pointers. Supports init, start, stop, and read operations for multiple device types.

## Features

* Base class `ADC` with derived classes (`ADC_105`, `ADC_107`).
* OPC UA server exposes HAL methods as remote-callable nodes.
* Supports human-readable NodeIds (e.g., `ADC/Config`).
* Polymorphic calls allow switching between device types seamlessly.
* Simulated ADC values for testing.

## Requirements

* C++17 or higher
* [open62541](https://github.com/open62541/open62541) OPC UA library
* CMake 3.20+
* Linux or Windows

## Installation

1. Clone the repository:

   ```bash
   git clone https://github.com/yourusername/opcua-hardware-abstraction.git
   cd opcua-hardware-abstraction
   ```
2. Create a build directory:

   ```bash
   mkdir build && cd build
   ```
3. Generate build files with CMake:

   ```bash
   cmake ..
   ```
4. Build the project:

   ```bash
   cmake --build .
   ```

## Usage

1. Start the OPC UA server:

   ```bash
   ./opcua_server.exe
   ```
2. Connect using an OPC UA client (e.g., UA Expert) to `opc.tcp://localhost:4840`.
3. Call methods on ADC objects:

   * `init(sampleRate, amplitude, frequency)`
   * `start()`
   * `stop()`
   * `read()`

## Example

```cpp
ADC* adc = new ADC_105();
adc->init(1000, 1024, 1.0);
adc->start();
int value = adc->read();
adc->stop();
```

## License

MIT License

## Author

Giriprakash K
