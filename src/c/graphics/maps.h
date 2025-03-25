#pragma once

#include <pebble.h>
#include "overworld.h"

extern uint8_t OVERWORLD_MAP[OVERWORLD_TILE_WIDTH * OVERWORLD_TILE_HEIGHT];
// Identical to OVERWORLD_MAP but with all possible bush locations filled in
extern uint8_t OVERWORLD_MAP_FILLED[OVERWORLD_TILE_WIDTH * OVERWORLD_TILE_HEIGHT];

// On a 144x168 screen, there is a 7x9 grid of off-screen 16x16 tiles
#define OFFSCREEN_TILE_WIDTH 7
extern uint8_t OFFSCREEN_MAP[OFFSCREEN_TILE_WIDTH * OVERWORLD_TILE_HEIGHT];

// On a 144x168 screen, there is a 2x9 grid of 16x16 tiles relevant to scroll
#define SCROLL_TILE_WIDTH 2
extern uint8_t SCROLL_MAP[SCROLL_TILE_WIDTH * OVERWORLD_TILE_HEIGHT];

// On a 144x168 screen, there is a 3x4 grid of 16x16 tiles for numbers
#define NUMBER_TILE_WIDTH 3
#define NUMBER_TILE_HEIGHT 4
extern uint8_t ONE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t TWO_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t THREE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t FOUR_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t FIVE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t SIX_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t SEVEN_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t EIGHT_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t NINE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];
extern uint8_t ZERO_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT];

/**
 * Generates a new map, modifying a copy of the provided map with the provided time
 * 
 * @param base_map The map to copy and modify
 * @param tile_width The width of the provided map, in 16x16 tiles
 * @param time The time to generate the new map with
 * @return The new map (remember to free() it when done!)
 */
uint8_t *get_time_map(uint8_t *base_map, uint8_t tile_width, struct tm *time);