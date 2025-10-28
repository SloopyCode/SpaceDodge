#include "glb_vars.h"
#include "resources/FONTS/font.h"
#include "resources/FONTS/bold_font.h"

void print_char(draw_ctx *ctx, int x, int y, unsigned char c, int scale, color col) {
    if(c >= 128) c = ' ';
    if(x < -100 || x > ctx->width + 100) return;
    if(y < -100 || y > ctx->height + 100) return;
    for(int row = 0; row < 8; row++) {
        unsigned char byte = font_8x8[c][row];
        int py = y + row * scale;
        if(py < 0) continue;
        if(py >= ctx->height) break;
        for(int col_bit = 0; col_bit < 8; col_bit++) {

            if(byte & (1 << (7 - col_bit))) {
                int px = x + col_bit * scale;
                if(px < 0) continue;
                if(px >= ctx->width) break;
                // ONE call
                if(px + scale <= ctx->width && py + scale <= ctx->height) {
                    fb_fill_rect(ctx, px, py, scale, scale, col);
                }
            }
        }
    }
}

void print(draw_ctx *ctx, char *text, int x, int y, int scale, color col) {
    int cur_x = x;
    int char_width = 8 * scale;
    int char_height = 8 * scale;
    int start_x = x;
    int chars_drawn = 0;

    while(*text && chars_drawn < 50) {
        if(*text == '\n') {
            cur_x = start_x;
            y += char_height;
            text++;
            continue;
        }

        if(cur_x > ctx->width + 100) break; // Way off screen
        if(y > ctx->height + 100) break;

        print_char(ctx, cur_x, y, (unsigned char)*text, scale, col);

        cur_x += char_width;
        text++;
        chars_drawn++;
    }
}

void print_bold_char(draw_ctx *ctx, int x, int y, unsigned char c, int scale, color col) {
    if (c >= 128) c = ' ';
    if (x < -100 || x > ctx->width + 100) return;
    if (y < -100 || y > ctx->height + 100) return;

    for (int row = 0; row < 12; row++) {
        // unsigned char byte = bold_font_12x12[c][row];
        unsigned char byte = font_8x12[c][row];

        int py = y + row * scale;
        if (py < 0) continue;
        if (py >= ctx->height) break;

        for (int col_bit = 0; col_bit < 6; col_bit++) {
            if (byte & (1 << col_bit)) {
                int px = x + col_bit * scale;
                if (px < 0) continue;
                if (px >= ctx->width) break;

                if (px + scale <= ctx->width && py + scale <= ctx->height) {
                    fb_fill_rect(ctx, px, py, scale, scale, col);
                }
            }
        }
    }
}

void print_bold(draw_ctx *ctx, char *text, int x, int y, int scale, color col) {
    int cur_x = x;
    int char_width = 12 * scale; // Bold font ist 6 breit
    int char_height = 12 * scale;
    int start_x = x;
    int chars_drawn = 0;

    while(*text && chars_drawn < 50) {
        if(*text == '\n') {
            cur_x = start_x;
            y += char_height;
            text++;
            continue;
        }

        if(cur_x > ctx->width + 100) break;
        if(y > ctx->height + 100) break;

        print_bold_char(ctx, cur_x, y, (unsigned char)*text, scale, col);

        cur_x += char_width;
        text++;
        chars_drawn++;
    }
}

int get_text_width(char *text, int scale) {
    if(!text) return 0;

    int width = 0;
    int max_width = 0;
    int char_width = 8 * scale;

    while(*text) {
        if(*text == '\n') {
            if(width > max_width) max_width = width;
            width = 0;
        } else {
            width += char_width;
        }
        text++;
    }

    return (width > max_width) ? width : max_width;
}

int get_text_height(char *text, int scale) {
    if(!text) return 0;

    int lines = 1;
    int char_height = 8 * scale;

    while(*text) {
        if(*text == '\n') lines++;
        text++;
    }
    return lines * char_height;
}
