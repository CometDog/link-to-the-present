#include "fire.h"
#include "../graphics/overworld.h"
#include "../graphics/maps.h"
#include "../util.h"

static uint32_t s_fires_data[NUMBER_OF_FIRES][3]; // Each index contains a fire's presence, x position, and y position
static bool s_fires_mirrored; // Could be in `s_fires_data` but it's the same for all of them, so...

static uint8_t s_animation_state;
static uint8_t s_animation_frame;

static uint8_t *s_time_map;

extern uint8_t sprites_vram_offset, overworld_vram_offset; // Need to grab the offset of the sprite and overworld tilesheets

static void set_fire_sprite_palette(GBC_Graphics *graphics) {
    /**
     * The colors are:
     *   1. Transparent (doesn't matter)
     *   2. Outer color
     *   3. Inner/fringe color
     *   4. Inntermost color
     */
#if defined(PBL_COLOR)
    GBC_Graphics_set_sprite_palette(graphics, FIRE_PALETTE, GColorPastelYellowARGB8, GColorOrangeARGB8, GColorChromeYellowARGB8, GColorWhiteARGB8);
#else
    GBC_Graphics_set_sprite_palette(graphics, FIRE_PALETTE, GBC_COLOR_WHITE, GBC_COLOR_BLACK, GBC_COLOR_GRAY, GBC_COLOR_WHITE);
#endif
}

/**
 * Draws the fire sprites
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
static void draw_fire_sprites(GBC_Graphics *graphics) {
    for (uint8_t i = 0; i < NUMBER_OF_FIRES; i++) {
        if (s_fires_data[i][0] == SPR_NONE) { // Don't render the none type sprites
            GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2);
            GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2 + 1);
            continue;
        }

        int fire_y = s_fires_data[i][2] + GBC_SPRITE_OFFSET_Y;
        // Check if the fire is on screen vertically
        if (fire_y <= 24 || fire_y > (GBC_Graphics_get_screen_height(graphics) + GBC_TILE_HEIGHT * 2)) {
            GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2);
            GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2 + 1);
        } else {
            int32_t fire_x = s_fires_data[i][1] + GBC_SPRITE_OFFSET_X;

            // Then, check if the fire is on screen horizontally
            if (fire_x <= 0 || fire_x > (GBC_Graphics_get_screen_width(graphics) + GBC_TILE_WIDTH * 2)) {
                GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2);
                GBC_Graphics_oam_hide_sprite(graphics, FIRE_OAM_OFFSET + i * 2 + 1);
            } else {
                // If the sprites are to be mirrored, draw them in reverse order
                GBC_Graphics_oam_set_sprite_pos(graphics, s_fires_mirrored ? (FIRE_OAM_OFFSET + i * 2 + 1) : (FIRE_OAM_OFFSET + i * 2), fire_x, fire_y);
                GBC_Graphics_oam_set_sprite_pos(graphics, s_fires_mirrored ? (FIRE_OAM_OFFSET + i * 2) : (FIRE_OAM_OFFSET + i * 2 + 1), fire_x + GBC_TILE_WIDTH, fire_y);
            }
        }
    }
}

/**
 * Sets whether fire sprites will be x-mirrored, for animation purposes
 * 
 * Applies to all fire sprites simultaneously
 * 
 * @param graphics The GBC_Graphics object for rendering
 * @param mirrored Whether the sprites are mirrored
 */
static void set_fires_mirrored(GBC_Graphics *graphics, bool mirrored) {
    // Set up attributes with the requested x-mirrored state
    uint8_t fire_attrs = GBC_Graphics_attr_make(FIRE_PALETTE, 0, mirrored, false, false);

    for (uint8_t i = 0; i < NUMBER_OF_FIRES; i++) {
        // Set the variable for being mirrored, so we can draw them reversed later
        s_fires_mirrored = mirrored;

        // Set the new attributes to both component sprites
        GBC_Graphics_oam_set_sprite_attrs(graphics, FIRE_OAM_OFFSET + i * 2, fire_attrs);
        GBC_Graphics_oam_set_sprite_attrs(graphics, FIRE_OAM_OFFSET + i * 2 + 1, fire_attrs);
    }
}

/**
 * Resets the X position of all Fire sprites to the start position
 */
static void reset_fires_position() {
    for (uint8_t i = 0; i < NUMBER_OF_FIRES; i++) {
        s_fires_data[i][1] = FIRE_START_X;
    }
}

