#include "glb_vars.h"
#include "TEXTURES/enemy.h"
//#include "TEXTURES/arrow.h"
#include "TEXTURES/player.h"

void draw_enemy_texture(draw_ctx *ctx, int x, int y) {
    // scaling to 20x20
    for(int texture_row = 0; texture_row < 10; texture_row++) {
        for(int texture_col = 0; texture_col < 10; texture_col++) {
            unsigned char color_index = enemy_texture[texture_row][texture_col];

            // transparent = 0
            if(color_index == 0) continue;
            if(color_index >= 5) continue;

            unsigned int color = enemy_colors[color_index];
            int scale_factor = SCALE / 10; //so we can set every pixel to 2x2 it looks better

            for(int sy = 0; sy < scale_factor; sy++) {
                for(int sx = 0; sx < scale_factor; sx++) {
                    int px = x + texture_col * scale_factor + sx;
                    int py = y + texture_row * scale_factor + sy;

                    // Bounds check for each pixel
                    if(px >= 0 && px < ctx->width && py >= 0 && py < ctx->height) {
                        fb_fill_rect(ctx, px, py, 1, 1, color);
                    }
                }
            }
        }
    }
}

/*
void draw_arrow_texture(draw_ctx *ctx, int x, int y, int scale, color col) {
    if(x < -100 || x > ctx->width + 100) return;
    if(y < -100 || y > ctx->height + 100) return;

    for(int row = 0; row < 8; row++) {
        for(int col_bit = 0; col_bit < 8; col_bit++) {
            if(arrow_texture[row] [col_bit] == 1) {
                int px = x + col_bit * scale;
                int py = y + row * scale;

                if(px < 0 || py < 0) continue;
                if(px + scale > ctx->width || py + scale > ctx->height) continue;

                // idk why but not all pixel are really completely filled
                for(int sy = 0; sy < scale; sy++) {
                    for(int sx = 0; sx < scale; sx++) {
                        if(px + sx < ctx->width && py + sy < ctx->height) {
                            fb_fill_rect(ctx, px + sx, py + sy, 1, 1, col);
                        }
                    }
                }
            }
        }
    }
}
*/ // i switch to the arrow icon from the custom font its just easier and there are less bugs with it

void draw_player_texture(draw_ctx *ctx, int x, int y) {
    // scaling to 20x20
    for(int texture_row = 0; texture_row < 10; texture_row++) {
        for(int texture_col = 0; texture_col < 12; texture_col++) {
            unsigned char color_index = player_texture[texture_row][texture_col];

            // transparent = 0
            if(color_index == 0) continue;
            if(color_index >= 5) continue;

            unsigned int color = player_colors[color_index];
            int scale_factor = SCALE / 10; //so we can set every pixel to 2x2 it looks better

            for(int sy = 0; sy < scale_factor; sy++) {
                for(int sx = 0; sx < scale_factor; sx++) {
                    int px = x + texture_col * scale_factor + sx;
                    int py = y + texture_row * scale_factor + sy;

                    // Bounds check for each pixel
                    if(px >= 0 && px < ctx->width && py >= 0 && py < ctx->height) {
                        fb_fill_rect(ctx, px, py, 1, 1, color);
                    }
                }
            }
        }
    }
}
