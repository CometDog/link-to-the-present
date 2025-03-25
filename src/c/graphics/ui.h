#pragma once

#include <pebble.h>
#include "../pebble-gbc-graphics/pebble-gbc-graphics.h"

/**
 * @file text.h
 * 
 * Draw text onto either the background or window layers
 */

#define SOLID_TILE_00 0        // A solid tile using palette color 0
#define SOLID_TILE_01 1        // A solid tile using palette color 1
#define SOLID_TILE_10 2        // A solid tile using palette color 2
#define SOLID_TILE_11 3        // A solid tile using palette color 3

// The offsets for every UI tile
#define RUPEE_TILE 4
#define KEY_TILE 5
#define BOMB_TILE 6
#define ITEM_BOX_TOP_LEFT_TILE 7
#define ITEM_BOX_TOP_RIGHT_TILE 8
#define ITEM_BOX_MIDDLE_TILE 9
#define ITEM_BOX_BOTTOM_LEFT_TILE 10
#define ITEM_BOX_BOTTOM_RIGHT_TILE 11
#define CANDLE_TOP_TILE 12
#define CANDLE_BOTTOM_TILE 13
#define SWORD_TOP_TILE 14
#define SWORD_BOTTOM_TILE 15
#define FILLED_HEART_TILE 16
#define HALF_HEART_TILE 17
#define EMPTY_HEART_TILE 18
#define HYPHEN_TILE 19
#define L_TILE 20
#define I_TILE 21
#define F_TILE 22
#define E_TILE 23
#define B_TILE 24
#define A_TILE 25
#define X_TILE 26
#define NUMBER_TILES_OFFSET 27

#define ITEM_BOX_PALETTE 1     // The palette for the item box, bottom half of the candle, and white text
#define CANDLE_TOP_PALETTE 2   // The palette for the top half of the candle
#define SWORD_TOP_PALETTE 3    // The palette for the top half of the sword
#define SWORD_BOTTOM_PALETTE 4 // The palette for the bottom half of the sword
#define BOMB_PALETTE 5         // The palette for the bomb
#define MISC_PALETTE 6         // The palette for the rupee, key, heart, and red text

/**
 * Clears the top rows and initializes the UI  
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
void ui_init(GBC_Graphics *graphics);

/**
 * Re-draws UI elements that related to the current date  
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param time The time to render the date from
 */
void update_ui_date(GBC_Graphics *graphics, struct tm *time);

/**
 * Re-draws UI elements that related to the current battery state  
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param battery The battery status to render from
 */
void update_ui_battery(GBC_Graphics *graphics, BatteryChargeState battery);

/**
 * Re-draws UI elements that related to the current connection  
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param is_connected Whether the watch has a bluetooth connection to a phone
 */
void update_ui_connection(GBC_Graphics *graphics, bool is_connected);