#include "glb_vars.h"

int blink_frame = 0;

static int last_key = 0;
static int key_released = 1;

void handle_menu_state(int current_key, int frame) {
    update_stars(frame);
    fb_clear(&ctx, 0x00000000);
    draw_stars(&ctx);

    int title_offset = (frame / 40) % 2 == 0 ? 0 : 3;

    print_bold(&ctx, get_text("TITLE"), 50, 50 + title_offset, 4, 0xFFFFFFFF);
    print(&ctx, get_text("VERSION"), ctx.width-90, ctx.height-20, 1, 0xFFFFFFFF);

    int menu_y = 50 + (4*12) + 50;
    int menu_x = 80;

    blink_frame++;
    int blink = (blink_frame/20) % 2; //

    if(menu_selection==0) {
        if(blink) print(&ctx, "\x10", menu_x-30, menu_y, 2, 0xFFFF8000);
        print(&ctx, get_text("START_TEXT"), menu_x, menu_y, 2, 0xFFFF8000);
    } else print(&ctx, get_text("START_TEXT"), menu_x, menu_y, 2, 0xFFFFFFFF);

    menu_y += 40;
    if(menu_selection==1) {
        if(blink) print(&ctx, "\x10", menu_x-30, menu_y, 2, 0xFFFF8000);
        print(&ctx, get_text("LANGUAGE_TEXT"), menu_x, menu_y, 2, 0xFFFF8000);
        } else print(&ctx, get_text("LANGUAGE_TEXT"), menu_x, menu_y, 2, 0xFFFFFFFF);

    menu_y += 40;
    if(menu_selection==2) {
        if(blink) print(&ctx, "\x10", menu_x-30, menu_y, 2, 0xFFFF8000);
        print(&ctx, get_text("QUIT_TEXT"), menu_x, menu_y, 2, 0xFFFF8000);
    } else print(&ctx, get_text("QUIT_TEXT"), menu_x, menu_y, 2, 0xFFFFFFFF);

    // Input
    //
    if(current_key != last_key) {
        key_released = 1;
        last_key = current_key;
    }

    if(key_released && current_key != 0) {
        if(current_key == KEY_UP) {
            if(menu_selection>0) menu_selection--;
            key_released = 0;
        } else if(current_key == KEY_DOWN) {
            if(menu_selection<2) menu_selection++;
            key_released = 0;
        } else if(current_key == KEY_ENTER) {
            if(menu_selection == 0) {
                reset_screen();
                border_y = game_area.y - SCALE*4;
                border_active = 1;
                game_state = STATE_PLAYING;
            } else if(menu_selection == 1) {
                language_selection = get_current_language();
                game_state = STATE_LANGUAGE_MENU;
            } else if(menu_selection == 2) {
                halt(0);
            }
            key_released = 0;
        }
    }
}

void handle_language_menu_state(int current_key, int frame) {
    update_stars(frame);
    fb_clear(&ctx, 0x00000000);
    draw_stars(&ctx);

    int title_offset = (frame / 40) % 2 == 0 ? 0 : 3;

    print_bold(&ctx, get_text("LANGUAGE_TEXT"), 50, 50 + title_offset, 4, 0xFFFFFFFF);
    print(&ctx, get_text("VERSION"), ctx.width - 90, ctx.height - 20, 1, 0xFFFFFFFF);

    int menu_y = 50 + (4 * 12) + 50;
    int menu_x = 80;

    blink_frame++;
    int blink = (blink_frame / 20) % 2;

    // Liste aller verfügbaren Sprachen
    const char* languages[] = {
        "English",
        "Deutsch",
        //"Français"
    };

    const int num_languages = sizeof(languages) / sizeof(languages[0]);

    // lang menu with arrow (0x10;\x10)
    for (int i = 0; i < num_languages; i++) {
        if (language_selection == i) {
            if (blink) print(&ctx, "\x10", menu_x - 30, menu_y, 2, 0xFFFF8000);
            print(&ctx, languages[i], menu_x, menu_y, 2, 0xFFFF8000);
        } else {
            print(&ctx, languages[i], menu_x, menu_y, 2, 0xFFFFFFFF);
        }
        menu_y += 40;
    }

    // Input mit Debouncing
    if (current_key != last_key) {
        key_released = 1;
        last_key = current_key;
    }

    if (key_released && current_key != 0) {
        if (current_key == KEY_UP && language_selection > 0) {
            language_selection--;
            key_released = 0;
        } else if (current_key == KEY_DOWN && language_selection < num_languages - 1) {
            language_selection++;
            key_released = 0;
        } else if (current_key == KEY_ENTER) {
            set_language(language_selection);
            game_state = STATE_MENU;
            key_released = 0;
        } else if (current_key == KEY_ESC) {
            game_state = STATE_MENU;
            key_released = 0;
        }
    }
}

