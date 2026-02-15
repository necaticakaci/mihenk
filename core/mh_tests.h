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
 * Test Functions Header
 */

#ifndef MH_TESTS_H
#define MH_TESTS_H

#include <stdint.h>
#include "mh_config.h"

typedef struct {
    uint32_t total_iterations;
} MH_Test_Result;

// Test Functions - Return 1 on PASS, 0 on FAIL

int MH_Test_MatrixMul(MH_Test_Result* res);
int MH_Test_CRC32(MH_Test_Result* res);
int MH_Test_SpigotPi(MH_Test_Result* res);
int MH_Test_FIR(MH_Test_Result* res);
int MH_Test_Physics(MH_Test_Result* res);
int MH_Test_LinkedList(MH_Test_Result* res);
int MH_Test_BlockCopy(MH_Test_Result* res);
int MH_Test_AES128(MH_Test_Result* res);
int MH_Test_RLE(MH_Test_Result* res);

#endif // MH_TESTS_H
