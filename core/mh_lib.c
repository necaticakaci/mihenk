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
 * Core Library
 */

#include <stdarg.h>
#include "mh_lib.h"
#include "../port/mh_port.h" 

void* mh_memset(void* ptr, int value, size_t num) {
    unsigned char* p = (unsigned char*)ptr;
    while (num--) {
        *p++ = (unsigned char)value;
    }
    return ptr;
}

void* mh_memcpy(void* dest, const void* src, size_t num) {
    unsigned char* d = (unsigned char*)dest;
    const unsigned char* s = (const unsigned char*)src;
    while (num--) {
        *d++ = *s++;
    }
    return dest;
}

int mh_strcmp(const char* str1, const char* str2) {
    while (*str1 && (*str1 == *str2)) {
        str1++;
        str2++;
    }
    return *(const unsigned char*)str1 - *(const unsigned char*)str2;
}

size_t mh_strlen(const char* str) {
    const char* s = str;
    while (*s) s++;
    return s - str;
}

static void mh_print_int(int value, int width) {
    char buffer[12];
    int i = 0;
    int is_neg = 0;
    int pad_char = ' ';

    if (value == 0) {
        buffer[i++] = '0';
    } else {
        if (value < 0) {
            is_neg = 1;
            value = -value;
        }
        while (value > 0) {
            buffer[i++] = (value % 10) + '0';
            value /= 10;
        }
    }

    int len = i + (is_neg ? 1 : 0);
    int padding = (width > 0) ? (width - len) : ((-width) - len);
    if (padding < 0) padding = 0;

    // Right Align
    if (width > 0) {
        while (padding-- > 0) MH_Print_Char(pad_char);
    }
    
    if (is_neg) MH_Print_Char('-');
    while (i > 0) MH_Print_Char(buffer[--i]);

    // Left Align
    if (width < 0) {
        while (padding-- > 0) MH_Print_Char(pad_char);
    }
}

static void mh_print_uint(unsigned int value, int width) {
    char buffer[12];
    int i = 0;

    if (value == 0) {
        buffer[i++] = '0';
    } else {
        while (value > 0) {
            buffer[i++] = (value % 10) + '0';
            value /= 10;
        }
    }
    
    int len = i;
    int padding = (width > 0) ? (width - len) : ((-width) - len);
    if (padding < 0) padding = 0;

    // Right Align
    if (width > 0) {
        while (padding-- > 0) MH_Print_Char(' ');
    }

    while (i > 0) MH_Print_Char(buffer[--i]);

    // Left Align
    if (width < 0) {
        while (padding-- > 0) MH_Print_Char(' ');
    }
}

static void mh_print_hex(unsigned int value, int width) {
    char buffer[12];
    int i = 0;
    const char* hex = "0123456789ABCDEF";

    if (value == 0) {
        buffer[i++] = '0';
    } else {
        while (value > 0) {
            buffer[i++] = hex[value & 0xF];
            value >>= 4;
        }
    }

    int len = i;
    int padding = (width > 0) ? (width - len) : ((-width) - len);
    if (padding < 0) padding = 0;

    // Right Align
    if (width > 0) {
        while (padding-- > 0) MH_Print_Char(' ');
    }

    while (i > 0) MH_Print_Char(buffer[--i]);

    // Left Align
    if (width < 0) {
        while (padding-- > 0) MH_Print_Char(' ');
    }
}

void mh_printf(const char* format, ...) {
    va_list args;
    va_start(args, format);

    while (*format) {
        if (*format == '%') {
            format++;
            
            // Parse flags
            int left_align = 0;
            if (*format == '-') {
                left_align = 1;
                format++;
            }

            // Parse width
            int width = 0;
            while (*format >= '0' && *format <= '9') {
                width = width * 10 + (*format - '0');
                format++;
            }
            if (left_align) width = -width;

            switch (*format) {
                case 'd':
                    mh_print_int(va_arg(args, int), width);
                    break;
                case 'u':
                    mh_print_uint(va_arg(args, unsigned int), width);
                    break;
                case 'x':
                case 'X':
                    mh_print_hex(va_arg(args, unsigned int), width);
                    break;
                case 's': {
                    const char* str = va_arg(args, const char*);
                    int len = 0;
                    const char* s = str;
                    while(*s++) len++;
                    
                    int padding = (width > 0) ? (width - len) : ((-width) - len);
                    if (padding < 0) padding = 0;

                    if (width > 0) while (padding-- > 0) MH_Print_Char(' ');
                    
                    s = str;
                    while (*s) MH_Print_Char(*s++);

                    if (width < 0) while (padding-- > 0) MH_Print_Char(' ');
                    break;
                }
                case 'c':
                    MH_Print_Char((char)va_arg(args, int));
                    break;
                default:
                    MH_Print_Char('%');
                    MH_Print_Char(*format);
                    break;
            }
        } else {
            MH_Print_Char(*format);
        }
        format++;
    }

    va_end(args);
}
