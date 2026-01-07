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

    case DisplayU16:
        cfg->base == NumberBaseHex
            ? snprintf(out, out_len, "0x%04X", reg_hi)
            : snprintf(out, out_len, "%u", reg_hi);
        break;

    case DisplayI16:
        cfg->base == NumberBaseHex
            ? snprintf(out, out_len, "0x%04X", reg_hi)
            : snprintf(out, out_len, "%d", (int16_t)reg_hi);
        break;

    case DisplayU32:
        cfg->base == NumberBaseHex
            ? snprintf(out, out_len, "0x%08lX", raw)
            : snprintf(out, out_len, "%lu", raw);
        break;

    case DisplayI32:
        cfg->base == NumberBaseHex
            ? snprintf(out, out_len, "0x%08lX", raw)
            : snprintf(out, out_len, "%ld", (int32_t)raw);
        break;

    case DisplayFloat: {
        float f;
        memcpy(&f, &raw, sizeof(float));
        snprintf(out, out_len, "%.6g", (double)f);
        break;
    }
    }
}
