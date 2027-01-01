// Cinnamon Wii U, stage 2: first runnable app.
// Shows a square on the TV and the GamePad, moved with the controller.
// Press HOME to exit. No GameMaker code yet.
#include <coreinit/memdefaultheap.h>
#include <coreinit/foreground.h>
#include <coreinit/screen.h>
#include <proc_ui/procui.h>
#include <vpad/input.h>
#include <stdint.h>

static void SaveCallback(void) {
    OSSavesDone_ReadyToRelease();
}

static void fillRect(OSScreenID screen, int32_t x, int32_t y, int32_t w, int32_t h, uint32_t colour) {
    for (int32_t j = 0; j < h; j++) {
        for (int32_t i = 0; i < w; i++) {
            OSScreenPutPixelEx(screen, (uint32_t) (x + i), (uint32_t) (y + j), colour);
        }
    }
}

int main(int argc, char **argv) {
    (void) argc;
    (void) argv;

    ProcUIInit(&SaveCallback);
    OSScreenInit();

    OSScreenID screens[2] = { SCREEN_TV, SCREEN_DRC };
    for (int s = 0; s < 2; s++) {
        uint32_t size = OSScreenGetBufferSizeEx(screens[s]);
        void *buffer = MEMAllocFromDefaultHeapEx(size, 0x100);
        if (!buffer) {
            return 1;
        }
        OSScreenSetBufferEx(screens[s], buffer);
        OSScreenEnableEx(screens[s], TRUE);
    }

    int32_t x = 200;
    int32_t y = 150;
    VPADStatus status;
    VPADReadError error;

    while (1) {
        ProcUIStatus procStatus = ProcUIProcessMessages(FALSE);
        if (procStatus == PROCUI_STATUS_EXITING) {
            break;
        }

        VPADRead(VPAD_CHAN_0, &status, 1, &error);
        if (error == VPAD_READ_SUCCESS) {
            if (status.hold & VPAD_BUTTON_LEFT)  x -= 4;
            if (status.hold & VPAD_BUTTON_RIGHT) x += 4;
            if (status.hold & VPAD_BUTTON_UP)    y -= 4;
            if (status.hold & VPAD_BUTTON_DOWN)  y += 4;
            if (x < 0) x = 0;
            if (y < 0) y = 0;
        }

        for (int s = 0; s < 2; s++) {
            OSScreenClearBufferEx(screens[s], 0x1A1C20FF);
            fillRect(screens[s], x, y, 60, 60, 0xFFD23FFF);
            OSScreenFlipBuffersEx(screens[s]);
        }
    }

    ProcUIShutdown();
    return 0;
}
