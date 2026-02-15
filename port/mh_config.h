/*
 * Copyright (c) 2026 Necati Çakacı
 * SPDX-License-Identifier: MIT
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * Mihenk Benchmark
 * Configuration Header
 */

#ifndef MH_CONFIG_H
#define MH_CONFIG_H

// Platform Identity
#ifndef MH_PLATFORM
#define MH_PLATFORM       "Unknown"
#endif
#define TARGET_PLATFORM   MH_PLATFORM

// CPU Name
#ifndef MH_CPU_NAME
#define MH_CPU_NAME       "Unknown"
#endif
#define CPU_NAME          MH_CPU_NAME

// CPU Frequency
#ifndef MH_CPU_CLOCK_HZ
#define MH_CPU_CLOCK_HZ   100000000UL
#endif
#define CPU_CLOCK_HZ      MH_CPU_CLOCK_HZ

// Compiler Name
#ifndef MH_COMPILER
#define MH_COMPILER       "Unknown"
#endif
#define TARGET_COMPILER   MH_COMPILER

// Compiler Flags
#ifndef MH_FLAGS
#define MH_FLAGS          "Unknown"
#endif
#define COMPILER_FLAGS    MH_FLAGS

// Test Iteration Counts
// These default values are tuned for a high-performance computer.

#define ITER_MATRIX       20000
#define ITER_CRC32        900000
#define ITER_SPIGOT       2000
#define ITER_FIR          300000
#define ITER_PHYSICS      80000
#define ITER_LINKEDLIST   200000
#define ITER_BLOCKCOPY    6000000
#define ITER_AES          2000000
#define ITER_RLE          300000

// Enable/Disable specific tests

#define ENABLE_T1_MATRIX      1
#define ENABLE_T2_CRC32       1
#define ENABLE_T3_SPIGOT      1
#define ENABLE_T4_FIR         1
#define ENABLE_T5_PHYSICS     1
#define ENABLE_T6_LINKEDLIST  1
#define ENABLE_T7_BLOCKCOPY   1
#define ENABLE_T8_AES         1
#define ENABLE_T9_RLE         1

#endif // MH_CONFIG_H
