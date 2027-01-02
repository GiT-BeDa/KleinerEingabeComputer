/* Ersatz für das Pico SDK: Register liegen per mmap an ihren echten Adressen, Zeit und Interrupts stellt der Test. */
#pragma once
#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#define PICO_RP2040 1 /* sonst lässt TinyUSB ab 0.22 den E15-Schutz weg */
typedef unsigned int uint;
#define __unused __attribute__((unused))
#define __not_in_flash_func(f) f
#define __no_inline_not_in_flash_func(f) f
#define __not_in_flash(group)
#define busy_wait_us(n) ((void)(n))
#define __force_inline inline __attribute__((always_inline))
#define _u(x) x##u
#define static_assert_(...)
#define hard_assert assert
#define remove_volatile_cast(t, x) ((t)(uintptr_t)(x))
#define pico_info(...) ((void)0)
#define pico_trace(...) ((void)0)
_Noreturn void panic(const char *, ...);
uint32_t time_us_32(void);
static inline void busy_wait_at_least_cycles(uint32_t n) { (void)n; }
static inline uint8_t rp2040_chip_version(void) { return 2; }
