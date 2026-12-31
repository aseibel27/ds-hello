#include <stdio.h>
#include <string.h>
#include <nds.h>
#include <fat.h>

#define CONFIG_FILE "fat:/settings.txt"
#define MAX_PATH_LENGTH 256

bool loadConfig(char *rom_path, size_t path_size)
{
    FILE *file = fopen(CONFIG_FILE, "r");

    if (file == NULL) {
        return false;
    }

    char line[256];

    while (fgets(line, sizeof(line), file)) {

        // Remove newline characters
        line[strcspn(line, "\r\n")] = '\0';

        // Find rom_path setting
        if (strncmp(line, "rom_path=", 9) == 0) {

            char *value = line + 9;

            if (strlen(value) >= path_size) {
                fclose(file);
                return false;
            }

            strcpy(rom_path, value);

            fclose(file);
            return true;
        }
    }

    fclose(file);
    return false;
}

int main(int argc, char **argv)
{
    consoleDemoInit();

    // Initialize filesystem
    printf("Initializing filesystem...\n");

    if (!fatInitDefault()) {
        printf("Filesystem initialization failed!\n");

        while (1) {
            swiWaitForVBlank();
        }
    }

    printf("Filesystem initialized!\n\n");

    char gb_file_path[MAX_PATH_LENGTH] = {0};

    // Get ROM path
    if (argc > 1) {
        // ROM selected through DS Pico menu
        snprintf(gb_file_path, sizeof(gb_file_path), "%s", argv[1]);
    }
    else {
        // No argument: load from settings.txt
        if (!loadConfig(gb_file_path, sizeof(gb_file_path))) {
            printf("Could not load settings.txt!\n");
            printf("Check rom_path setting.\n");

            while (1) {
                swiWaitForVBlank();
            }
        }
    }

    // Check whether ROM exists
    FILE *rom = fopen(gb_file_path, "rb");

    if (rom == NULL) {
        printf("Could not open ROM:\n%s\n", gb_file_path);

        while (1) {
            swiWaitForVBlank();
        }
    }

    fclose(rom);

    // Display selected ROM
    printf("Selected ROM:\n");
    printf("%s\n", gb_file_path);

    printf("\nPress START to exit to loader.\n");

    while (1)
    {
        swiWaitForVBlank();
        scanKeys();

        if (keysDown() & KEY_START)
            break;
    }

    return 0;
}
