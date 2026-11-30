#include "../include/animation.h"
#include <stdio.h>
#include <string.h>

#define ANIMATION_FPS 30.0f

static int getFrameCount(const Animator *anim, int index){
    return anim->list[index].keyframeCount;
}

static int findAnimation(const Animator *anim, const char *name){
    for(int i = 0; i < anim->count; i++){
        if(strcmp(anim->list[i].name, name) == 0){
            return i;
        }
    }
    return -1;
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

static void setAnimation(Animator *anim, int index, AnimationState state){
    if(anim->current != index || anim->state != state){
        anim->current = index;
        anim->state = state;
        anim->frame = 0.0f;
    }
}
// eu deveria ter adicionado funcao para checar os erros akakka, enfim, deixa pra depois. Acho que isso vai da certo
void updateAnimator(Animator *anim, Model model, bool moving, bool running, bool jumpPressed, bool attackPressed, float deltaTime){
    if(anim->count == 0) return;

    if(anim->actionPlaying){
        int frames = getFrameCount(anim, anim->current);
        anim->frame += anim->frameSpeed * deltaTime;
        if(frames <= 0 || anim->frame >= (float)frames){
            anim->actionPlaying = false;
            anim->frame = 0.0f;
        }else{
            UpdateModelAnimation(model, anim->list[anim->current], (int)anim->frame);
            return;
        }
    }

    if(attackPressed){
        setAnimation(anim, anim->attack, ANIM_ATTACK);
        anim->actionPlaying = true;
    }else if(jumpPressed){
        setAnimation(anim, anim->jump, ANIM_JUMP);
        anim->actionPlaying = true;
    }else if(moving && running){
        setAnimation(anim, anim->run, ANIM_RUN);
    }else if(moving){
        setAnimation(anim, anim->walk, ANIM_WALK);
    }else{
        setAnimation(anim, anim->idle, ANIM_IDLE);
    }

    int frames = getFrameCount(anim, anim->current);
    if(frames <= 0){
        return;
    }

    anim->frame += anim->frameSpeed * deltaTime;

    if(anim->actionPlaying){
        if(anim->frame >= (float)frames){
            anim->frame = (float)(frames - 1);
        }
    }else{
        while(anim->frame >= (float)frames){
            anim->frame -= (float)frames;
        }
    }

    UpdateModelAnimation(model, anim->list[anim->current], (int)anim->frame);
}

void unloadAnimator(Animator *anim){
    if(anim == NULL){
        return;
    }
    if(anim->list != NULL &&  anim->count > 0){    
        UnloadModelAnimations(anim->list, anim->count);
    }

    anim->list = NULL;
    anim->count = 0;
}

