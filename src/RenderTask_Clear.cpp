#include "game/render_task_funcs.h"
#include "game/vfpu_funcs.h"

#ifdef __cplusplus
extern "C" {
#endif
void RenderTask_Clear(void *renderTask)
{
    int var_t0;
    void *var_a1;
    void *var_a2;
    void *var_a3;

    (*(int *)((char *)renderTask + 0)) = 0;
    (*(int *)((char *)renderTask + 4)) = -1;
    (*(int *)((char *)renderTask + 8)) = 0;
    (*(int *)((char *)renderTask + 0x184)) = -1;
    (*(int *)((char *)renderTask + 0x190)) = 0;
    (*(int *)((char *)renderTask + 0x14)) = -1;
    (*(int *)((char *)renderTask + 0x18)) = 0;
    (*(int *)((char *)renderTask + 0x20)) = -1;
    (*(int *)((char *)renderTask + 0x10)) = 0;
    (*(int *)((char *)renderTask + 0x24)) = 0;
    (*(int *)((char *)renderTask + 0x28)) = 0;
    (*(int *)((char *)renderTask + 0x2C)) = 0;
    (*(int *)((char *)renderTask + 0x30)) = 0;
    (*(int *)((char *)renderTask + 0x1C)) = 0;
    (*(int *)((char *)renderTask + 0xC)) = 0;
    var_t0 = 0;
    var_a3 = renderTask;
    var_a2 = renderTask;
    var_a1 = renderTask;
    do {
        (*(int *)((char *)var_a3 + 0x48)) = 0;
        (*(float *)((char *)var_a3 + 0x34)) = 0.0f;
        (*(float *)((char *)var_a3 + 0x38)) = 0.0f;
        (*(int *)((char *)var_a2 + 0xA4)) = 0;
        (*(float *)((char *)var_a2 + 0x94)) = 100.0f;
        (*(float *)((char *)var_a2 + 0x98)) = 100.0f;
        (*(int *)((char *)var_a2 + 0xF8)) = 0;
        (*(float *)((char *)var_a2 + 0xE8)) = 0.0f;
        (*(float *)((char *)var_a2 + 0xEC)) = 0.0f;
        (*(int *)((char *)var_a1 + 0x150)) = 0;
        var_t0 += 1;
        var_a3 = (void *)((signed char *)var_a3 + 0x20);
        var_a2 = (void *)((signed char *)var_a2 + 0x1C);
        var_a1 = (void *)((signed char *)var_a1 + 0x18);
    } while (var_t0 < 3);
    Vfpu_Mat4Identity(((void *)((signed char *)renderTask + 0x1A0)));
}

#ifdef __cplusplus
}
#endif
