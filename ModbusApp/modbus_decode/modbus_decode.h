#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DisplayUI16,
    DisplaySI16,
    DisplayUI32,
    DisplaySI32,
    DisplayFloat,
    DisplayHex16,
    DisplayHex32,
} DisplayMode;

typedef enum {
    NumberBaseDecimal,
    NumberBaseHex
} NumberBase;

typedef struct {
    DisplayMode mode;
    NumberBase base;
    bool swap_words;
} DecodeConfig;

void modbus_decode(
    uint16_t reg_hi,
    uint16_t reg_lo,
    const DecodeConfig* cfg,
    char* out,
    uint32_t out_len
);
