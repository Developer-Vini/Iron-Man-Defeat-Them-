#include "../include/animation.h"
#include <stdio.h>
#include <string.h>

#define ANIMATION_FPS 30.0f
#define ANIMATIO_BLEND_TIME 0.6f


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
 
    anim.attackCombo[0] = findAnimation(&anim, "attack_light1");
    anim.attackCombo[1] = findAnimation(&anim, "attack_light2");
    anim.attackCombo[2] = findAnimation(&anim, "attack_stun2");
    anim.attackCombo[3] = findAnimation(&anim, "attack_light3");

    anim.comboStep = 0;
    anim.comboQueued = false;

    anim.current = anim.idle;
    anim.previous = anim.idle;
    anim.state = ANIM_IDLE;
    anim.previousFrame = 0.0f;
    anim.frameSpeed = ANIMATION_FPS;
    anim.blend = 1.0f;
    
    return anim;
}

static void setAnimation(Animator *anim, int index, AnimationState state){
    if(anim->current != index || anim->state != state){
        anim->previous = anim->current;
        anim->previousFrame = anim->frame;
        anim->current = index;
        anim->state = state;
        anim->blend = 0.0f;
        anim->frame = 0.0f;
    }
}
// eu deveria ter adicionado funcao para checar os erros akakka, enfim, deixa pra depois. Acho que isso vai da certo
void updateAnimator(Animator *anim, Model model, bool moving, bool running, bool jumpPressed, bool attackPressed, float deltaTime){
    if(anim == NULL || anim->list == NULL || anim->count <= 0 || anim->idle < 0) return;

    if(anim->current < 0 || anim->current >= anim->count){
        setAnimation(anim, anim->idle, ANIM_IDLE);
        anim->actionPlaying = false;
    }


    if(attackPressed && anim->actionPlaying && anim->state == ANIM_ATTACK && anim->comboStep < ATTACK_COMBO_LENGHT - 1){
        anim->comboQueued = true;
    }

    bool wasActionPlay = anim->actionPlaying;

    if(wasActionPlay){
        int actionFrames = getFrameCount(anim, anim->current);
        anim->frame += anim->frameSpeed * (anim->state == ANIM_ATTACK ? 1.4f : 1.0f) * deltaTime;
        if(actionFrames <= 0 || anim->frame >= (float)actionFrames){
            anim->actionPlaying = false;
            anim->frame = 0.0f;
            anim->frame = actionFrames > 0 ?(float)(actionFrames - 1) : 0.0f;
        }
    }

    if(!anim->actionPlaying){

        if(anim->comboQueued && anim->state == ANIM_ATTACK && anim->comboStep < ATTACK_COMBO_LENGHT - 1){
            anim->comboStep++;
            anim->comboQueued = false;
            setAnimation(anim, anim->attackCombo[anim->comboStep], ANIM_ATTACK);
            anim->actionPlaying = true;
        }else if(attackPressed){
            anim->comboStep = 0;
            anim->comboQueued = false;
            setAnimation(anim, anim->attackCombo[0], ANIM_ATTACK);
            anim->actionPlaying = true;
        }else{
            anim->comboStep = 0;
            anim->comboQueued = false;

            if(jumpPressed){
                setAnimation(anim, anim->jump, ANIM_JUMP);
                anim->actionPlaying = true;
            }else if(moving && running){
                setAnimation(anim, anim->run, ANIM_RUN);
            }else if(moving){
                setAnimation(anim, anim->walk, ANIM_WALK);
            }else{
                setAnimation(anim, anim->idle, ANIM_IDLE);
            }
        }
    }
    int frames = getFrameCount(anim, anim->current);
    if(frames <= 0){
        return;
    }

    if(!wasActionPlay){
        anim->frame += anim->frameSpeed * (anim->state == ANIM_ATTACK ? 1.4f : 1.0f) * deltaTime;
    }

    if(anim->actionPlaying){
        if(anim->frame >= (float)frames){
            anim->frame = (float)(frames - 1);
        }
    }else{
        while(anim->frame >= (float)frames){
            anim->frame -= (float)frames;
        }
    }

    if(anim->previous < 0 || anim->previous >= anim->count){
        anim->previous = anim->current;
        anim->previousFrame = anim->frame;
        anim->blend = 1.0f;
    }

    if(anim->blend < 1.0f){
        int previousFrames = getFrameCount(anim, anim->previous);
        if(previousFrames <= 0){
            anim->previous = anim->current;
            anim->previousFrame = anim->frame;
            anim->blend = 1.0f;
        }else{
            anim->blend += deltaTime / ANIMATIO_BLEND_TIME;
            if(anim->blend > 1.0f){
                anim->blend = 1.0f;
            }
        }
    }

    if(anim->blend < 1.0f){
        float blend = anim->blend * anim->blend * (3.0f - 2.0f * anim->blend);
        UpdateModelAnimationEx(model, anim->list[anim->previous], anim->previousFrame, anim->list[anim->current], anim->frame, blend);
    }else{
        UpdateModelAnimation(model, anim->list[anim->current], anim->frame);
    }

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
