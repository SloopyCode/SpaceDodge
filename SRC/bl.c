#include "glb_vars.h"

void handle_obstacles(int frame) {
    if(frame % 20 == 0) {
        int new_blocks = (rng_next8(&rnd) % 3) + 1;

        for(int n = 0; n < new_blocks; n++) {
            // fp found in obstacles[]
            for(int i = 0; i < BLOCKS; i++) {
                if(!obstacles[i].active) {
                    // aufGrid
                    int random_x_cell = ((rng_next8(&rnd) << 8 | rng_next8(&rnd)) % GRID_W);
                    int random_x = game_area.x + random_x_cell * SCALE;
                    obstacles[i].box = (rect){ random_x, game_area.y, SCALE, SCALE };
                    obstacles[i].active = 1;
                    break;
                }
            }
        }
    }
    if(frame % BLOCK_DELAY != 0) {
        return;
    }
    for(int i = 0; i < BLOCKS; i++) {
        if(!obstacles[i].active) {
            continue;
        }
        int next_y = obstacles[i].box.y + SCALE;
        if(next_y >= game_area.y + GRID_H * SCALE) {
            obstacles[i].active = 0;
            score++;
        } else {
            obstacles[i].box.y = next_y;
            if(collision_check(player, obstacles[i].box)) {
                game_state = STATE_DEAD;
                death_frame = frame;
                return;
            }
        }
    }
}
