#pragma once

#include <pebble.h>
#include "pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file util.h
 * 
 * Provides speed-related constants and tilesheets
 */

#if defined(PBL_PLATFORM_APLITE)
// Aplite runs incredibly slow and needs shorter cycles
#define FRAME_DURATION 2
#define CYCLE_LENGTH 4
#define BACKGROUND_X_SPEED 5
#define PLAYER_X_SPEED 3
#elif defined(PBL_PLATFORM_BASALT) || defined(PBL_PLATFORM_CHALK)
// Basalt runs a bit slow
// Chalk is assumedly similar to Basalt but untested
#define FRAME_DURATION 2
#define CYCLE_LENGTH 8
#define BACKGROUND_X_SPEED 3
#define PLAYER_X_SPEED 2
#elif defined(PBL_PLATFORM_EMERY)
// The physical Pebble Time 2 runs faster than the emulator
#define FRAME_DURATION 42 // target ~24 fps
#define CYCLE_LENGTH 8
#define BACKGROUND_X_SPEED 3
#define PLAYER_X_SPEED 2
#else
// Diorite doesn't need to brute force speed and in fact needs to slow down a little
#define FRAME_DURATION 10    // Attempted duration of a frame, in ~milliseconds (min 2)
#define CYCLE_LENGTH 14      // How many frames are in frame-based cycles (sprite animatons)
#define BACKGROUND_X_SPEED 2 // The background scroll's horizontal speed
#define PLAYER_X_SPEED 1     // The player's horizontal speed
#endif

/** 
 * Loads the tilesheets for this project into VRAM
 * @note This will log to info how many tiles were loaded
 * 
 * @param graphics A pointer to the GBC_Graphics object to load into
 */
void load_tilesheets(GBC_Graphics *graphics);