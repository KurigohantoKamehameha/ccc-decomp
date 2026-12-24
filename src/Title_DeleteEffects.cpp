#include "game/title_screen.h"
#ifdef __cplusplus
extern "C" {
#endif
int Effect_Delete(int);

void Title_DeleteEffects(Title *title)
{
    int temp_a0;
    int var_s2;
    void *var_s1;

    var_s2 = 5;
    var_s1 = ((void *)((signed char *)title + 0x14));
    do {
        Effect_Delete((*(int *)((char *)var_s1 + 0x74)));
        (*(int *)((char *)var_s1 + 0x74)) = 0;
        var_s2 -= 1;
        var_s1 = (void *)((signed char *)var_s1 - 4);
    } while (var_s2 >= 0);
    temp_a0 = title->startEffect;
    title->effectFrame = 0;
    if (temp_a0 != 0) {
        Effect_Delete(temp_a0);
        title->startEffect = 0;
    }
}

#ifdef __cplusplus
}
#endif
