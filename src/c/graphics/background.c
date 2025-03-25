#include "background.h"
#include "overworld.h"
#include "maps.h"
#include "../util.h"

static uint8_t s_bg_scroll_x;         // The x scroll position of the background
static bool s_bg_scrolling ;          // Whether the background is scrolling
static bool s_bg_reset;               // Whether the left side has been redrawn this scroll cycle

extern uint8_t overworld_vram_offset; // Need the overworld VRAM offset

/**
 * Draws a map of 16x16 overworld tiles, starting at the given location, 
 * replacing relevant tiles with the current time
 * 
 * @param graphics             The GBC_Graphics object for rendering
 * @param base_map             The map to modify and draw
 * @param tile_width           The map's count of horizontal 16x16 tiles
 * @param x_pos                The x offset in 8x8 tiles to start drawing the map at
 * @param y_pos                The y offset in 8x8 tiles to start drawing the map at
 * @param overworld_vram_start The VRAM offset for the Overworld tiles
 */
static void draw_time_map(GBC_Graphics *graphics, uint8_t *base_map, uint8_t tile_width, uint8_t x_pos, uint8_t y_pos, uint8_t overworld_vram_start) {
    time_t unadjusted_time = time(NULL);
    struct tm *cur_time = localtime(&unadjusted_time);

    uint8_t *new_map = get_time_map(base_map, tile_width, cur_time);
    draw_map(graphics, new_map, tile_width, x_pos, y_pos, overworld_vram_start);
    free(new_map);
}

// Draw the initial background state, including the offscreen tiles
void background_init(GBC_Graphics *graphics) {
    // Draw the initial background state, including the offscreen tiles
    draw_time_map(graphics, OVERWORLD_MAP, OVERWORLD_TILE_WIDTH, 0, 3, overworld_vram_offset);
    draw_map(graphics, OFFSCREEN_MAP, OFFSCREEN_TILE_WIDTH, 18, 3, overworld_vram_offset);
    // Explicit initialization for sanity
    s_bg_scrolling = false;
    s_bg_reset = false;
}

/**
 * Scroll interrupt handler
 * @note By triggering a scroll interrupt, we can keep the HUD area static
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
static void handle_scroll_interrupt(GBC_Graphics *graphics) {
    switch (GBC_Graphics_stat_get_line_y_compare(graphics)) {
        case 0:
            // Move to top left of background where the HUD bar resides
            GBC_Graphics_bg_set_scroll_pos(graphics, 0, 0);
            // Interrupt on the start of the next line
            GBC_Graphics_stat_set_line_y_compare(graphics, 8); 
            break;
        case 8:
            // Move to second-from-top left of background
            GBC_Graphics_bg_set_scroll_pos(graphics, 0, 0);
            // Interrupt on the start of the next line
            GBC_Graphics_stat_set_line_y_compare(graphics, 16); 
            break;
        case 16:
            // Move to third-from-top left of background
            GBC_Graphics_bg_set_scroll_pos(graphics, 0, 0);
            // Interrupt on the end of the HUD bar
            GBC_Graphics_stat_set_line_y_compare(graphics, 24); 
            break;
        default:
            // Done drawing HUD bar, return to the current scroll position
            GBC_Graphics_bg_set_scroll_pos(graphics, s_bg_scroll_x, 0);
            // Interrupt on next pass to the HUD bar
            GBC_Graphics_stat_set_line_y_compare(graphics, 0);
            break;
    }
}

void bg_scroll_step(GBC_Graphics *graphics) {
    // The background gets eventually moved by the scroll interrupt,
    // so we only define the increment to move it here
    s_bg_scroll_x += BACKGROUND_X_SPEED;

    if (!s_bg_scrolling) { // Not sure if an `if` or just assignment is more optimal
        s_bg_scrolling = true; // We're now scrolling until we aren't
        s_bg_reset = false;
    }

    if (s_bg_scroll_x >= 144) {
        // Reset scroll
        s_bg_scroll_x = 0;

        // Reset background to "filled" state
        draw_map(graphics, OVERWORLD_MAP_FILLED, OVERWORLD_TILE_WIDTH, 0, 3, overworld_vram_offset);

        // Clear scroll state
        s_bg_scrolling = false; // We now are not scrolling
    }
    else if (!s_bg_reset && s_bg_scroll_x >= 32) { // We may not align exactly with 32
        // Commit trickery
        draw_map(graphics, SCROLL_MAP, SCROLL_TILE_WIDTH, 0, 3, overworld_vram_offset);
        s_bg_reset = true;
    }

    // To enable a scroll interrupt, we have to set an interrupt callback, the line to interrupt on, then enable it
    GBC_Graphics_set_line_compare_interrupt_callback(graphics, handle_scroll_interrupt);
    GBC_Graphics_stat_set_line_y_compare(graphics, 0);
    GBC_Graphics_stat_set_line_compare_interrupt_enabled(graphics, true);
}

bool is_bg_scrolling() {
    return s_bg_scrolling;
}