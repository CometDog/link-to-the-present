#pragma once

#include <pebble.h>
#include "../pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file clouds.h
 * 
 * Handles drawing overworld tiles onto the background layer
 */

#define OVERWORLD_BLANK_TILE 3 // The tile of blank space, in the base tilesheet
#define OVERWORLD_PALETTE 0    // The palette of the tiles

// On a 144x168 screen, the Overworld is a 9x9 grid of 16x16 tiles
#define OVERWORLD_TILE_HEIGHT 9
#define OVERWORLD_TILE_WIDTH OVERWORLD_TILE_HEIGHT

/**
 * Available tiles to be drawn
 */
typedef enum {
    WALL = 0,                   // A base, full wall tile
    BLANK = 3,                  // A blank space, in the base tilesheet
    WALL_TOP_LEFT = 4,          // The top-left corner wall tile
    WALL_BOTTOM_LEFT = 8,       // The bottom-left corner wall tile
    WALL_TOP_RIGHT = 12,        // The top-right corner wall tile
    WALL_BOTTOM_RIGHT = 16,     // The bottom-right corner wall tile
    BUSH = 20                   // A bush
} OverworldTile;

/**
 * Draws a map of 16x16 overworld tiles, starting at the given location
 * 
 * @param graphics             The GBC_Graphics object for rendering
 * @param base_map             The map to draw
 * @param tile_width           The map's count of horizontal 16x16 tiles
 * @param x_pos                The x offset in 8x8 tiles to start drawing the map at
 * @param y_pos                The y offset in 8x8 tiles to start drawing the map at
 * @param overworld_vram_start The VRAM offset for the Overworld tiles
 * @param tile_attrs The attributes for the tiles to use
 */
void draw_map(GBC_Graphics *graphics, uint8_t *map, uint8_t tile_width, uint8_t x_pos, uint8_t y_pos, uint8_t overworld_vram_start);

/**
 * Draws a 16x16 overworld tile at the given location
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param tile The tile to draw
 * @param x_pos The x position of the tile in 8x8 tiles
 * @param y_pos The y position of the tile in 8x8 tiles
 * @param overworld_vram_start The vram offset of the overworld tilesheet
 * @param tile_attrs The attributes for the tile to use
 */
void draw_tile(GBC_Graphics *graphics, OverworldTile tile, uint8_t x_pos, uint8_t y_pos, uint8_t overworld_vram_start);