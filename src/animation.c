#include "../include/animation.h"
#include <stdio.h>
#include <string.h>

#define ANIMATION_FPS 30.0f

static int findAnimation(const Animator *anim, const char *name){
    for(int i = 0; i < anim->count; i++){
        if(strcmp(anim->list[i].name, name)){
            return i;
        }
    }
    return 0;
}

Animator loadAnimator(const char *path){
    Animator anim = { 0 };
 
    anim.list = LoadModelAnimations(path, &anim.count);

    anim.idle = findAnimation(&anim, "idle");
    anim.walk = findAnimation(&anim, "fly_slow");
    anim.run  = findAnimation(&anim, "fly_fast");
    anim.jump = findAnimation(&anim, "jump_start");
    anim.attack = findAnimation(&anim, "attack_light1");

    anim.current = anim.idle;
    anim.state = ANIM_IDLE;
    anim.frameSpeed = ANIMATION_FPS;
    anim.blend = 1.0f;
    
    return anim;
}
void updateAnimator(Animator *anim, Model model, bool moving, bool running, float deltaTime){
    if(anim->count == 0) return;

    int next = anim->idle;
    if(moving) next = running ? anim->run : anim->walk;

    if(next != anim->current){
        anim->previous = anim->current;
        anim->previousFrame = anim->frame;
        anim->current = next;
        anim->frame = 0.0f;
        anim->blend = 0.0f;
    }

    anim->frame += 60.0f * deltaTime;

    while(anim->frame >= anim->list[anim->current].keyframeCount){
        anim->frame -= anim->list[anim->current].keyframeCount;
    }

    if(anim->blend < 1.0f){
        anim->blend += deltaTime / 0.2f;
        if(anim->blend > 1.0f) anim->blend = 1.0f;
        UpdateModelAnimationEx(model, anim->list[anim->previous], anim->previousFrame, anim->list[anim->current], anim->frame, anim->blend);
    }else{
        UpdateModelAnimation(model, anim->list[anim->current], (int)anim->frame);
    }
}

void unloadAnimator(Animator *anim){
    UnloadModelAnimations(anim->list, anim->count);
}
