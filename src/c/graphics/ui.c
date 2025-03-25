#include "ui.h"
#include "../util.h"

extern uint8_t base_vram_offset; // Need to grab the offset of the base/UI tilesheet

/**
 * Initializes the background palettes for the UI
 */
static void setup_ui_palettes(GBC_Graphics *graphics) {
#if defined(PBL_COLOR)
    // Background, item box, candle handle, candle body
    GBC_Graphics_set_bg_palette(graphics, ITEM_BOX_PALETTE, GColorBlackARGB8, GColorBlueMoonARGB8, GColorWindsorTanARGB8, GColorWhiteARGB8);
    // Background, flame, candle handle, candle body
    GBC_Graphics_set_bg_palette(graphics, CANDLE_TOP_PALETTE, GColorBlackARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorWhiteARGB8);
    // Background, unused, sword blade, sword handle 2
    GBC_Graphics_set_bg_palette(graphics, SWORD_TOP_PALETTE, GColorBlackARGB8, GColorBlackARGB8, GColorChromeYellowARGB8, GColorGreenARGB8);
    // Background, item box, sword handle 1, sword handle 2
    GBC_Graphics_set_bg_palette(graphics, SWORD_BOTTOM_PALETTE, GColorBlackARGB8, GColorBlueMoonARGB8, GColorWindsorTanARGB8, GColorGreenARGB8);
    // Background, bomb body, bomb highlight surround, bomb highlight
    GBC_Graphics_set_bg_palette(graphics, BOMB_PALETTE, GColorBlackARGB8, GColorBlueMoonARGB8, GColorLightGrayARGB8, GColorWhiteARGB8);
    // Background, filled heart/text, rupee/key, rupee highlight/empty heart
    GBC_Graphics_set_bg_palette(graphics, MISC_PALETTE, GColorBlackARGB8, GColorRedARGB8, GColorWindsorTanARGB8, GColorMelonARGB8);
#else
    GBC_Graphics_set_bg_palette(graphics, ITEM_BOX_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE, GBC_COLOR_WHITE);
    GBC_Graphics_set_bg_palette(graphics, CANDLE_TOP_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE, GBC_COLOR_WHITE);
    GBC_Graphics_set_bg_palette(graphics, SWORD_TOP_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE);
    GBC_Graphics_set_bg_palette(graphics, SWORD_BOTTOM_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_BLACK, GBC_COLOR_WHITE);
    GBC_Graphics_set_bg_palette(graphics, BOMB_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE, GBC_COLOR_BLACK);
    GBC_Graphics_set_bg_palette(graphics, MISC_PALETTE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE, GBC_COLOR_GRAY);
#endif
}

/**
 * Clears the top rows of the background tilemap to prep for the UI
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
static void clear_top_rows(GBC_Graphics *graphics) {
    for (uint8_t y = 0; y < 3; y++) {
        for (uint8_t x = 0; x < GBC_TILEMAP_WIDTH; x++) {
            // Palette doesn't matter; they all start with black
            GBC_Graphics_bg_set_tile_and_attrs(graphics, x, y, SOLID_TILE_00, GBC_Graphics_attr_make(ITEM_BOX_PALETTE, 0, false, false, true));
        }
    }
}

/**
 * Retrieves the tile offset for a given single-digit number
 * 
 * @param number The number to retrieve the offset for
 */
static uint8_t get_number_tile(uint8_t number) {
    // If we accidentally pass a multi-digit number, just use the rightmost digit.
    while (number >= 10) {
        number /= 10;
    }
    return base_vram_offset + NUMBER_TILES_OFFSET + number;
}

