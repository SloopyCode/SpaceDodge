#include "glb_vars.h"

particle_t particles[MAX_PARTICLES];

void init_particles(void) {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].active = 0;
    }
}

void spawn_explosion(int x, int y, color base_color) {
    int particles_spawned = 0;

    for(int i = 0; i < MAX_PARTICLES && particles_spawned < 15; i++) {
        if(!particles[i].active) {
            particles[i].x = x;
            particles[i].y = y;

            // Zufällige Geschwindigkeit in alle Richtungen
            particles[i].vx = (rng_next8(&rnd) % 7) - 3; // -3 bis +3
            particles[i].vy = (rng_next8(&rnd) % 7) - 3;

            // Mindestgeschwindigkeit sicherstellen
            if(particles[i].vx == 0 && particles[i].vy == 0) {
                particles[i].vx = 2;
            }

            particles[i].lifetime = 20 + (rng_next8(&rnd) % 10); // 20-30 frames
            particles[i].active = 1;

            // NUR GRAU - verschiedene Grautöne für Variation
            int gray_variant = rng_next8(&rnd) % 3;
            if(gray_variant == 0) {
                particles[i].col = 0xFF808080; // Mittelgrau
            } else if(gray_variant == 1) {
                particles[i].col = 0xFFA0A0A0; // Hellgrau
            } else {
                particles[i].col = 0xFF606060; // Dunkelgrau
            }

            particles_spawned++;
        }
    }
}

void update_particles(void) {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        if(particles[i].active) {
            // Position aktualisieren
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;

            // Schwerkraft simulieren (Partikel fallen langsam)
            particles[i].vy += 1;

            // Lifetime verringern
            particles[i].lifetime--;

            if(particles[i].lifetime <= 0) {
                particles[i].active = 0;
            }
        }
    }
}

void draw_particles(draw_ctx *ctx) {
    for(int i = 0; i < MAX_PARTICLES; i++) {
        if(particles[i].active) {
            // Fade-out Effekt basierend auf lifetime
            if(particles[i].lifetime < 10) {
                // Flackernder Fade-out
                if(particles[i].lifetime % 2 == 0) {
                    continue;
                }
            }

            // Partikel als 2x2 oder 3x3 Block zeichnen
            int size = (particles[i].lifetime > 15) ? 3 : 2;

            if(particles[i].x >= game_area.x &&
               particles[i].x < game_area.x + game_area.w &&
               particles[i].y >= game_area.y &&
               particles[i].y < game_area.y + game_area.h) {
                fb_fill_rect(ctx, particles[i].x, particles[i].y, size, size, particles[i].col);
            }
        }
    }
}
