#include "glb_vars.h"

//
//  SPACEDODGE <by Jon - 2025>
//             <germany>
//             <no further informations>
//  SpaceDodge is a simple game
//  where the player controls a spaceship
//  and must dodge the red obstacles
//

draw_ctx ctx = {};
rect player;
obs_t obstacles[BLOCKS];
extern particle_t particles[MAX_PARTICLES];
rng_t rnd;
int score = 0;
int level = 1;
int border_y = 0;
bool border_active = 0;
rect game_area;
gs_t game_state;
int death_frame = 0;
int menu_selection = 0; // 0 = all options on the start menu
int language_selection = 0; // 0 = English (standard language), 1 =....
//int blink_frame = 0;

#define TARGET_FRAME_TIME_MS 16  // ~60 FPS (16.67ms per frame)
static uint64_t last_frame_time = 0;



void reset_screen(void) {
    fb_clear(&ctx, 0x00000000);
    player = (rect){ game_area.x + (GRID_W/2)*SCALE, game_area.y + (GRID_H-2)*SCALE, SCALE, SCALE };
    for(int i = 0; i < BLOCKS; i++) {
        obstacles[i].active = 0;
    }
    score = 0;
    level = 1;
    border_active = 0;
    init_particles();
}



int main(int argc, char**argv) {
    request_draw_ctx(&ctx);
    rng_seed(&rnd, get_time());

    menu_selection = 0;
    language_selection = 0;
    death_frame = 0;
    score = 0;
    level = 1;
    game_state = STATE_MENU;
    last_frame_time = get_time();

    game_area.w = GRID_W * SCALE;
    game_area.h = GRID_H * SCALE;
    game_area.x = (ctx.width - game_area.w) / 2;
    game_area.y = (ctx.height - game_area.h) / 2;

    init_language_system();
    init_stars();

    int frame = 0;

    while(1) {
        // Frame timing - wait until target frame time has elapsed
        uint64_t current_time = get_time();
        uint64_t elapsed = current_time - last_frame_time;

        // If we're running too fast, skip this iteration
        if(elapsed < TARGET_FRAME_TIME_MS) {
            continue;
        }

        last_frame_time = current_time;

        ctx.full_redraw = 1;
        keypress kp = {0};
        bool key_available = read_key(&kp);

        int current_key = (key_available) ? kp.keys[0] : 0;

        if(game_state == STATE_MENU) {
            handle_menu_state(current_key, frame);
            if(current_key == KEY_ESC || (current_key == KEY_ENTER && menu_selection == 2)) {
                return 0;
            }
        }
        else if(game_state == STATE_LANGUAGE_MENU) {
            handle_language_menu_state(current_key, frame);
        }
        else if(game_state == STATE_PLAYING) {
            handle_playing_state(kp, frame);
        }
        else if(game_state == STATE_DEAD) {
            handle_dead_state(frame);
        }

        commit_draw_ctx(&ctx);
        frame++;
    }
    return 0;
}
