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
 * Test Functions
 */

#include "mh_tests.h"
#include "mh_lib.h"
#include "mh_data.h"
#include "../port/mh_port.h"

/* =========================================================================
   T1: Matrix Multiplication (32-bit Integer)
   ========================================================================= */

static int32_t mat_a[MATRIX_SIZE][MATRIX_SIZE];
static int32_t mat_b[MATRIX_SIZE][MATRIX_SIZE];
static volatile int32_t mat_c[MATRIX_SIZE][MATRIX_SIZE];

int MH_Test_MatrixMul(MH_Test_Result* res) {
    int i, j, k;
    int32_t sum;
    
    // Initialize matrices
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            mat_a[i][j] = (i + j);
            mat_b[i][j] = (i - j);
            mat_c[i][j] = 0;
        }
    }

    for (int iter = 0; iter < ITER_MATRIX; iter++) {
        for (i = 0; i < MATRIX_SIZE; i++) {
            for (j = 0; j < MATRIX_SIZE; j++) {
                sum = 0;
                for (k = 0; k < MATRIX_SIZE; k++) {
                    sum += mat_a[i][k] * mat_b[k][j];
                }
                mat_c[i][j] = sum;
            }
        }
    }
    
    // Verification
    uint32_t hash = 0;
    for (i = 0; i < MATRIX_SIZE; i++) {
        for (j = 0; j < MATRIX_SIZE; j++) {
            hash += mat_c[i][j];
        }
    }
    
    if (hash != MATRIX_GOLDEN_HASH) {
        mh_printf("[DEBUG] Matrix Hash: %u, Expected: %u\n", hash, MATRIX_GOLDEN_HASH);
    }

    res->total_iterations = ITER_MATRIX;
    return (hash == MATRIX_GOLDEN_HASH); 
}

/* =========================================================================
   T2: CRC32
   ========================================================================= */

int MH_Test_CRC32(MH_Test_Result* res) {
    (void)res;
    volatile uint32_t crc;
    const uint8_t *p;

    for (int iter = 0; iter < ITER_CRC32; iter++) {
        crc = 0xFFFFFFFF;
        p = crc_test_data;
        uint32_t len = CRC_DATA_LEN;
        
        while (len--) {
            crc ^= *p++;
            for (int i = 0; i < 8; i++) {
                if (crc & 1)
                    crc = (crc >> 1) ^ 0xEDB88320;
                else
                    crc = (crc >> 1);
            }
        }
        crc = ~crc;
    }

    if (crc != CRC_GOLDEN) {
        mh_printf("[DEBUG] CRC Calculated: 0x%X, Expected: 0x%X\n", crc, CRC_GOLDEN);
    }

    res->total_iterations = ITER_CRC32;
    return (crc == CRC_GOLDEN); 
}

/* =========================================================================
   T3: Spigot Pi
   ========================================================================= */

#define SPIGOT_N 100 // Number of digits
static int spigot_q[SPIGOT_N * 10 / 3 + 2]; // Approximation for array size

int MH_Test_SpigotPi(MH_Test_Result* res) {
    int i, j, q, x;
    int len = (SPIGOT_N * 10) / 3;
    uint32_t hash = 0;

    for (int iter = 0; iter < ITER_SPIGOT; iter++) {
        // Initialize
        hash = 0;
        for (j = 0; j < len; j++) spigot_q[j] = 2000;
        
        for (i = 0; i < SPIGOT_N; i++) {
            q = 0;
            for (j = len; j > 0; j--) {
                x = 10 * spigot_q[j-1] + q * j;
                spigot_q[j-1] = x % (2 * j - 1);
                q = x / (2 * j - 1);
            }
            spigot_q[0] = q % 10;
            q = q / 10;
            // Simple rolling hash to verify ALL digits
            hash = (hash * 31) + q;
        }
    }
    
    if (hash != SPIGOT_GOLDEN_HASH) {
        mh_printf("[DEBUG] Spigot Hash: %u, Expected: %u\n", hash, SPIGOT_GOLDEN_HASH);
    }

    res->total_iterations = ITER_SPIGOT;
    return (hash == SPIGOT_GOLDEN_HASH); 
}

/* =========================================================================
   T4: FIR Filter
   ========================================================================= */

#define FIR_LEN 32
static const int16_t fir_coeffs[FIR_LEN] = { 
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16,
    16, 15, 14, 13, 12, 11, 10, 9, 8, 7, 6, 5, 4, 3, 2, 1 
};
static volatile int16_t fir_input[64];
static volatile int32_t fir_output[64];

int MH_Test_FIR(MH_Test_Result* res) {
    for(int i=0; i<64; i++) fir_input[i] = i;

    for (int iter = 0; iter < ITER_FIR; iter++) {
        for (int i = 0; i < 64 - FIR_LEN; i++) {
            int32_t acc = 0;
            for (int k = 0; k < FIR_LEN; k++) {
                acc += (int32_t)fir_input[i + k] * fir_coeffs[k];
            }
            fir_output[i] = acc;
        }
    }

    // Verification
    uint32_t hash = 0;
    for (int i = 0; i < 64 - FIR_LEN; i++) {
        hash += fir_output[i];
    }

    if (hash != FIR_GOLDEN_HASH) {
        mh_printf("[DEBUG] FIR Hash: %u, Expected: %u\n", hash, FIR_GOLDEN_HASH);
    }

    res->total_iterations = ITER_FIR;
    return (hash == FIR_GOLDEN_HASH);
}

