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
 * Porting Layer
 */

#include "mh_port.h"
#include <stdio.h>
#include <time.h>

static clock_t start_time;

void MH_Port_Init(void) {
    // Hardware specific initializations
}

void MH_Start_Timer(void) {
    start_time = clock();
}

void MH_Stop_Timer(void) {
    // Optional: Stop hardware timer if applicable
}

uint32_t MH_Get_Time_ms(void) {
    clock_t now = clock();
    double elapsed_sec = (double)(now - start_time) / CLOCKS_PER_SEC;
    return (uint32_t)(elapsed_sec * 1000.0);
}

void MH_Print_Char(char c) {
    putchar(c);
}
