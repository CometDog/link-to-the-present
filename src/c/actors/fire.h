#pragma once

#include <pebble.h>
#include "../pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file items.h
 * 
 * Handles the game logic of the fire sprites
 */

#define NUMBER_OF_FIRES 9                                   // The number of fire sprites to render at once

#define FIRE_OAM_OFFSET 2                                   // The OAM offset for the sprites
#define FIRE_SPRITE 12                                      // The tilesheet offset for the fire sprite
#define FIRE_PALETTE 1                                      // The sprite palette number for the fire sprites

#define FIRE_START_X GBC_SPRITE_OFFSET_X + GBC_TILE_WIDTH   // The fire's initial X position
#define FIRE_X_INCREMENT GBC_TILE_WIDTH * 2                 // How far the fire moves in one cycle


/**
 * The different types of sprites
 */
typedef enum {
    SPR_NONE,          // An empty sprite
    SPR_FIRE,          // The Fire sprite
} SpriteTypes;

/**
 * Sets up the fire sprites
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void fires_init(GBC_Graphics *graphics);

/**
 * Steps the fire sprites, moving, hiding, generating new
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void fires_step(GBC_Graphics *graphics);

/**
 * Get whether the fire sprites are in the middle of an animation cycle
 * 
 * @return Whether the fire sprites are in an animation cycle
 */
bool is_fire_animating();