/* =========================================================================
   T5: Physics Simulation
   ========================================================================= */

typedef struct {
    float x, y;
    float vx, vy;
} Particle;

int MH_Test_Physics(MH_Test_Result* res) {
    volatile Particle p = {0.0f, 100.0f, 10.0f, 0.0f};
    float dt = 0.01f;
    float g = 9.81f;

    for (int iter = 0; iter < ITER_PHYSICS; iter++) {
        p.x = 0.0f; p.y = 100.0f; p.vx = 10.0f; p.vy = 0.0f;
        for (int step = 0; step < 1000; step++) {
            p.x += p.vx * dt;
            p.y += p.vy * dt;
            p.vy -= g * dt;
            if (p.y < 0) {
                p.y = 0.0f;
                p.vy = -p.vy * 0.8f; // Bounce
            }
        }
    }

    int final_y = (int)p.y;
    // Allow +/- 1 tolerance for floating point variations
    int valid = (final_y >= PHYSICS_GOLDEN_Y - 1) && (final_y <= PHYSICS_GOLDEN_Y + 1);

    if (!valid) {
        mh_printf("[DEBUG] Physics Final Y: %d, Expected: %d (+/- 1)\n", final_y, PHYSICS_GOLDEN_Y);
    }

    res->total_iterations = ITER_PHYSICS;
    return valid;
}

/* =========================================================================
   T6: Linked List
   ========================================================================= */

typedef struct Node {
    int value;
    struct Node* next;
} Node_t;

#define LIST_NODES 100
static Node_t nodes[LIST_NODES];

int MH_Test_LinkedList(MH_Test_Result* res) {
    // Pseudo-random shuffle for realistic pointer chasing
    int indices[LIST_NODES];
    for(int i=0; i<LIST_NODES; i++) indices[i] = i;
    
    uint32_t seed = 0x12345678;
    for (int i = LIST_NODES - 1; i > 0; i--) {
        seed = seed * 1103515245 + 12345;
        int j = (seed >> 16) % (i + 1);
        int temp = indices[i];
        indices[i] = indices[j];
        indices[j] = temp;
    }

    // Link nodes based on shuffled indices to defeat hardware prefetcher
    for (int i = 0; i < LIST_NODES - 1; i++) {
        nodes[indices[i]].value = indices[i];
        nodes[indices[i]].next = &nodes[indices[i+1]];
    }
    nodes[indices[LIST_NODES - 1]].value = indices[LIST_NODES - 1];
    nodes[indices[LIST_NODES - 1]].next = &nodes[indices[0]]; // Circular

    volatile uint32_t sum = 0; 
    Node_t* current = &nodes[indices[0]]; // Start from the first node in the shuffled chain

    for (int iter = 0; iter < ITER_LINKEDLIST; iter++) {
        for (int i = 0; i < LIST_NODES * 10; i++) {
            sum += current->value;
            current = current->next;
        }
    }
    
    // Verification: Sum of 0..99 is 4950. We visit list 10 times per iter.
    uint32_t expected = (uint32_t)(4950ULL * 10 * ITER_LINKEDLIST);
    if (sum != expected) {
        mh_printf("[DEBUG] LinkedList Sum: %u, Expected: %u\n", sum, expected);
    }
    
    res->total_iterations = ITER_LINKEDLIST;
    return (sum == expected);
}

/* =========================================================================
   T7: Block Copy
   ========================================================================= */

int MH_Test_BlockCopy(MH_Test_Result* res) {
    volatile uint8_t* v_dest = copy_dest;
    
    // Reset source to ensure deterministic behavior across runs
    mh_memset(copy_src, 0, COPY_BUF_SIZE);

    for (int iter = 0; iter < ITER_BLOCKCOPY; iter++) {
        mh_memcpy((void*)v_dest, copy_src, COPY_BUF_SIZE);
        copy_src[0]++;
    }

    // Verification
    uint8_t expected = (uint8_t)(ITER_BLOCKCOPY - 1);
    
    if (v_dest[0] != expected) {
        mh_printf("[DEBUG] BlockCopy Fail: Dest[0]=%u, Expected=%u\n", v_dest[0], expected);
    }

    res->total_iterations = ITER_BLOCKCOPY;
    return (v_dest[0] == expected);
}

/* =========================================================================
   T8: AES-128
   ========================================================================= */

#define AES_BLOCK_SIZE 16
#define AES_ROUNDS 10
#define AES_KEY_SIZE 16
#define AES_EXP_KEY_SIZE (AES_BLOCK_SIZE * (AES_ROUNDS + 1))

static void aes_sub_bytes(uint8_t *state) {
    for (int i = 0; i < AES_BLOCK_SIZE; i++) state[i] = sbox[state[i]];
}

