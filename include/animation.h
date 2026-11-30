#ifndef ANIMATION_H
#define ANIMATION_H

#include "libs/raylib.h"
#define ATTACK_COMBO_LENGHT 4

typedef enum {
    ANIM_IDLE,
    ANIM_WALK,
    ANIM_RUN,
    ANIM_JUMP,
    ANIM_ATTACK
}AnimationState;

typedef struct{
    ModelAnimation *list;
    int count;
    float frame;
    int previousFrame;
    int current, previous;
    float blend;
    AnimationState state;
    bool actionPlaying;
    float frameSpeed;
    int idle, walk, run, jump, attack;
    int attackCombo[ATTACK_COMBO_LENGHT];
    int comboStep;
    bool comboQueued;
} Animator;

Animator loadAnimator(const char *path);
void unloadAnimator(Animator *anim);
void updateAnimator(Animator *anim, Model model, bool moving, bool running, bool jumpPressed, bool attackPressed, float deltaTime);
 

#endif