void handle_playing_state(keypress kp, int frame) {
    draw_game_field();

    // Update and draw moving border if active
    if(border_active) {
        update_border(frame);
        draw_moving_border(border_y);
    }

    update_particles();
    draw_particles(&ctx);

    for(int i = 0; i < BLOCKS; i++) {
        if(obstacles[i].active) {
            draw_enemy_texture(&ctx, obstacles[i].box.x, obstacles[i].box.y);
        }
    }

    draw_player_texture(&ctx, player.x, player.y);

    if(kp.keys[0] == KEY_LEFT && player.x > game_area.x) {
        player.x -= SCALE;
    } else if(kp.keys[0] == KEY_RIGHT && player.x < game_area.x + (GRID_W - 1) * SCALE) {
        player.x += SCALE;
    } else if(kp.keys[0] == KEY_ESC) {
        game_state = STATE_MENU;
        return;
    }

    // Only start spawning obstacles after border has passed
    if(!border_active) {
        handle_obstacles(frame);
    }

    char buffer[32];
    char level_buffer[16];

    int_to_string(score, buffer);
    int_to_string(level, level_buffer);

    // Score at the top (moved from bottom)
    int score_x = game_area.x;
    int score_y = game_area.y - 40;

    // Level at the bottom (moved from top)
    int level_x = game_area.x;
    int level_y = game_area.y + game_area.h + 20; // Below game area

    // Clear background for score text at top
    fb_fill_rect(&ctx, score_x, score_y, 200, 30, 0x00000000);

    // Draw Score at top
    print(&ctx, get_text("SCORE_TEXT"), score_x, score_y, 2, 0xFFFFFFFF);
    print(&ctx, ": ", score_x + get_text_width(get_text("SCORE_TEXT"), 2), score_y, 2, 0xFFFFFFFF);
    print(&ctx, buffer, score_x + get_text_width(get_text("SCORE_TEXT"), 2) + 16, score_y, 2, 0xFFFF8000);

    // Clear background for level text at bottom
    fb_fill_rect(&ctx, level_x, level_y, 200, 30, 0x00000000);

    // Draw Level at bottom
    print(&ctx, "Level: ", level_x, level_y, 2, 0xFFFFFFFF);
    print(&ctx, level_buffer, level_x + get_text_width("Level:", 2), level_y, 2, 0xFFFF8000);
}

void handle_dead_state(int frame) {
    char buffer[32];
    int_to_string(score, buffer);

    print_bold(&ctx, "You Died!", ctx.width/2 - 100, ctx.height/2-30, 3, 0xFFFFFFFF);
    print(&ctx, get_text("SCORE_TEXT"), ctx.width/2 - 100, ctx.height/2, 2, 0xFFFFFFFF);
    print(&ctx, ": ", ctx.width/2 - 100 + get_text_width(get_text("SCORE_TEXT"), 2), ctx.height/2, 2, 0xFFFFFFFF);
    print(&ctx, buffer, ctx.width/2 - 100 + get_text_width(get_text("SCORE_TEXT"), 2) + 16, ctx.height/2, 2, 0xFFFFFFFF);

    if(frame - death_frame > 180) {
        game_state = STATE_MENU;
        menu_selection = 0; // Reset selection
    }
}
