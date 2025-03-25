#include "util.h"

// These offsets will be useful for pulling tiles from their corresponding tilesheets
uint8_t base_vram_offset, overworld_vram_offset, sprites_vram_offset;

// Load the tilesheets
void load_tilesheets(GBC_Graphics *graphics) {
    // Calculate how many tiles are on a tilesheet
    ResHandle handle = resource_get_handle(RESOURCE_ID_DATA_BASE_TILESHEET);
    size_t res_size = resource_size(handle);
    uint16_t tiles_to_load = res_size / GBC_TILE_NUM_BYTES;

    uint8_t tilesheet_start_offset = 0; // This is the tile on the tilesheet we want to start loading from
    uint8_t vram_start_offset = 0; // This is the tile in the VRAM we want to start loading into
    uint8_t vram_bank = 0; // The VRAM bank we want to store the tiles into
    GBC_Graphics_load_from_tilesheet_into_vram(graphics, RESOURCE_ID_DATA_BASE_TILESHEET, tilesheet_start_offset, 
                                                tiles_to_load, vram_start_offset, vram_bank);

    // Now, keep track of where the next tilesheet is stored in VRAM                 
    vram_start_offset += tiles_to_load;
    overworld_vram_offset = vram_start_offset;
    // And repeat the process for the overworld tilesheet
    handle = resource_get_handle(RESOURCE_ID_DATA_OVERWORLD_TILESHEET);
    res_size = resource_size(handle);
    tiles_to_load = res_size / GBC_TILE_NUM_BYTES;
    GBC_Graphics_load_from_tilesheet_into_vram(graphics, RESOURCE_ID_DATA_OVERWORLD_TILESHEET, tilesheet_start_offset, 
                                                tiles_to_load, vram_start_offset, vram_bank);

    // Repeat for the sprites tilesheet
    vram_start_offset += tiles_to_load;
    sprites_vram_offset = vram_start_offset;
    handle = resource_get_handle(RESOURCE_ID_DATA_SPRITES_TILESHEET);
    res_size = resource_size(handle);
    tiles_to_load = res_size / GBC_TILE_NUM_BYTES;
    GBC_Graphics_load_from_tilesheet_into_vram(graphics, RESOURCE_ID_DATA_SPRITES_TILESHEET, tilesheet_start_offset, 
                                                tiles_to_load, vram_start_offset, vram_bank);

    // In case you're curious how many tiles were loaded, out of the max available
    APP_LOG(APP_LOG_LEVEL_INFO, "Using %d/%d tiles in VRAM", vram_start_offset + tiles_to_load, GBC_VRAM_BANK_NUM_BYTES / GBC_TILE_NUM_BYTES);
}