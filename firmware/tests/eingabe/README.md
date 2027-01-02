# Host tests for keyboard, mouse and link

Run `./run.sh` on Linux with GCC, Make and CMake 3.18+. No RP2040 is needed.

The framework (`CMakeLists.txt`, `runner.c`, `test.h`, `mocks/`) comes from hrvach/deskhop#396. It compiles the firmware
sources directly and replaces only the hardware. Each `TEST(name)` runs in its own process.

- `test_kec.c`: shortcuts, bootloader keys, split keyboards, standby
- `test_link.c`: damaged packets, older firmware on the other side
- `test_wiederholung.c`: repeated key state with packet loss, switching, locking, unplugging
- `test_info.c`: status text (Right Ctrl + I)
- `test_stau.c`: mouse backlog when the computer stops polling
- `test_web.c`: fields read by the web configuration; `../webseite/run.sh` shows them to the real page in Chromium

The tests model one side at a time. They do not cover USB timing or two cores running in parallel.
