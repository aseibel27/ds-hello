#include <stdio.h>
#include <string.h>
#include <nds.h>
#include <fat.h>

#define CONFIG_FILE "fat:/settings.txt"
#define MAX_PATH_LENGTH 256

void waitForStart(void) {
    printf("\nPress START to exit to loader.\n");
    scanKeys();
    while (1) {
        swiWaitForVBlank();
        scanKeys();

        if (keysDown() & KEY_START) {
            break;
        }
    }
}

bool initializeFileSystem(void) {
    printf("Initializing filesystem...\n");

    if (!fatInitDefault()) {
        printf("Filesystem initialization failed!\n");
        waitForStart();
        return false;
    }

    printf("Filesystem initialized!\n\n");

    return true;
}

bool loadConfig(char *rom_path, size_t path_size) {
    // Load config file
    printf("Loading config file...\n");
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        printf("Failed to open config file!\n");
        return false;
    }
    printf("Config file opened successfully.\n");

    // Retrieve ROM path from config file, copy to rom_path if found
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

char *getRomPath(int argc, char **argv) {
    // placeholder for rom_path
    static char rom_path[MAX_PATH_LENGTH];

    // Get ROM path from command-line argument or config file
    if (argc > 1) {
        // make sure ROM path from argv[1] is valid
        if (argv[1] == NULL || strlen(argv[1]) >= sizeof(rom_path)) {
            printf("Provided ROM path is too long!\n");
            return NULL;
        }
        // save rom_path
        strcpy(rom_path, argv[1]);
        printf("ROM path received from arguments.\n");
    }
    else {
        // If no ROM path provided, load default from config file
        if (!loadConfig(rom_path, sizeof(rom_path))) {
            printf("Could not load ROM path from settings.txt!\n");
            return NULL;
        }
    }

    // Check whether ROM file can be opened, return null if it can't be opened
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

void loadROM(char *rom_path) {
    printf("\nSelected ROM:\n");
    printf("%s\n", rom_path);

    waitForStart();
}

int main(int argc, char **argv) {
    // Initialize console
    consoleDemoInit();

    // Initialize file system, quit application if it fails
    if (!initializeFileSystem()) {
        return 1;
    }

    // Get and validate ROM path, quit application if it fails
    char *gb_file_path = getRomPath(argc, argv);

    if (gb_file_path == NULL) {
        waitForStart();
        return 1;
    }

    // Load selected ROM
    loadROM(gb_file_path);

    return 0;
}