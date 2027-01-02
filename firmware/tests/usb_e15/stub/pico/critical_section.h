#pragma once
#include "pico.h"
#include "hardware/sync.h"
typedef struct { int n; } critical_section_t;
static inline void critical_section_init(critical_section_t *c) { c->n = 0; }
static inline void critical_section_deinit(critical_section_t *c) { (void)c; }
static inline void critical_section_enter_blocking(critical_section_t *c) { assert(!c->n); c->n++; }
static inline void critical_section_exit(critical_section_t *c) { c->n--; }
