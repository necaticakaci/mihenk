# Mihenk Benchmark

Mihenk is a portable, modular, and dependency-free benchmark suite designed for embedded systems. It evaluates the performance of embedded processors using a diverse set of real-world algorithms and providing a comprehensive score.

## Features

- **No Dependencies:** Does not rely on standard C libraries. Includes a custom minimal library.
- **Diverse Workloads:** Includes 9 distinct benchmarks covering integer math, signal processing, physics simulation, cryptography, and data manipulation.
- **Efficiency Metric:** Reports performance normalized by clock speed (Mihenk/MHz).
- **Portable:** Supports compile-time configuration of Platform, CPU Name, and Clock Frequency via Makefile macros.

## Directory Structure

```
mihenk/
├── core/
│   ├── mh_main.c       # Benchmark runner and scoring logic
│   ├── mh_tests.c      # Benchmark tests
│   ├── mh_lib.c        # Minimal library
│   └── mh_data.h       # Test data and verification values
├── port/               # Platform-specific porting layer
│   ├── mh_config.h     # Configuration macros
│   ├── mh_port.c       # Timer and console output implementation
│   └── mh_port.h       # Porting interface definitions
├── main.c              # Entry point
└── Makefile            # Main makefile
```

## Benchmark Tests

1.  **Matrix Multiplication:** 32x32 integer matrix multiplication. Evaluates integer arithmetic performance.
2.  **CRC32:** Standard Cyclic Redundancy Check algorithm.
3.  **Spigot Pi:** Calculates digits of Pi; tests deep integer recursion and division.
4.  **FIR Filter:** Finite Impulse Response filter; simulates DSP workload.
5.  **Physics Simulation:** Simple particle kinematics loop; tests floating point performance.
6.  **Linked List:** Dynamic list traversal and manipulation; tests pointer chasing and memory access latency.
7.  **Block Copy:** Large memory block copy; measures raw memory bandwidth.
8.  **AES-128:** Encryption and Decryption; tests cryptography performance.
9.  **RLE Compression:** Run-Length Encoding; tests data compression performance.

## Building and Running

**Requirements**
- **Compiler:** GCC or another C compiler.
- **Make:** Optional, for using the provided Makefile.

**Quick Start**

The provided `Makefile` allows you to configure the target platform and CPU details directly (Default target: x86).

To build and run the benchmark:
```bash
make run
```

**Configuration**

You can customize the target information in the `Makefile` to reflect your specific hardware:

```makefile
# Makefile Configuration
PLATFORM = "Your Platform Name"    # Example: "Raspberry Pi Pico"
CPU_NAME = "CPU Name"              # Example: "Cortex-M0+"
CPU_CLOCK_HZ = 133000000UL         # Clock frequency in Hz
COMPILER = "GCC"                   # Compiler Name
```

These values are passed to the C code and displayed in the final report.

### Sample Output

```text
===============================================================
MIHENK BENCHMARK
===============================================================
[INFO] PLATFORM: Linux
[INFO] CPU: Generic x86 @ 3200000000 Hz
[INFO] COMPILER: GCC
[INFO] FLAGS: -O3 -Wall -Wextra -Icore -Iport
===============================================================
TEST NAME         | STATUS | TIME(ms) | ITERATIONS   | SCORE
---------------------------------------------------------------
[T1 Matrix Mul ]  | PASS   | 243      | 20000        | 82304 
[T2 CRC32      ]  | PASS   | 112      | 900000       | 8035714
[T3 Spigot Pi  ]  | PASS   | 184      | 2000         | 10869 
[T4 FIR Filter ]  | PASS   | 184      | 300000       | 1630434
[T5 Physics    ]  | PASS   | 227      | 80000        | 352422
[T6 Linked List]  | PASS   | 187      | 200000       | 1069518
[T7 Block Copy ]  | PASS   | 206      | 6000000      | 29126213
[T8 AES-128    ]  | PASS   | 268      | 2000000      | 7462686
[T9 RLE Comp   ]  | PASS   | 238      | 300000       | 1260504
---------------------------------------------------------------
MIHENK SCORE:  1004627
MIHENK/MHz:  313.94
===============================================================
```

## Porting Guide

To port Mihenk Benchmark to a new embedded platform:

1.  **Copy Files:** Copy the `core/` directory and `main.c` to your project.
2.  **Implement Port Layer:**
    *   Create `mh_port.c` implementing the functions defined in `port/mh_port.h`.
    *   **Essential Functions:**
        *   `MH_Start_Timer()`: Start a hardware timer.
        *   `MH_Get_Time_ms()`: Return elapsed time in milliseconds.
        *   `MH_Print_Char(char c)`: Output a character to UART/Console.
3.  **Configure:** Update `port/mh_config.h` (or use compiler macros) to set `CPU_CLOCK_HZ` and iteration counts appropriate for your target speed.

## License

This project is licensed under the MIT License.
