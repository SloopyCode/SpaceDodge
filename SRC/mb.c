#include "glb_vars.h"

#define MAX_STARS 50
#define STAR_LIFETIME 300 // 5 seconds at 60fps

typedef struct {
    int x, y;
    int size; // 1-5
    int lifetime;
    int active;
    int twinkle_frame;
} star_t;

star_t stars[MAX_STARS];

void init_stars(void) {
    // Initialize all 50 stars immediately at random positions across ENTIRE screen
    for(int i = 0; i < MAX_STARS; i++) {
        // Generate random position with weighted distribution across full screen
        // More stars on the right, fewer on the left
        int random_weight = rng_next8(&rnd) % 100;
        int min_x, max_x;

        if(random_weight < 50) {
            // 50% chance: Far right area (last quarter of screen)
            min_x = ctx.width * 3 / 4;
            max_x = ctx.width - 5;
        } else if(random_weight < 75) {
            // 25% chance: Right-middle area (third quarter)
            min_x = ctx.width / 2;
            max_x = ctx.width * 3 / 4;
        } else if(random_weight < 90) {
            // 15% chance: Left-middle area (second quarter)
            min_x = ctx.width / 4;
            max_x = ctx.width / 2;
        } else {
            // 10% chance: Far left area (first quarter) - very few stars
            min_x = 5;
            max_x = ctx.width / 4;
        }

        stars[i].x = min_x + (rng_next8(&rnd) % (max_x - min_x));
        stars[i].y = 5 + (rng_next8(&rnd) % (ctx.height - 10)); // FULL screen height
        stars[i].size = 1 + (rng_next8(&rnd) % 5); // Size 1-5
        stars[i].lifetime = (rng_next8(&rnd) % STAR_LIFETIME) + 60; // Random lifetime but at least 1 second
        stars[i].active = 1;
        stars[i].twinkle_frame = rng_next8(&rnd) % 60; // Random start phase
    }
}

void spawn_star(void) {
    // Find inactive star slot
    for(int i = 0; i < MAX_STARS; i++) {
        if(!stars[i].active) {
            // Generate random position with weighted distribution across full screen
            // More stars on the right, fewer on the left
            int random_weight = rng_next8(&rnd) % 100;
            int min_x, max_x;

            if(random_weight < 50) {
                // 50% chance: Far right area (last quarter of screen)
                min_x = ctx.width * 3 / 4;
                max_x = ctx.width - 5;
            } else if(random_weight < 75) {
                // 25% chance: Right-middle area (third quarter)
                min_x = ctx.width / 2;
                max_x = ctx.width * 3 / 4;
            } else if(random_weight < 90) {
                // 15% chance: Left-middle area (second quarter)
                min_x = ctx.width / 4;
                max_x = ctx.width / 2;
            } else {
                // 10% chance: Far left area (first quarter) - very few stars
                min_x = 5;
                max_x = ctx.width / 4;
            }

            stars[i].x = min_x + (rng_next8(&rnd) % (max_x - min_x));
            stars[i].y = 5 + (rng_next8(&rnd) % (ctx.height - 10)); // FULL screen height
            stars[i].size = 1 + (rng_next8(&rnd) % 5); // Size 1-5
            stars[i].lifetime = STAR_LIFETIME;
            stars[i].active = 1;
            stars[i].twinkle_frame = rng_next8(&rnd) % 60; // Random start phase
            break;
        }
    }
}

void draw_star(draw_ctx *ctx, int x, int y, int size, int twinkle) {
    if(size < 1 || size > 5) return;

    // Colors for different parts of star
    color center_color = 0xFFFFFFFF;  // White center
    color outer_color = 0xFF808080;   // Gray outer

    // Apply twinkle effect
    if(twinkle % 60 < 30) {
        center_color = 0xFFE0E0E0;
        outer_color = 0xFF606060;
    }

    if(size == 1) {
        // just a single pixel
        fb_fill_rect(ctx, x, y, 1, 1, center_color);
    }
    else if(size == 2) {
        // just solid 2x2
        fb_fill_rect(ctx, x, y, 2, 2, center_color);
    }
    else if(size == 3) {
        //  +
        // +#+
        //  +
        fb_fill_rect(ctx, x+1, y, 1, 1, outer_color);     // top
        fb_fill_rect(ctx, x, y+1, 1, 1, outer_color);     // left
        fb_fill_rect(ctx, x+1, y+1, 1, 1, center_color);  // center
        fb_fill_rect(ctx, x+2, y+1, 1, 1, outer_color);   // right
        fb_fill_rect(ctx, x+1, y+2, 1, 1, outer_color);   // bottom
    }
    else if(size == 4) {
        //  ##
        // ####
        // ####
        //  ##

        fb_fill_rect(ctx, x+1, y, 2, 1, center_color);
        fb_fill_rect(ctx, x, y+1, 4, 2, center_color);
        fb_fill_rect(ctx, x+1, y+3, 2, 1, center_color);
    }
    else if(size == 5) {

        //   +
        //  +#+
        // +###+
        //  +#+
        //   +
        //
        fb_fill_rect(ctx, x+2, y, 1, 1, outer_color);     // top

        fb_fill_rect(ctx, x+1, y+1, 1, 1, outer_color);   // row 2
        fb_fill_rect(ctx, x+2, y+1, 1, 1, center_color);
        fb_fill_rect(ctx, x+3, y+1, 1, 1, outer_color);

        fb_fill_rect(ctx, x, y+2, 1, 1, outer_color);     // row 3 (middle)
        fb_fill_rect(ctx, x+1, y+2, 3, 1, center_color);
        fb_fill_rect(ctx, x+4, y+2, 1, 1, outer_color);

        fb_fill_rect(ctx, x+1, y+3, 1, 1, outer_color);   // row 4
        fb_fill_rect(ctx, x+2, y+3, 1, 1, center_color);
        fb_fill_rect(ctx, x+3, y+3, 1, 1, outer_color);

        fb_fill_rect(ctx, x+2, y+4, 1, 1, outer_color);   // bottom
    }
    //these textures took me way too long
}

void update_stars(int frame) {
    // Spawn new star more frequently to keep 50 stars active
    if(frame % 10 == 0) { // Every 10 frames (more frequent)
        spawn_star(); // Always try to spawn when possible
    }

    // Update existing stars
    for(int i = 0; i < MAX_STARS; i++) {
        if(stars[i].active) {
            stars[i].lifetime--;
            stars[i].twinkle_frame++;

            // Remove star when lifetime expires
            if(stars[i].lifetime <= 0) {
                stars[i].active = 0;
            }
        }
    }
}

void draw_stars(draw_ctx *ctx) {
    for(int i = 0; i < MAX_STARS; i++) {
        if(stars[i].active) {
            // Smoother fade out effect - only in last 30 frames
            if(stars[i].lifetime < 30) {
                // More subtle fade - skip every other frame
                if(stars[i].lifetime % 2 == 0) {
                    continue;
                }
            }

            draw_star(ctx, stars[i].x, stars[i].y, stars[i].size, stars[i].twinkle_frame);
        }
    }
}
