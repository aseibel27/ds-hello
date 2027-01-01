#include <stdio.h>
#include <nds.h>

#include "emu.h"
#include "ui.h"
#include "filesystem.h"
#include "cart.h"

int emu_run(int argc, char **argv)
{
    // Initialize console
    consoleDemoInit();

    // Initialize filesystem
    if (!initializeFileSystem()) {
        return 1;
    }

    // Get and validate ROM path
    char *gb_file_path = getRomPath(argc, argv);

    if (gb_file_path == NULL) {
        waitForStart();
        return 1;
    }

    // Load selected ROM
    loadROM(gb_file_path);

    // Wait for user input
    waitForStart();

    return 0;
}