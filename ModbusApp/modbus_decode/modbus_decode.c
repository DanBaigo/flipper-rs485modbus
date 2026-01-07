#include "modbus_decode.h"
#include <stdio.h>
#include <string.h>

void modbus_decode(
    uint16_t reg_hi,
    uint16_t reg_lo,
    const DecodeConfig* cfg,
    char* out,
    uint32_t out_len
) {
    uint32_t raw;

    if(cfg->swap_words) {
        raw = ((uint32_t)reg_lo << 16) | reg_hi;
    } else {
        raw = ((uint32_t)reg_hi << 16) | reg_lo;
    }

    switch(cfg->mode) {

    case DisplayUI16:
        snprintf(out, out_len, "%u", reg_hi);
        break;

    case DisplaySI16:
        snprintf(out, out_len, "%d", (int16_t)reg_hi);
        break;

    case DisplayUI32:
        snprintf(out, out_len, "%lu", (unsigned long)raw);
        break;

    case DisplaySI32:
        snprintf(out, out_len, "%ld", (int32_t)raw);
        break;

    case DisplayFloat: {
        float f;
        memcpy(&f, &raw, sizeof(float));
        snprintf(out, out_len, "%.6g", (double)f);
        break;
    }

    case DisplayHex16:
        snprintf(out, out_len, "0x%04X", reg_hi);
        break;

    case DisplayHex32:
        snprintf(out, out_len, "0x%08lX", (unsigned long)raw);
        break;
    }
}

