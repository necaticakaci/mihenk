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
 * Logic and Reporting
 */

#include "mh_main.h"
#include "mh_tests.h"
#include "mh_lib.h"
#include "../port/mh_port.h"

typedef struct {
    const char* name;
    int (*func)(MH_Test_Result*);
    uint32_t baseline_iter;
    uint32_t enabled;
} Test_Entry;

static Test_Entry tests[] = {
    { "T1 Matrix Mul ", MH_Test_MatrixMul, ITER_MATRIX,     ENABLE_T1_MATRIX        },
    { "T2 CRC32      ", MH_Test_CRC32,     ITER_CRC32,      ENABLE_T2_CRC32         },
    { "T3 Spigot Pi  ", MH_Test_SpigotPi,  ITER_SPIGOT,     ENABLE_T3_SPIGOT        },
    { "T4 FIR Filter ", MH_Test_FIR,       ITER_FIR,        ENABLE_T4_FIR           },
    { "T5 Physics    ", MH_Test_Physics,   ITER_PHYSICS,    ENABLE_T5_PHYSICS       },
    { "T6 Linked List", MH_Test_LinkedList,ITER_LINKEDLIST, ENABLE_T6_LINKEDLIST    },
    { "T7 Block Copy ", MH_Test_BlockCopy, ITER_BLOCKCOPY,  ENABLE_T7_BLOCKCOPY     },
    { "T8 AES-128    ", MH_Test_AES128,    ITER_AES,        ENABLE_T8_AES           },
    { "T9 RLE Comp   ", MH_Test_RLE,       ITER_RLE,        ENABLE_T9_RLE           },
};

#define NUM_TESTS (sizeof(tests)/sizeof(tests[0]))

static float mh_log2_high_prec(unsigned int val) {
    if (val == 0) return 0.0f;

    int msb = 0;
    unsigned int v = val;
    while (v >>= 1) msb++;

    unsigned int mask = 1 << msb;
    float mantissa = (float)(val & ~mask) / (float)mask;
    
    float m2 = mantissa * mantissa;
    float m3 = m2 * mantissa;
    float m4 = m3 * mantissa;

    float ln_1_plus_x = mantissa - (m2 * 0.5f) + (m3 * 0.333333f) - (m4 * 0.25f);

    return (float)msb + (ln_1_plus_x * 1.442695f);
}

// exp2(x) = 2^x = 2^(I + F) = 2^I * 2^F
static float mh_exp2_high_prec(float val) {
    int integer_part = (int)val;
    float fractional_part = val - (float)integer_part;
    
    float x     = fractional_part * 0.693147f;
    float x2    = x * x;
    float x3    = x2 * x;
    float x4    = x3 * x;

    float exp_x = 1.0f + x + (x2 * 0.5f) + (x3 * 0.166666f) + (x4 * 0.041666f);

    // Quick integer power of 2
    float two_pow_i = 1.0f;
    if (integer_part > 0) {
        if (integer_part < 31) {
             two_pow_i = (float)(1UL << integer_part);
        } else {
             // Fallback for very large scores
             while(integer_part--) two_pow_i *= 2.0f;
        }
    }

    return two_pow_i * exp_x;
}

void MH_Run_All_Tests(void) {
    mh_printf("\n===============================================================\n");
    mh_printf("MIHENK BENCHMARK\n");
    mh_printf("===============================================================\n");
    mh_printf("[INFO] PLATFORM: %s\n", TARGET_PLATFORM);
    mh_printf("[INFO] CPU: %s @ %u Hz\n", CPU_NAME, CPU_CLOCK_HZ);
    mh_printf("[INFO] COMPILER: %s\n", TARGET_COMPILER);
    mh_printf("[INFO] FLAGS: %s\n", COMPILER_FLAGS);
    mh_printf("===============================================================\n");
    mh_printf("TEST NAME         | STATUS | TIME(ms) | ITERATIONS   | SCORE\n");
    mh_printf("---------------------------------------------------------------\n");

    float log_sum = 0.0f;
    int tests_run = 0;
    int any_fail = 0;

    for (size_t i = 0; i < NUM_TESTS; i++) {
        if (!tests[i].enabled) continue;

        MH_Test_Result res;
        res.total_iterations = 0;

        MH_Start_Timer();
        int pass = tests[i].func(&res);
        uint32_t time = MH_Get_Time_ms();
        if (time == 0) time = 1; // Avoid divide by zero

        // Warning for low resolution timing
        if (time < 100) {
            mh_printf("[WARN] Test time (%u ms) too short for accurate score! Increase ITER.\n", time);
        }

        uint32_t score = 0;
        if (pass) {
            uint64_t score_64 = ((uint64_t)res.total_iterations * 1000) / time;
            score = (uint32_t)score_64;

            // Logarithmic accumulation
            if (score > 0) {
                log_sum += mh_log2_high_prec(score);
            }
            tests_run++;
        } else {
            any_fail = 1;
            // Fail means geometric mean becomes 0 (log(-inf))
        }

        mh_printf("[%s]  | %s   | %-4u     | %-8u     | %-6u\n", 
                  tests[i].name, 
                  pass ? "PASS" : "FAIL", 
                  time, 
                  res.total_iterations, 
                  score);
    }

    mh_printf("---------------------------------------------------------------\n");
    
    uint32_t final_score = 0;
    if (tests_run > 0 && !any_fail) {
        // Geometric Mean = exp( (Sum log) / N )
        float avg_log = log_sum / (float)tests_run;
        final_score = (uint32_t)mh_exp2_high_prec(avg_log);
    } else {
        final_score = 0;
    }

    mh_printf("MIHENK SCORE:  %u\n", final_score);

    if (CPU_CLOCK_HZ > 999999) { 
        unsigned int mhz = CPU_CLOCK_HZ / 1000000;
        if (mhz > 0) {
            unsigned int eff_int = final_score / mhz;
            unsigned int rem = final_score % mhz;
            unsigned int eff_dec = (unsigned int)(((uint64_t)rem * 100) / mhz);

            mh_printf("MIHENK/MHz:  %u.", eff_int);
            if (eff_dec < 10) mh_printf("0");
            mh_printf("%u\n", eff_dec);
        }
    }
    mh_printf("===============================================================\n");
}
