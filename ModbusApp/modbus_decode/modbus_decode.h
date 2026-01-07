#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef enum {
    DisplayU16,
    DisplayI16,
    DisplayU32,
    DisplayI32,
    DisplayFloat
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
