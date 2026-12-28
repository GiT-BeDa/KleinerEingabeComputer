#pragma once
#include "pico.h"
#define RESETS_RESET_USBCTRL_BITS 1
static inline void reset_block(uint32_t b) { (void)b; }
static inline void unreset_block_wait(uint32_t b) { (void)b; }