static void aes_shift_rows(uint8_t *state) {
    uint8_t temp;
    temp = state[1]; state[1] = state[5]; state[5] = state[9]; state[9] = state[13]; state[13] = temp;
    temp = state[2]; state[2] = state[10]; state[10] = temp;
    temp = state[6]; state[6] = state[14]; state[14] = temp;
    temp = state[15]; state[15] = state[11]; state[11] = state[7]; state[7] = state[3]; state[3] = temp;
}

static inline uint8_t aes_xtime(uint8_t x) {
    return (x << 1) ^ ((uint8_t)(-(int8_t)(x >> 7)) & 0x1b);
}

static void aes_mix_columns(uint8_t *state) {
    uint8_t tmp, tm, t;
    for (int i = 0; i < 16; i += 4) {
        t = state[i];
        tmp = state[i] ^ state[i+1] ^ state[i+2] ^ state[i+3];
        tm = state[i] ^ state[i+1]; tm = aes_xtime(tm); state[i] ^= tm ^ tmp;
        tm = state[i+1] ^ state[i+2]; tm = aes_xtime(tm); state[i+1] ^= tm ^ tmp;
        tm = state[i+2] ^ state[i+3]; tm = aes_xtime(tm); state[i+2] ^= tm ^ tmp;
        tm = state[i+3] ^ t; tm = aes_xtime(tm); state[i+3] ^= tm ^ tmp;
    }
}

static void aes_add_round_key(uint8_t *state, const uint8_t *round_key) {
    for (int i = 0; i < AES_BLOCK_SIZE; i++) state[i] ^= round_key[i];
}

static void aes_key_expansion(const uint8_t *key, uint8_t *round_keys) {
    int i, j;
    uint8_t temp[4], k;
    for (i = 0; i < AES_KEY_SIZE; i++) round_keys[i] = key[i];
    for (i = AES_KEY_SIZE; i < AES_EXP_KEY_SIZE; i += 4) {
        for (j = 0; j < 4; j++) temp[j] = round_keys[i - 4 + j];
        if (i % AES_KEY_SIZE == 0) {
            k = temp[0];
            temp[0] = sbox[temp[1]] ^ rcon[i / AES_KEY_SIZE];
            temp[1] = sbox[temp[2]];
            temp[2] = sbox[temp[3]];
            temp[3] = sbox[k];
        }
        for (j = 0; j < 4; j++) round_keys[i + j] = round_keys[i - AES_KEY_SIZE + j] ^ temp[j];
    }
}

static void aes_encrypt_block(const uint8_t *input, const uint8_t *round_keys, volatile uint8_t *output) {
    uint8_t state[16];
    mh_memcpy(state, input, 16);
    aes_add_round_key(state, round_keys);
    for (int round = 1; round < AES_ROUNDS; round++) {
        aes_sub_bytes(state);
        aes_shift_rows(state);
        aes_mix_columns(state);
        aes_add_round_key(state, round_keys + round * 16);
    }
    aes_sub_bytes(state);
    aes_shift_rows(state);
    aes_add_round_key(state, round_keys + AES_ROUNDS * 16);
    for (int i = 0; i < 16; i++) output[i] = state[i];
}

int MH_Test_AES128(MH_Test_Result* res) {
    uint8_t round_keys[AES_EXP_KEY_SIZE];
    volatile uint8_t ciphertext[16];
    
    // Pre-calculate key expansion
    aes_key_expansion(aes_key, round_keys);
    
    for (int iter = 0; iter < ITER_AES; iter++) {
        aes_encrypt_block(aes_pt, round_keys, ciphertext);
    }

    // Verification
    int match = 1;
    for(int i=0; i<16; i++) if(ciphertext[i] != aes_ct_golden[i]) match = 0;

    if (!match) {
        mh_printf("[DEBUG] AES Fail.\n");
    }

    res->total_iterations = ITER_AES;
    return match;
}

/* =========================================================================
   T9: RLE Compression
   ========================================================================= */

static volatile uint8_t rle_in[1024];
static volatile uint8_t rle_out[2048];

int MH_Test_RLE(MH_Test_Result* res) {
    // Init RLE data
    for(int i=0; i<1024; i++) rle_in[i] = i & 7;

    for (int iter = 0; iter < ITER_RLE; iter++) {
        int in_idx = 0;
        int out_idx = 0;
        while (in_idx < 1024) {
            uint8_t val = rle_in[in_idx];
            int run = 1;
            while (in_idx + run < 1024 && rle_in[in_idx + run] == val && run < 255) {
                run++;
            }
            rle_out[out_idx++] = run;
            rle_out[out_idx++] = val;
            in_idx += run;
        }
    }

    // Verification
    uint32_t hash = 0;
    // Output size is fixed 2048 for this specific pattern
    for(int i=0; i<2048; i++) hash += rle_out[i];

    if (hash != RLE_GOLDEN_HASH) {
        mh_printf("[DEBUG] RLE Hash: %u, Expected: %u\n", hash, RLE_GOLDEN_HASH);
    }

    res->total_iterations = ITER_RLE;
    return (hash == RLE_GOLDEN_HASH);
}
