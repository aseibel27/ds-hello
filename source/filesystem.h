#pragma once

#include <stdbool.h>
#include <stddef.h>

bool initializeFileSystem(void);
bool loadConfig(char *rom_path, size_t path_size);
char *getRomPath(int argc, char **argv);
