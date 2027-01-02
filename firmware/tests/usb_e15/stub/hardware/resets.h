#pragma once
#include "pico.h"
#define RESETS_RESET_USBCTRL_BITS 1
#define resets_hw (&(struct { uint32_t reset_done; }){0}) /* Kaltstart */
static inline void reset_block(uint32_t b) { (void)b; }
static inline void unreset_block_wait(uint32_t b) { (void)b; }
