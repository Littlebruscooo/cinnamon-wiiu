// Cinnamon Wii U, stage 2b: GameMaker data file loader (no game code yet).
// Looks for data.win on the SD card and lists the chunks in its FORM container.
// Press HOME to exit.
#include <coreinit/foreground.h>
#include <coreinit/memdefaultheap.h>
#include <coreinit/screen.h>
#include "data_win.h"
#include <proc_ui/procui.h>
#include <vpad/input.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define DATA_WIN_PATH "fs:/vol/external01/cinnamon/data.win"
#define MAX_TAGS 64
#define LOG_PATH "fs:/vol/external01/cinnamon/runner.log"

// Appends a line to the SD card log so we can see how far startup gets on hardware.
static void logStep(const char* text) {
    FILE* f = fopen(LOG_PATH, "a");
    if (f) {
        fprintf(f, "%s\n", text);
        fclose(f);
    }
}

static void SaveCallback(void) {
    OSSavesDone_ReadyToRelease();
}

// GameMaker data.win stores its sizes little-endian.
static uint32_t le32(const uint8_t* p) {
    return (uint32_t) p[0] | ((uint32_t) p[1] << 8) | ((uint32_t) p[2] << 16) | ((uint32_t) p[3] << 24);
}

typedef struct {
    int found;
    int isForm;
    int parsed;
    uint32_t fileSize;
    uint32_t formSize;
    char tags[MAX_TAGS][5];
    uint32_t tagSizes[MAX_TAGS];
    int tagCount;
    char error[96];
} LoadResult;

// Reads the FORM header and walks the chunk list without loading the whole file.
static void loadDataWin(LoadResult* out) {
    memset(out, 0, sizeof(*out));
    FILE* f = fopen(DATA_WIN_PATH, "rb");
    if (!f) {
        snprintf(out->error, sizeof(out->error), "not found: %s", DATA_WIN_PATH);
        return;
    }
    out->found = 1;

    fseek(f, 0, SEEK_END);
    out->fileSize = (uint32_t) ftell(f);
    fseek(f, 0, SEEK_SET);

    uint8_t header[8];
    if (fread(header, 1, 8, f) != 8) {
        snprintf(out->error, sizeof(out->error), "file too short");
        fclose(f);
        return;
    }
    if (memcmp(header, "FORM", 4) != 0) {
        snprintf(out->error, sizeof(out->error), "not a FORM (GameMaker) file");
        fclose(f);
        return;
    }
    out->isForm = 1;
    out->formSize = le32(header + 4);

    uint32_t pos = 8;
    uint32_t end = 8 + out->formSize;
    if (end > out->fileSize) end = out->fileSize;

    while (pos + 8 <= end && out->tagCount < MAX_TAGS) {
        uint8_t chunk[8];
        fseek(f, (long) pos, SEEK_SET);
        if (fread(chunk, 1, 8, f) != 8) break;
        memcpy(out->tags[out->tagCount], chunk, 4);
        out->tags[out->tagCount][4] = '\0';
        out->tagSizes[out->tagCount] = le32(chunk + 4);
        out->tagCount++;
        pos += 8 + out->tagSizes[out->tagCount - 1];
    }

    fclose(f);
}

// Parsed game data, kept for the drawing and game code that comes next.
static DataWin* gGame = NULL;

// Parses the whole data.win with the upstream Cinnamon parser.
static int parseGame(void) {
    DataWinParserOptions options;
    memset(&options, 0, sizeof(options));
    options.loadType = DATAWINLOADTYPE_LOAD_IN_MEMORY_AHEAD_OF_TIME;
    gGame = DataWin_parse(DATA_WIN_PATH, options);
    return gGame != NULL;
}

static void putLine(OSScreenID screen, uint32_t row, const char* text) {
    OSScreenPutFontEx(screen, 0, row, text);
}

static void drawScreen(OSScreenID screen, const LoadResult* r) {
    char line[128];
    OSScreenClearBufferEx(screen, 0x101418FF);

    putLine(screen, 0, "CINNAMON WII U - DATA LOADER");
    putLine(screen, 2, r->found ? "data.win: found" : "data.win: missing");

    if (r->error[0]) {
        putLine(screen, 3, r->error);
    }
    if (gGame) {
        snprintf(line, sizeof(line), "GameMaker %u.%u.%u.%u",
                 (unsigned) gGame->gen8.major, (unsigned) gGame->gen8.minor,
                 (unsigned) gGame->gen8.release, (unsigned) gGame->gen8.build);
        putLine(screen, 4, line);
        snprintf(line, sizeof(line), "rooms %u  objects %u  sprites %u",
                 (unsigned) gGame->room.count, (unsigned) gGame->objt.count, (unsigned) gGame->sprt.count);
        putLine(screen, 17, line);
        snprintf(line, sizeof(line), "textures %u  audio %u",
                 (unsigned) gGame->txtr.count, (unsigned) gGame->audo.count);
        putLine(screen, 18, line);
    }
    if (r->isForm) {
        snprintf(line, sizeof(line), "size: %u bytes  FORM: %u", (unsigned) r->fileSize, (unsigned) r->formSize);
        putLine(screen, 3, line);
        putLine(screen, 5, "chunks:");
        for (int i = 0; i < r->tagCount && i < 10; i++) {
            snprintf(line, sizeof(line), "  %s  %u bytes", r->tags[i], (unsigned) r->tagSizes[i]);
            putLine(screen, 6 + i, line);
        }
    }
    putLine(screen, 19, r->parsed ? "parser: OK" : "parser: not loaded");
    putLine(screen, 21, "Press HOME to exit.");
    OSScreenFlipBuffersEx(screen);
}

int main(int argc, char **argv) {
    (void) argc;
    (void) argv;

    logStep("main: start");
    ProcUIInit(&SaveCallback);
    logStep("main: ProcUI ok");
    OSScreenInit();
    logStep("main: OSScreen ok");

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
    logStep("main: screens ok");

    // Show a loading message before the slow part, so a long load is visible.
    for (int s = 0; s < 2; s++) {
        OSScreenClearBufferEx(screens[s], 0x101418FF);
        putLine(screens[s], 10, "Loading data.win...");
        OSScreenFlipBuffersEx(screens[s]);
    }

    LoadResult result;
    logStep("main: loading data.win");
    loadDataWin(&result);
    logStep("main: data.win read");
    int parsed = result.isForm ? parseGame() : 0;
    result.parsed = parsed;
    logStep(parsed ? "main: parse ok" : "main: parse not ok");

    logStep("main: entering loop");
    while (1) {
        ProcUIStatus procStatus = ProcUIProcessMessages(FALSE);
        if (procStatus == PROCUI_STATUS_EXITING) {
            break;
        }
        for (int s = 0; s < 2; s++) {
            drawScreen(screens[s], &result);
        }
    }

    ProcUIShutdown();
    return 0;
}
