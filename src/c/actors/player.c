#include "player.h"
#include "../graphics/background.h"
#include "../util.h"

static uint8_t s_player_x;             // The player's x position

static uint8_t s_walk_frame;           // The animation frame for the walk cycle
static uint8_t s_wait_frame;           // The "do nothing" frames when on the right edge of the screen

static PlayerState s_player_state;     // The player's state

extern uint8_t sprites_vram_offset;    // Need to grab the offset of the sprites tilesheet

static void set_player_sprite_palette(GBC_Graphics *graphics) {
    /**
     * The colors are:
     *   1. Transparent (doesn't matter)
     *   2. Tunic color
     *   3. Leather/shield color
     *   4. Skin color
     */
#if defined(PBL_COLOR)
    GBC_Graphics_set_sprite_palette(graphics, PLAYER_SPRITE_PALETTE, GColorPastelYellowARGB8, GColorGreenARGB8, GColorChromeYellowARGB8, GColorWindsorTanARGB8);
#else
    // Only actually background and first/third colors...
    GBC_Graphics_set_sprite_palette(graphics, PLAYER_SPRITE_PALETTE, GBC_COLOR_WHITE, GBC_COLOR_BLACK, GBC_COLOR_WHITE, GBC_COLOR_WHITE);
#endif
}

/**
 * Renders the player's sprites
 * 
 * @param graphics The GBC_Graphics object for rendering
 */
static void draw_player_sprites(GBC_Graphics *graphics) {
    uint8_t player_attrs = GBC_Graphics_attr_make(PLAYER_SPRITE_PALETTE, 0, false, false, false);

    // Determine which player sprite to use
    uint8_t player_sprite = (s_walk_frame / (CYCLE_LENGTH / 2) == 1) ? PLAYER_WALK_SPRITE : PLAYER_BASE_SPRITE;

    // Draw the player
    GBC_Graphics_oam_set_sprite(graphics, 0, s_player_x, PLAYER_Y, sprites_vram_offset + player_sprite, player_attrs);
    GBC_Graphics_oam_set_sprite(graphics, 1, s_player_x + GBC_TILE_WIDTH, PLAYER_Y, sprites_vram_offset + player_sprite + 2, player_attrs);
}

void player_init(GBC_Graphics *graphics) {
    set_player_sprite_palette(graphics);
    s_player_x = PLAYER_START_X;
    // Animation state starts at the start
    s_player_state = PS_STANDING_LEFT;
    s_walk_frame = 0;
    s_wait_frame = 0;
    // The player is always on-screen, so draw them now
    draw_player_sprites(graphics);
}

void player_step(GBC_Graphics *graphics) {
    // Increment walking animation cycle
    // First sprite at 0-(CYCLE_LENGTH/2-1), second sprite at (CYCLE_LENGTH/2)-(CYCLE_LENGTH-1)
    if (is_player_walking() && s_walk_frame++ >= CYCLE_LENGTH) {
        s_walk_frame = 0;
    }

    switch (s_player_state) {
        // Standing still on the left; do nothing
        case PS_STANDING_LEFT:
            break;
        case PS_WALKING_RIGHT:
            // Move the player to the right through the world
            s_player_x += PLAYER_X_SPEED;
            // Check for the right edge of the viewport
            if (s_player_x >= 136) { // 128 plus the 8 offscreen offset
                s_player_x = 136; // Don't go further
                // We are now standing still on the right
                s_player_state = PS_STANDING_RIGHT; 
                // Reset walk cycle
                s_walk_frame = 0;
            }
            break;
        // Standing still on the right; wait then engage scrolling
        case PS_STANDING_RIGHT:
            // Wait
            s_wait_frame++;
            if (s_wait_frame >= CYCLE_LENGTH) { // We start advancing on the 16th frame after starting the wait
                // Done waiting, scroll time
                s_player_state = PS_SCROLLING_LEFT;
                s_wait_frame = 0;
            }
            break;
        // Being scrolled to the left
        case PS_SCROLLING_LEFT:
            // Move the player to the left through the world, but at bg scroll speed
            s_player_x -= BACKGROUND_X_SPEED;
            // Check for the left edge of the viewport
            if (s_player_x <= 8) { // 8 offscreen offset makes this the start
                s_player_x = 8; // Don't go further
                // We are now walking in place on the left
                s_player_state = PS_SCROLLING_IN_PLACE; 
            }
            break;
        case PS_SCROLLING_IN_PLACE:
            // We're done moving, let the walk cycle play and reset once scroll is done
            if (!is_bg_scrolling()) {
                s_player_state = PS_STANDING_LEFT;
                // Reset walk cycle
                s_walk_frame = 0;
            }
            break;
        default:
            break;
    }

    // Don't forget to render!
    draw_player_sprites(graphics);
}

PlayerState get_player_state() {
    return s_player_state;
}

void player_walk() {
    s_player_state = PS_WALKING_RIGHT;
}

bool is_player_walking() {
    return s_player_state == PS_WALKING_RIGHT || s_player_state == PS_SCROLLING_LEFT || s_player_state == PS_SCROLLING_IN_PLACE;
}