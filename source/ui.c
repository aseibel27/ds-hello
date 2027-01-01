#include <stdio.h>
#include <nds.h>

#include "ui.h"

void waitForStart(void)
{
    printf("\nPress START to exit to loader.\n");

    // Initialize key state
    scanKeys();

    while (1) {
        swiWaitForVBlank();
        scanKeys();

        if (keysDown() & KEY_START) {
            break;
        }
    }
}