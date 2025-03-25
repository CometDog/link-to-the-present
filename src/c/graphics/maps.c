#include "maps.h"

uint8_t OVERWORLD_MAP[OVERWORLD_TILE_WIDTH * OVERWORLD_TILE_HEIGHT] = {
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
       WALL_TOP_LEFT, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL_TOP_RIGHT,
               BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK,
    WALL_BOTTOM_LEFT, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL_BOTTOM_RIGHT,
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
                WALL, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, BLANK, WALL,
};

uint8_t OVERWORLD_MAP_FILLED[OVERWORLD_TILE_WIDTH * OVERWORLD_TILE_HEIGHT] = {
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
       WALL_TOP_LEFT, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL_TOP_RIGHT,
               BLANK, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BLANK,
    WALL_BOTTOM_LEFT, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL_BOTTOM_RIGHT,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH, WALL,
};

uint8_t OFFSCREEN_MAP[OFFSCREEN_TILE_WIDTH * OVERWORLD_TILE_HEIGHT] = {
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
       WALL_TOP_LEFT, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
               BLANK, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
    WALL_BOTTOM_LEFT, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
                WALL, BUSH, BUSH, BUSH, BUSH, BUSH, BUSH,
};

uint8_t SCROLL_MAP[SCROLL_TILE_WIDTH * OVERWORLD_TILE_HEIGHT] = {
                BUSH, WALL,
                BUSH, WALL,
                BUSH, WALL,
                BUSH, WALL_TOP_RIGHT,
                BUSH, BLANK,
                BUSH, WALL_BOTTOM_RIGHT,
                BUSH, WALL,
                BUSH, WALL,
                BUSH, WALL,
};

uint8_t ONE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BLANK, BUSH,  BLANK,
                BUSH,  BUSH,  BLANK,
                BLANK, BUSH,  BLANK,
                BUSH,  BUSH,  BUSH,
};

uint8_t TWO_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BLANK,
                BLANK, BLANK, BUSH,
                BUSH,  BUSH,  BLANK,
                BUSH,  BUSH,  BUSH,
};

uint8_t THREE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BLANK, BUSH,  BUSH,
                BLANK, BLANK, BUSH,
                BUSH,  BUSH,  BUSH,
};

uint8_t FOUR_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BLANK, BUSH,
                BUSH,  BLANK, BUSH,
                BUSH,  BUSH,  BUSH,
                BLANK, BLANK, BUSH,
};

uint8_t FIVE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BUSH,  BLANK, BLANK,
                BLANK, BUSH,  BUSH,
                BUSH,  BUSH,  BUSH,
};

uint8_t SIX_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BLANK, BLANK,
                BUSH,  BUSH,  BUSH,
                BUSH,  BLANK, BUSH,
                BUSH,  BUSH,  BUSH,
};

uint8_t SEVEN_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BLANK, BLANK, BUSH,
                BLANK, BLANK, BUSH,
                BLANK, BLANK, BUSH,
};

uint8_t EIGHT_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BUSH,  BLANK, BUSH,
                BLANK, BUSH,  BLANK,
                BUSH,  BUSH,  BUSH,
};

uint8_t NINE_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BUSH,  BLANK, BUSH,
                BUSH,  BUSH,  BUSH,
                BLANK, BLANK, BUSH,
};

uint8_t ZERO_MAP[NUMBER_TILE_WIDTH * NUMBER_TILE_HEIGHT] = {
                BUSH,  BUSH,  BUSH,
                BUSH,  BLANK, BUSH,
                BUSH,  BLANK, BUSH,
                BUSH,  BUSH,  BUSH,
};

/**
 * Gets the bush-tile map of the given number
 * 
 * @param number A single-digit number to retrieve the map for
 * @return The requested map
 */
static uint8_t *get_number_map(uint8_t number) {
    // If we accidentally pass a multi-digit number, just use the rightmost digit.
    while (number >= 10) {
        number /= 10;
    }

    switch (number) {
        case 1:
            return ONE_MAP;
        case 2:
            return TWO_MAP;
        case 3:
            return THREE_MAP;
        case 4:
            return FOUR_MAP;
        case 5:
            return FIVE_MAP;
        case 6:
            return SIX_MAP;
        case 7:
            return SEVEN_MAP;
        case 8:
            return EIGHT_MAP;
        case 9:
            return NINE_MAP;
        case 0:
            return ZERO_MAP;
        default:
            return NULL; // Shouldn't happen?
    }
}

uint8_t *get_time_map(uint8_t *base_map, uint8_t tile_width, struct tm *time) {
    uint8_t *ret_map = malloc(sizeof(uint8_t) * tile_width * OVERWORLD_TILE_HEIGHT);
    if (!ret_map) {
        return NULL; // No idea what to do if this happens, honestly
    }

    uint8_t hour = time->tm_hour;
    uint8_t min = time->tm_min;

    // Check for 24h time, if it's 12h then react appropriately
    if (!clock_is_24h_style()) {
        hour = hour % 12;
        if (hour == 0) hour = 12; // Hour 0 does not make sense in 12h time
    }

    // Copy the map, inserting the bush tiles for the provided time.
    for (int block_y = 0; block_y < OVERWORLD_TILE_HEIGHT; block_y++) {
        for (int block_x = 0; block_x < tile_width; block_x++) {
            OverworldTile tile = base_map[block_x + block_y * tile_width];

            if (block_y >= 0 && block_y <= 3) {
                if (block_x >= 1 && block_x <= 3) {
                    uint8_t digit = hour / 10;
                    uint8_t *number_map = get_number_map(digit);
                    tile = number_map[(block_x - 1) % NUMBER_TILE_WIDTH + block_y % NUMBER_TILE_HEIGHT * NUMBER_TILE_WIDTH];
                }
                else if (block_x >= 5 && block_x <= 7) {
                    uint8_t digit = hour % 10;
                    uint8_t *number_map = get_number_map(digit);
                    tile = number_map[(block_x - 5) % NUMBER_TILE_WIDTH + block_y % NUMBER_TILE_HEIGHT * NUMBER_TILE_WIDTH];
                }
            }
            else if (block_y >= 5 && block_y <= 8) {
                if (block_x >= 1 && block_x <= 3) {
                    uint8_t digit = min / 10;
                    uint8_t *number_map = get_number_map(digit);
                    tile = number_map[(block_x - 1) % NUMBER_TILE_WIDTH + (block_y - 5) % NUMBER_TILE_HEIGHT * NUMBER_TILE_WIDTH];
                }
                else if (block_x >= 5 && block_x <= 7) {
                    uint8_t digit = min % 10;
                    uint8_t *number_map = get_number_map(digit);
                    tile = number_map[(block_x - 5) % NUMBER_TILE_WIDTH + (block_y - 5) % NUMBER_TILE_HEIGHT * NUMBER_TILE_WIDTH];
                }
            }
            ret_map[block_x + block_y * tile_width] = tile;
        }
    }

    return ret_map;
}