#pragma once
#include "pico.h"
#include "hardware/regs/addressmap.h"
typedef volatile uint32_t io_rw_32; typedef const volatile uint32_t io_ro_32; typedef volatile uint32_t io_wo_32;
typedef volatile uint16_t io_rw_16; typedef volatile uint8_t io_rw_8;
#define _REG_(x)
#define check_hw_layout(...)
#define check_hw_size(...)
#define hw_set_alias(p) ((__typeof__(p))((uintptr_t)(p) + 0x2000))
#define hw_clear_alias(p) ((__typeof__(p))((uintptr_t)(p) + 0x3000))
#define hw_set_alias_untyped(p) ((void *)((uintptr_t)(p) + 0x2000))
#define hw_clear_alias_untyped(p) ((void *)((uintptr_t)(p) + 0x3000))
#define hw_xor_alias_untyped(p) ((void *)((uintptr_t)(p) + 0x1000))
