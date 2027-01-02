#include "test.h"
/* Der PC holt 300 ms lang nichts ab, die Maus meldet jede Millisekunde. Danach dürfen nur wenige alte Meldungen nachlaufen,
   Klicks müssen ankommen (hrvach/deskhop b3a6f20). Relative Bewegungen werden nie verworfen, sonst fehlt Weg. */
static void stau(uint8_t os, bool klick) {
    start_device(); mount_hid(1, 0, HID_ITF_PROTOCOL_MOUSE);
    global_state.active_output = global_state.board_role = 0;
    global_state.config.output[0].os = os;
    io.busy[ITF_NUM_HID] = io.busy[ITF_NUM_HID_REL_M] = true;
    for (int i = 0; i < 300; i++) { mouse_input(klick && i >= 100 && i < 110, 1); mouse_tick(); mouse_tick(); }
    io.busy[ITF_NUM_HID] = io.busy[ITF_NUM_HID_REL_M] = false; io.nmice = 0;
    for (int i = 0; i < 600; i++) mouse_tick();
}
static unsigned wechsel(void) { unsigned n = 0; uint8_t b = 0; for (unsigned i = 0; i < io.nmice; i++) { n += io.mice[i].buttons != b; b = io.mice[i].buttons; } return n; }
TEST(stau_abgebaut) { stau(WINDOWS, false); CHECK(io.nmice <= 40); CHECK(io.mice[io.nmice - 1].x == global_state.pointer_x); }
TEST(stau_klick_bleibt) { stau(WINDOWS, true); CHECK(io.nmice < 60 && wechsel() == 2); }
TEST(stau_relativ_vollstaendig) { stau(ANDROID, false); int weg = 0; for (unsigned i = 0; i < io.nmice; i++) weg += io.mice[i].x; CHECK(io.nmice == 300 && weg == 300); }
