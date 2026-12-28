#pragma once
#include "pico.h"
#define USBCTRL_IRQ 5
void irq_add_shared_handler(uint, void (*)(void), uint8_t); void irq_remove_handler(uint, void (*)(void)); void irq_set_enabled(uint, bool);
