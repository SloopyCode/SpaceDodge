#ifndef ENEMY_H
#define ENEMY_H

static const unsigned char enemy_texture[10][10] = {
    {0,0,0,2,2,2,2,0,0,0},
    {0,2,2,2,2,2,2,2,2,0},
    {0,2,2,2,2,2,2,2,2,0},
    {2,2,2,2,2,2,2,2,2,2},
    {2,2,2,2,2,2,2,2,2,2},
    {2,2,2,2,2,2,2,2,2,2},
    {2,2,2,2,2,2,2,2,2,2},
    {0,2,2,2,2,2,2,2,2,0},
    {0,2,2,2,2,2,2,2,2,0},
    {0,0,0,2,2,2,2,0,0,0}
};

static const unsigned int enemy_colors[4] = {
    0x00000000,
    0xFFFF0000,  // red
    0xFF808080,
    0xFFFFFFFF
};

#endif
