#ifndef G_H
#define G_H

#include "syscalls/syscalls.h"
#include "input_keycodes.h"
#include "math/math.h"
#include "std/std.h"

#define SCALE 20
#define GRID_W 25
#define GRID_H 15
#define BLOCKS 10
//#define MAX_STARS 100
#define BLOCK_DELAY 5
#define MAX_PARTICLES 50

#define UI_ARROW_COLOR 0xFFFF8000

typedef struct {
    int x, y;
    int active;
} mb_t;

typedef struct {
    int32_t x,y;
    int32_t w,h;
} rect;

typedef struct {
    rect box;
    int active;
    int speed; // Geschwindigkeit: 1 = langsam, 2 = mittel, 3 = schnell
} obs_t;

typedef struct {
    int x, y;
    int vx, vy; // Geschwindigkeit
    int lifetime;
    int active;
    color col;
} particle_t;

typedef enum {
    STATE_MENU,
    STATE_LANGUAGE_MENU,
    STATE_PLAYING,
    STATE_DEAD
} gs_t;

// Glb vars
extern draw_ctx ctx;
extern rect player;
extern obs_t obstacles[BLOCKS];
extern particle_t particles[MAX_PARTICLES];
extern rng_t rnd;
extern int score;
extern int level;
extern int border_y;
extern bool border_active;
extern rect game_area;
extern gs_t game_state;
extern int death_frame;
extern int menu_selection;
extern int language_selection;
//extern int blink_frame = 0;

void render_draw(rect r, color c);
int collision_check(rect a, rect b);
void reset_screen(void);
void reset_moving_background(void);
void init_stars(void);
void update_stars(int frame);
void draw_stars(draw_ctx *ctx);
void int_to_string(int n, char *buffer);
void draw_game_field(void);
void draw_moving_border(int border_y);
void update_border(int frame);
void handle_obstacles(int frame);
void draw_moving_area(int frame);
void update_moving_background(int frame);

void print(draw_ctx *ctx, char *text, int x, int y, int scale, color col);
void print_char(draw_ctx *ctx, int x, int y, unsigned char c, int scale, color col);
void print_bold(draw_ctx *ctx, char *text, int x, int y, int scale, color col);
int get_text_width(char *text, int scale);
int get_text_height(char *text, int scale);
int get_bold_text_width(char *text, int scale);

// Particle system
void init_particles(void);
void spawn_explosion(int x, int y, color base_color);
void update_particles(void);
void draw_particles(draw_ctx *ctx);

// Texture
void draw_enemy_texture(draw_ctx *ctx, int x, int y);
void draw_arrow_texture(draw_ctx *ctx, int x, int y, int scale, color col);
void draw_player_texture(draw_ctx *ctx, int x, int y);

// Language which i will upgrade
void init_language_system(void);
char* get_text(const char* key);
int get_current_language(void);
void set_language(int lang_id);

// Game state functions
void handle_menu_state(int current_key, int frame);
void handle_language_menu_state(int current_key, int frame);
void handle_playing_state(keypress kp, int frame);
void handle_dead_state(int frame);

#endif