void ui_init(GBC_Graphics *graphics) {
    setup_ui_palettes(graphics);
    clear_top_rows(graphics);

    // Grab palettes so we don't repeat ourselves too much in this function
    uint8_t misc_attrs = GBC_Graphics_attr_make(MISC_PALETTE, 0, false, false, true);
    uint8_t item_box_attrs = GBC_Graphics_attr_make(ITEM_BOX_PALETTE, 0, false, false, true);
    // Draw _all_ the items that do not change, once
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 0, 0, base_vram_offset + RUPEE_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 6, 0, base_vram_offset + ITEM_BOX_TOP_LEFT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 7, 0, base_vram_offset + B_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 8, 0, base_vram_offset + ITEM_BOX_TOP_RIGHT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 9, 0, base_vram_offset + ITEM_BOX_TOP_LEFT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 10, 0, base_vram_offset + A_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 11, 0, base_vram_offset + ITEM_BOX_TOP_RIGHT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 12, 0, base_vram_offset + HYPHEN_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 13, 0, base_vram_offset + L_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 14, 0, base_vram_offset + I_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 15, 0, base_vram_offset + F_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 16, 0, base_vram_offset + E_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 17, 0, base_vram_offset + HYPHEN_TILE, misc_attrs);

    GBC_Graphics_bg_set_tile_and_attrs(graphics, 0, 1, base_vram_offset + KEY_TILE, misc_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 1, 1, base_vram_offset + X_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 6, 1, base_vram_offset + ITEM_BOX_MIDDLE_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 7, 1, base_vram_offset + CANDLE_TOP_TILE, GBC_Graphics_attr_make(CANDLE_TOP_PALETTE, 0, false, false, true));
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 8, 1, base_vram_offset + ITEM_BOX_MIDDLE_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 9, 1, base_vram_offset + ITEM_BOX_MIDDLE_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 10, 1, base_vram_offset + SWORD_TOP_TILE, GBC_Graphics_attr_make(SWORD_TOP_PALETTE, 0, false, false, true));
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 11, 1, base_vram_offset + ITEM_BOX_MIDDLE_TILE, item_box_attrs);

    GBC_Graphics_bg_set_tile_and_attrs(graphics, 0, 2, base_vram_offset + BOMB_TILE, GBC_Graphics_attr_make(BOMB_PALETTE, 0, false, false, true));
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 1, 2, base_vram_offset + X_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 6, 2, base_vram_offset + ITEM_BOX_BOTTOM_LEFT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 7, 2, base_vram_offset + CANDLE_BOTTOM_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 8, 2, base_vram_offset + ITEM_BOX_BOTTOM_RIGHT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 9, 2, base_vram_offset + ITEM_BOX_BOTTOM_LEFT_TILE, item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 10, 2, base_vram_offset + SWORD_BOTTOM_TILE, GBC_Graphics_attr_make(SWORD_BOTTOM_PALETTE, 0, false, false, true));
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 11, 2, base_vram_offset + ITEM_BOX_BOTTOM_RIGHT_TILE, item_box_attrs);

    // Grab the starting date
    time_t unadjusted_time = time(NULL);
    struct tm *cur_time = localtime(&unadjusted_time);
    // Draw the items that _do_ change
    update_ui_date(graphics, cur_time);
    update_ui_battery(graphics, battery_state_service_peek());
    update_ui_connection(graphics, connection_service_peek_pebble_app_connection());
}

void update_ui_date(GBC_Graphics *graphics, struct tm *time) {
    // Break out the time to what we want
    uint8_t month = time->tm_mon + 1; // 0-11, we want 1-12
    uint8_t day = time->tm_mday; // 1-31 already
    // Grab palette
    uint8_t item_box_attrs = GBC_Graphics_attr_make(ITEM_BOX_PALETTE, 0, false, false, true);
    // Draw key count, representing the month
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 2, 1, get_number_tile(month / 10), item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 3, 1, get_number_tile(month % 10), item_box_attrs);
    // Draw bomb count, representing the day
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 2, 2, get_number_tile(day / 10), item_box_attrs);
    GBC_Graphics_bg_set_tile_and_attrs(graphics, 3, 2, get_number_tile(day % 10), item_box_attrs);
}

void update_ui_battery(GBC_Graphics *graphics, BatteryChargeState battery) {
    // We only care about the percentage
    uint8_t battery_percent = battery.charge_percent;
    // Checking percent while charging has unstable results, so force 100 if it is
    if (battery.is_charging) {
        battery_percent = 100;
    }
    // Grab palette
    uint8_t misc_attrs = GBC_Graphics_attr_make(MISC_PALETTE, 0, false, false, true);
    // Draw hearts, representing battery
    for(int heart = 0; heart < 5; heart++) {
        uint8_t tile = EMPTY_HEART_TILE;
        if (battery_percent > (10 + heart * 20)) { // Battery above each heart's halfway point: 10%, 30%, 50%, 70%, 90%
            tile = FILLED_HEART_TILE;
        }
        else if (battery_percent > (heart * 20)) { // Battery above each heart's empty point: 0%, 20%, 40%, 60%, 80%
            tile =  HALF_HEART_TILE;
        }
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 12 + heart, 2, base_vram_offset + tile, misc_attrs);
    }
}

void update_ui_connection(GBC_Graphics *graphics, bool is_connected) {
    // Grab palette
    uint8_t item_box_attrs = GBC_Graphics_attr_make(ITEM_BOX_PALETTE, 0, false, false, true);
    // Draw rupee count, representing the bluetooth/phone connection status (in a scuffed way)
    if (is_connected) {
        uint8_t five_tile = get_number_tile(5);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 1, 0, get_number_tile(2), item_box_attrs);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 2, 0, five_tile, item_box_attrs);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 3, 0, five_tile, item_box_attrs);
    } else {
        uint8_t zero_tile = get_number_tile(0);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 1, 0, X_TILE, item_box_attrs);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 2, 0, zero_tile, item_box_attrs);
        GBC_Graphics_bg_set_tile_and_attrs(graphics, 3, 0, zero_tile, item_box_attrs);
    }
}