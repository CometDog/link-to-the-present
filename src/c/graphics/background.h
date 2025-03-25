#pragma once

#include <pebble.h>
#include "../pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file backgound.h
 * 
 * Handles the rendering and motion of the background layer
 */

/**
 * Generates a background with new clouds, trees, cars
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void background_init(GBC_Graphics *graphics);

/**
 * Increments the background's scrolling, once
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void bg_scroll_step(GBC_Graphics *graphics);

/**
 * Get whether the background is in the middle of a scroll cycle
 * 
 * @return Whether the background is in a scroll cycle
 */
bool is_bg_scrolling();