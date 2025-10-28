#include "glb_vars.h"

void render_draw(rect r, color c) {
    fb_fill_rect(&ctx, r.x, r.y, r.w, r.h, c);
}

int collision_check(rect a, rect b) {
    return !(a.x + a.w <= b.x || a.x >= b.x + b.w || a.y + a.h <= b.y || a.y >= b.y + b.h);
}

void draw_game_field(void) {
    color border_color = 0xFFFF8000;

    // Score area at top (new)
    // Top border of score area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y - 100, game_area.x + game_area.w + 6, game_area.y - 100, border_color);
    // Left border of score area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y - 100, game_area.x - 7, game_area.y - 4, border_color);
    fb_draw_line(&ctx, game_area.x - 6, game_area.y - 100, game_area.x - 6, game_area.y - 4, border_color);
    // Right border of score area
    fb_draw_line(&ctx, game_area.x + game_area.w + 5, game_area.y - 100, game_area.x + game_area.w + 5, game_area.y - 4, border_color);
    fb_draw_line(&ctx, game_area.x + game_area.w + 6, game_area.y - 100, game_area.x + game_area.w + 6, game_area.y - 4, border_color);
    // Bottom border of score area (separator to game area)
    fb_draw_line(&ctx, game_area.x - 7, game_area.y - 4, game_area.x + game_area.w + 6, game_area.y - 4, border_color);

    // Main game area borders
    // Top line of game area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y - 3, game_area.x + game_area.w + 6, game_area.y - 3, border_color);
    // Bottom line of game area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y + game_area.h + 3, game_area.x + game_area.w + 6, game_area.y + game_area.h + 3, border_color);
    // Left side of game area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y - 3, game_area.x - 7, game_area.y + game_area.h + 3, border_color);
    fb_draw_line(&ctx, game_area.x - 6, game_area.y - 3, game_area.x - 6, game_area.y + game_area.h + 3, border_color);
    // Right side of game area
    fb_draw_line(&ctx, game_area.x + game_area.w + 5, game_area.y - 3, game_area.x + game_area.w + 5, game_area.y + game_area.h + 3, border_color);
    fb_draw_line(&ctx, game_area.x + game_area.w + 6, game_area.y - 3, game_area.x + game_area.w + 6, game_area.y + game_area.h + 3, border_color);

    // Level area at bottom (new)
    // Top border of level area (separator from game area)
    fb_draw_line(&ctx, game_area.x - 7, game_area.y + game_area.h + 4, game_area.x + game_area.w + 6, game_area.y + game_area.h + 4, border_color);
    // Left border of level area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y + game_area.h + 4, game_area.x - 7, game_area.y + game_area.h + 60, border_color);
    fb_draw_line(&ctx, game_area.x - 6, game_area.y + game_area.h + 4, game_area.x - 6, game_area.y + game_area.h + 60, border_color);
    // Right border of level area
    fb_draw_line(&ctx, game_area.x + game_area.w + 5, game_area.y + game_area.h + 4, game_area.x + game_area.w + 5, game_area.y + game_area.h + 60, border_color);
    fb_draw_line(&ctx, game_area.x + game_area.w + 6, game_area.y + game_area.h + 4, game_area.x + game_area.w + 6, game_area.y + game_area.h + 60, border_color);
    // Bottom border of level area
    fb_draw_line(&ctx, game_area.x - 7, game_area.y + game_area.h + 60, game_area.x + game_area.w + 6, game_area.y + game_area.h + 60, border_color);

    // Clear inside areas so there are no graphics bugs
    // Clear score area
    fb_fill_rect(&ctx, game_area.x - 5, game_area.y - 98, game_area.w + 8, 94, 0x00000000);
    // Clear game area
    fb_fill_rect(&ctx, game_area.x - 1, game_area.y - 1, game_area.w + 2, game_area.h + 2, 0x00000000);
    // Clear level area
    fb_fill_rect(&ctx, game_area.x - 5, game_area.y + game_area.h + 6, game_area.w + 8, 52, 0x00000000);
}

void draw_moving_border(int border_y) {
    int gap_width = SCALE * 3; // gap for the player
    int gap_start = (game_area.w - gap_width) / 2;

    // Only draw if border is actually visible and within game area bounds
    if(border_y >= game_area.y - SCALE * 2 && border_y < game_area.y + game_area.h - SCALE) {
        for(int x = 0; x < gap_start; x += SCALE) {
            for(int y = 0; y < SCALE * 2; y += SCALE) {
                // Make sure we don't draw outside game area
                int draw_y = border_y + y;
                if(draw_y >= game_area.y && draw_y < game_area.y + game_area.h) {
                    fb_fill_rect(&ctx, game_area.x + x, draw_y, SCALE-1, SCALE-1, 0xFFFF8000);
                }
            }
        }
        for(int x = gap_start + gap_width; x < game_area.w; x += SCALE) {
            for(int y = 0; y < SCALE * 2; y += SCALE) {
                // Make sure we don't draw outside game area
                int draw_y = border_y + y;
                if(draw_y >= game_area.y && draw_y < game_area.y + game_area.h) {
                    fb_fill_rect(&ctx, game_area.x + x, draw_y, SCALE-1, SCALE-1, 0xFFFF8000);
                }
            }
        }
    }
}

void update_border(int frame) {
    // Move border down every few frames
    if(frame % 8 == 0) { // Move every 8 frames for smooth movement
        border_y += SCALE;

        // Check if border has completely passed through game area
        // Border is considered done when its bottom edge is below game area
        if(border_y >= game_area.y + game_area.h) {
            border_active = 0; // Border is done moving
        }
    }
}

void int_to_string(int n, char *buffer) {
    char temp[16];
    int i = 0;
    if(n == 0) {
        buffer[0] = '0';
        buffer[1] = 0;
        return;
    }
    while(n > 0 && i < 15) {
        temp[i++] = '0' + (n % 10);
        n /= 10;
    }
    for(int j = 0; j < i; j++) {
        buffer[j] = temp[i - j - 1];
    }
    buffer[i] = 0;
}
