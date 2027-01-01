#include <stdio.h>
#include <string.h>
#include <nds.h>
#include <fat.h>

#include "filesystem.h"
#include "ui.h"

#define CONFIG_FILE "fat:/settings.txt"
#define MAX_PATH_LENGTH 256

bool initializeFileSystem(void)
{
    printf("Initializing filesystem...\n");

    if (!fatInitDefault()) {
        printf("Filesystem initialization failed!\n");
        waitForStart();
        return false;
    }

    printf("Filesystem initialized!\n\n");

    return true;
}

bool loadConfig(char *rom_path, size_t path_size)
{
    printf("Loading config file...\n");

    FILE *file = fopen(CONFIG_FILE, "r");

    if (file == NULL) {
        printf("Failed to open config file!\n");
        return false;
    }

    printf("Config file opened successfully.\n");

    char line[256];

    while (fgets(line, sizeof(line), file)) {

        line[strcspn(line, "\r\n")] = '\0';

        if (strncmp(line, "rom_path=", 9) == 0) {

            char *value = line + 9;

            if (strlen(value) >= path_size) {
                printf("ROM path is too long!\n");
                fclose(file);
                return false;
            }

            strcpy(rom_path, value);

            printf("ROM path loaded:\n%s\n\n", rom_path);

            fclose(file);
            return true;
        }
    }

    printf("Could not find rom_path setting.\n");

    fclose(file);

    return false;
}

char *getRomPath(int argc, char **argv)
{
    static char rom_path[MAX_PATH_LENGTH];

    // Get ROM path from command-line argument or config file
    if (argc > 1) {

        if (argv[1] == NULL || strlen(argv[1]) >= sizeof(rom_path)) {
            printf("Provided ROM path is too long!\n");
            return NULL;
        }

        strcpy(rom_path, argv[1]);

        printf("ROM path received from arguments.\n");
    }
    else {

        if (!loadConfig(rom_path, sizeof(rom_path))) {
            printf("Could not load ROM path from settings.txt!\n");
            return NULL;
        }
    }

    // Check whether ROM file can be opened
    printf("Checking ROM file...\n");

    FILE *rom = fopen(rom_path, "rb");

    if (rom == NULL) {
        printf("Could not open ROM:\n%s\n", rom_path);
        return NULL;
    }

    fclose(rom);

    printf("ROM file found successfully.\n");

    return rom_path;
}