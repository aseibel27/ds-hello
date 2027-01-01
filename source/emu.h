#pragma once

#include "util.h"

int emu_run(int argc, char **argv);
void cart_run(char* rom_path);
void emu_exit();
void emu_speed_up();
void emu_speed_down();
void emu_quit_game();
