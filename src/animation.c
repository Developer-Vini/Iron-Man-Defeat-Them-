#include "../include/animation.h"

static int findAnimation(const Animator *anim, const char *name){
    for(int i = 0; i < anim->count; i++){
        if(TextIsEqual(anim->list[i].name, name)){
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

    anim.current = anim.previous = anim.idle;
    anim.blend = 1.0f;
    
    return anim;
}