#include <coreinit/debug.h>

// Smoke test: proves the devkitPPC + wut toolchain builds an RPX and that
// wuhbtool packages it into a .wuhb. Not a Cinnamon runner.
int main(int argc, char** argv) {
    (void) argc;
    (void) argv;
    OSReport("Cinnamon Wii U smoke test\n");
    return 0;
}
