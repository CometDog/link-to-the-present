#include "game.h"
#include "util.h"
#include "graphics/background.h"
#include "graphics/ui.h"
#include "actors/player.h"
#include "actors/fire.h"

static AppTimer *s_frame_timer;  // The timer used to setup the game step callback
static GBC_Graphics *s_graphics; // The GBC_Graphics object used for rendering

/**
 * The callback for the time and timer, this is where we step through game logic
 * 
 * @param context Unused
 */
static void frame_timer_handle(void* context) {
    // Every step we want to keep the player updated
    player_step(s_graphics);

    // If we've already started scrolling the background, or hit the trigger
    // (PlayerState = PS_SCROLLING_LEFT), update that as well
    bool bg_scrolling = is_bg_scrolling();
    PlayerState state = get_player_state();
    if (bg_scrolling || state == PS_SCROLLING_LEFT) {
        bg_scroll_step(s_graphics);
    }

    // If we've already started the fire animation, or hit the trigger
    // (Background was scrolling and no longer is), update that as well
    if (is_fire_animating() || (bg_scrolling == true && is_bg_scrolling() == false)) {
        fires_step(s_graphics);
    }

    // If we reach `PS_STANDING_LEFT` and the fire is finished, we're done here
    if (state != PS_STANDING_LEFT || is_fire_animating()) {
        s_frame_timer = app_timer_register(FRAME_DURATION, frame_timer_handle, NULL);
    } else {
        s_frame_timer = NULL;
    }

    GBC_Graphics_render(s_graphics); // Render the screen every step
}

/**
 * Handler for when the time changes
 * 
 * @param tick_time The new time
 * @param units_changed The time units that have been updated
 */
static void time_handler(struct tm *tick_time, TimeUnits units_changed) {
    // Update the date if the day has changed
    if ((units_changed & DAY_UNIT) != 0) {
        update_ui_date(s_graphics, tick_time); // Will be drawn immediately by the below
    }
    // Necessary to ensure this doesn't fire on init, for some reason
    if ((units_changed & MINUTE_UNIT) != 0) {
        player_walk();
        frame_timer_handle(NULL);
    }
}

/**
 * Handler for when the battery charge state changes
 * 
 * @param state The new battery charge state
 */
static void battery_handler(BatteryChargeState state) {
    update_ui_battery(s_graphics, state);
    if (s_frame_timer == NULL) {
        GBC_Graphics_render(s_graphics); // Render the screen if we're not in an animation cycle
    }
}

/**
 * Handler for when the bluetooth connection state changes
 * 
 * @param is_connected The new bluetooth connection state
 */
static void connection_handler(bool is_connected) {
    update_ui_connection(s_graphics, is_connected);
    if (s_frame_timer == NULL) {
        GBC_Graphics_render(s_graphics); // Render the screen if we're not in an animation cycle
    }
}

/**
 * Handler for when the app loses or gains focus
 * 
 * @param in_focus Whether the app is currently in focus
 */
static void will_focus_handler(bool in_focus) {
    if (!in_focus) {
        // If a notification pops up while the timer is firing
        // very rapidly, it will crash the entire watch :)
        // Stopping the timer when a notification appears will prevent this
        if (s_frame_timer != NULL) {
            app_timer_cancel(s_frame_timer);
        }
    } else {
        if (s_frame_timer != NULL) {
            s_frame_timer = app_timer_register(FRAME_DURATION, frame_timer_handle, NULL);
        }
    }
}

/**
 * Initialize the GBC_Graphics object
 * 
 * @param window The window to render the GBC_Graphics object in
 * @return A pointer to a GBC_Graphics object
 */
GBC_Graphics *init_gbc_graphics(Window *window) {
    // Create with 1 VRAM bank since that's all the space we'll need
    // Plus Aplite can only really support 1 bank
    GBC_Graphics *graphics = GBC_Graphics_ctor(window, 1);

#if defined(PBL_ROUND) || defined(PBL_PLATFORM_EMERY) || defined(PBL_PLATFORM_GABBRO)
    // "you will get instant (albeit a bit scuffed) ... compatibility"
    // -- Link Sky
    GBC_Graphics_set_screen_bounds(graphics, GBC_SCREEN_BOUNDS_RECT);
#else
    // This is very hardcoded to the standard 144x168 Pebble resolution, leave it
    GBC_Graphics_set_screen_bounds(graphics, GBC_SCREEN_BOUNDS_FULL);
#endif
    
    // Everything is 16x16 anyway, so 8x16 sprites means half the sprites used!
    GBC_Graphics_lcdc_set_8x16_sprite_mode_enabled(graphics, true);

    // The Window layer only works coming from the bottom,
    // so we can't really use it here. Disable to avoid issues.
    GBC_Graphics_lcdc_set_window_layer_enabled(graphics, false);

    load_tilesheets(graphics);

    return graphics;
}

void game_init(Window *window) {
    s_graphics = init_gbc_graphics(window);
    
    // Setup the game
    background_init(s_graphics);
    ui_init(s_graphics);
    player_init(s_graphics);
    fires_init(s_graphics);

    // Setup the per-minute timer that will start game stepping
    tick_timer_service_subscribe(MINUTE_UNIT, time_handler);
    // Setup the callback to update the battery percentage
    battery_state_service_subscribe(battery_handler);
    // Setup the callback to update the connection status
    bluetooth_connection_service_subscribe(connection_handler);
    // This is apparently useful to have, so including it
    app_focus_service_subscribe(will_focus_handler);

    // Do an initial render of our input
    GBC_Graphics_render(s_graphics);
}

void game_deinit() {
    // Be sure to destroy the graphic object when done!
    GBC_Graphics_destroy(s_graphics);
}