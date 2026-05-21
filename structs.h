#pragma once
#include<stdio.h>
#include<vector>
#include<condition_variable>

struct position
{
    int16_t _x_pos;
    int16_t _y_pos;
};

struct velocity 
{
    int16_t _x_vel;
    int16_t _y_vel;
};

struct animation
{
    uint8_t _animation_state;
    uint8_t _animation_type;
    uint8_t _flags;
};

struct Hitbox 
{
    int16_t x_offset;
    int16_t y_offset;
    uint16_t width;
    uint16_t height;
};

struct AttackFrameData 
{
    uint8_t total_duration;
    uint8_t active_start_frame;
    uint8_t active_end_frame;
    Hitbox strike_box;
    uint8_t damage;
    uint8_t hitstun;
};

enum PlayerState : uint8_t
{
    IDLE,
    WALKING,
    JUMPING,
    BLOCKING,
    CROUCHING, // <-- New State
    ATTACKING,
    HITSTUN
};

enum attack_type : uint8_t 
{
    ATTACK_LIGHT_PUNCH,
    ATTACK_HEAVY_PUNCH,
    ATTACK_LIGHT_KICK,
    ATTACK_HEAVY,       // <-- J + K
    ATTACK_DASH_PUNCH,  // <-- Dash + J
    ATTACK_AIR_PUNCH,

    ATTACK_OVERHEAD,
    ATTACK_LOW,

    ATTACK_SPECIAL_1, // ATTACK_QUARTER_CIRCLE_FRONT
    ATTACK_SPECIAL_2, // ATTACK_QUARTER_CIRCLE_BACK
    ATTACK_SPECIAL_3, // front down down+front 
    ATTACK_SPECIAL_4, // back down down+back
    BLOCK,
    ATTACK_NONE,
};

