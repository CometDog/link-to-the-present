#pragma once

#include <pebble.h>
#include "../pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file player.h
 * 
 * Handles the game logic of the player
 */

#define PLAYER_START_X GBC_SPRITE_OFFSET_X    // The starting x position for the player
#define PLAYER_Y 88 + GBC_SPRITE_OFFSET_Y     // The permanent y position for the player

#define PLAYER_BASE_SPRITE 0
#define PLAYER_WALK_SPRITE 4
#define PLAYER_ACTION_SPRITE 6
#define PLAYER_SPRITE_PALETTE 0               // The sprite palette number for the player sprites

/**
 * The state of the player
 */
typedef enum {
    PS_STANDING_LEFT,           // The player is on the left and not moving (default)
    PS_WALKING_RIGHT,           // The player is moving towards the right
    PS_STANDING_RIGHT,          // The player is on the right and not moving (awaiting scroll)
    PS_SCROLLING_LEFT,          // The player is being moved to the left by screen scroll
    PS_SCROLLING_IN_PLACE       // The player is on the left but animating while scroll finishes
} PlayerState;

/**
 * Sets up the player
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void player_init(GBC_Graphics *graphics);

/**
 * Steps through the player's game logic
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void player_step(GBC_Graphics *graphics);

/**
 * Get the player's current PlayerState
 * 
 * @return The current PlayerState
 */
PlayerState get_player_state();

/**
 * Starts the player's rightward walk cycle
 */
void player_walk();

/**
 * Check if the player is currently playing the walking animation
 *
 * @return Whether or not the player is playing the walking animation
 */
bool is_player_walking();