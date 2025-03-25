#include "overworld.h"

/**
 * The overworld palette is stored in array rather than being explicitly set in code
 * 
 * The colors are:
 *   1. Black
 *   2. Primary bush/background color
 *   3. Secondary bush color
 *   4. Background color
 */
static uint8_t overworld_palette[] = {
#if defined(PBL_COLOR)
    GColorBlackARGB8, GColorBlueMoonARGB8, GColorIslamicGreenARGB8, GColorPastelYellowARGB8
#else
    GBC_COLOR_BLACK, GBC_COLOR_BLACK, GBC_COLOR_GRAY, GBC_COLOR_WHITE
#endif
};

/**
 * Loads in the overworld palette from an array
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param palette_num The palette number to load into
 */
static void load_overworld_palette(GBC_Graphics *graphics, uint8_t palette_num) {
    GBC_Graphics_set_bg_palette_array(graphics, palette_num, overworld_palette);
}

void draw_map(GBC_Graphics *graphics, uint8_t *map, uint8_t tile_width, uint8_t x_pos, uint8_t y_pos, uint8_t overworld_vram_start) {
    for (int block_y = 0; block_y < OVERWORLD_TILE_HEIGHT; block_y++) {
        for (int block_x = 0; block_x < tile_width; block_x++) {
            OverworldTile tile = map[block_x + block_y * tile_width];
            draw_tile(graphics, tile, x_pos + block_x * 2, y_pos + block_y * 2, overworld_vram_start);
        }
    }
}

void draw_tile(GBC_Graphics *graphics, OverworldTile tile, uint8_t x_pos, uint8_t y_pos, uint8_t overworld_vram_start) {
    // Load the palette from an array
    load_overworld_palette(graphics, OVERWORLD_PALETTE);

    uint8_t tile_index = 0;
    for (uint8_t y = 0; y < 2; y++) { // Overworld tiles are all 16x16px, 2x2 tiles
        for (uint8_t x = 0; x < 2; x++) {
            GBC_Graphics_bg_set_tile_and_attrs(graphics, (x_pos + x) % GBC_TILEMAP_WIDTH, (y_pos + y) % GBC_TILEMAP_HEIGHT, tile == BLANK ? BLANK : tile + overworld_vram_start + tile_index, GBC_Graphics_attr_make(OVERWORLD_PALETTE, 0, false, false, false));
            tile_index++;
        }
    }
}