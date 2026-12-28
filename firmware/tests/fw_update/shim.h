/* Ersatz für die SDK-Teile, die fw_update.c auf dem PC braucht. Flash liegt per mmap an der echten Adresse. */
#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#define FLASH_PAGE_SIZE 256u
#define FLASH_SECTOR_SIZE 4096u
#define XIP_BASE 0x10000000u
#define PICO_DEFAULT_LED_PIN 25
#define PICO_UNIQUE_BOARD_ID_SIZE_BYTES 8
typedef unsigned int uint;
typedef struct { int n; } spin_lock_t;
typedef struct { spin_lock_t *spin_lock; } lock_core_t;
typedef struct { bool held; } critical_section_t;
void critical_section_init(critical_section_t *);
void critical_section_enter_blocking(critical_section_t *);
void critical_section_exit(critical_section_t *);
void multicore_lockout_start_blocking(void);
void multicore_lockout_end_blocking(void);
uint32_t save_and_disable_interrupts(void);
void restore_interrupts(uint32_t);
void watchdog_update(void);
void flash_range_erase(uint32_t, size_t);
void flash_range_program(uint32_t, const uint8_t *, size_t);
void reset_usb_boot(uint32_t, uint32_t);
uint64_t time_us_64(void);
static inline uint32_t time_us_32(void) { return (uint32_t)time_us_64(); }
