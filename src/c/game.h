#pragma once

#include <pebble.h>
#include "pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file game.h
 * 
 * Controls the gameplay loop, the GBC_Graphics object, and all of the other classes
 */

/**
 * Create a new game
 * 
 * @param window The window that the graphics should render into
 */
void game_init(Window *window);

/**
 * Destroy a game session
 */
void game_deinit();