// Initial setup for fire sprites; set up palette, array, and OAM
void fires_init(GBC_Graphics *graphics) {
    set_fire_sprite_palette(graphics);
    uint8_t fire_attrs = GBC_Graphics_attr_make(FIRE_PALETTE, 0, false, false, false);
    // Initialize all the fire data
    s_fires_mirrored = true; // Will be inverted immediately
    for (uint8_t i = 0; i < NUMBER_OF_FIRES; i++) {
        uint32_t* fire = s_fires_data[i];
        fire[0] = SPR_NONE;
        fire[1] = FIRE_START_X;
        fire[2] = GBC_SPRITE_OFFSET_Y + GBC_TILE_WIDTH * (i * 2 + 1);
        GBC_Graphics_oam_set_sprite(graphics, FIRE_OAM_OFFSET + i * 2, 0, 0, sprites_vram_offset + FIRE_SPRITE, fire_attrs);
        GBC_Graphics_oam_set_sprite(graphics, FIRE_OAM_OFFSET + i * 2 + 1, 0, 0, sprites_vram_offset + FIRE_SPRITE + 2, fire_attrs);
    }
    // Animation values start at the start
    s_animation_state = 0;
    s_animation_frame = 0;
    // Fire is not always on-screen, so we do not draw it now
}

void fires_step(GBC_Graphics *graphics) {
    // Mirror the fire sprites every other frame
    if (s_animation_frame % 2 == 0) {
        set_fires_mirrored(graphics, !s_fires_mirrored);
    }

    // We perform logic every time the frame counter resets
    if (s_animation_frame == 0) {
        // At the start, initialize the map we'll be transitioning into
        if (s_animation_state == 0) {
            time_t unadjusted_time = time(NULL);
            struct tm *cur_time = localtime(&unadjusted_time);
            s_time_map = get_time_map(OVERWORLD_MAP, OVERWORLD_TILE_WIDTH, cur_time);
        }

        // Process active fire sprites
        for (uint8_t i = 0; i < NUMBER_OF_FIRES; i++) {
            uint32_t *fire = s_fires_data[i];
            // If the fire exists, increment its horizontal movement, and replace the tile it was on
            if (fire[0] == SPR_FIRE) {
                uint8_t tile_x = fire[1] / (GBC_TILE_WIDTH);
                uint8_t tile_y = fire[2] / (GBC_TILE_HEIGHT);
                draw_tile(graphics, s_time_map[(tile_x / 2) + (tile_y / 2 - 1) * OVERWORLD_TILE_WIDTH], tile_x, tile_y, overworld_vram_offset);
                fire[1] += FIRE_X_INCREMENT;
            }
        }

        // Depending on the new state, spawn or despawn fire sprites as needed
        // These spawn and despawn from the center outward, so it looks odd
        switch (s_animation_state) {
            // State 0 is intentionally left blank, for a delay between the previous
            // animation phase and this one

            case 1:
                s_fires_data[4][0] = SPR_FIRE;
                break;

            case 2:
                s_fires_data[3][0] = SPR_FIRE;
                s_fires_data[5][0] = SPR_FIRE;
                break;
                
            case 3:
                s_fires_data[2][0] = SPR_FIRE;
                s_fires_data[6][0] = SPR_FIRE;
                break;
            
            case 4:
                s_fires_data[1][0] = SPR_FIRE;
                s_fires_data[7][0] = SPR_FIRE;
                break;
            
            case 5:
                s_fires_data[0][0] = SPR_FIRE;
                s_fires_data[8][0] = SPR_FIRE;
                break;

            case 8:
                s_fires_data[4][0] = SPR_NONE;
                break;

            case 9:
                s_fires_data[3][0] = SPR_NONE;
                s_fires_data[5][0] = SPR_NONE;
                break;

            case 10:
                s_fires_data[2][0] = SPR_NONE;
                s_fires_data[6][0] = SPR_NONE;
                break;

            case 11:
                s_fires_data[1][0] = SPR_NONE;
                s_fires_data[7][0] = SPR_NONE;
                break;

            case 12:
                s_fires_data[0][0] = SPR_NONE;
                s_fires_data[8][0] = SPR_NONE;
                // This is the end of the animation, but we still need to render
                break;

            default:
                break;
        }
    }

    // Don't forget to render!
    draw_fire_sprites(graphics);

    // 11 steps for the animation, but the 11th is blank, so end prematurely
    if (s_animation_state >= 12) {
        s_animation_frame = 0; // I think this is redundant, but it feels better
        s_animation_state = 0;
        reset_fires_position();
        free(s_time_map);
        return;
    }

    // Increment frame timer at the end, so we can act on the new values later
    if (s_animation_frame++ >= (CYCLE_LENGTH / 2)) {
        s_animation_frame = 0;
        s_animation_state++;
    }
}

bool is_fire_animating() {
    return s_animation_state != 0 || s_animation_frame != 0;
}