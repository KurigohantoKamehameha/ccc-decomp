#include "game/mob_part.h"
#include "game/gfx_vertex.h"
#include "game/mob_layout.h"
#include "game/render_task_funcs.h"
#include "game/skill_icon_funcs.h"
#include "game/dialog_globals.h"

extern "C" {
extern void Gfx_DrawPoly(float, float, TexColorVertex *, int, int, int, int, int);

int RenderTask_DrawScreenFrame(MobLayout *mobLayout, MobPart *mobPart)
{
    TexColorVertex verts[4];
    if (mobPart->color.rgba[3] == 0) {
        return 1;
    }
    int layer = 0;
    unsigned int bgB, bgG, bgR;
    unsigned int brdB, brdG, brdR;
    if (mobPart->childOffsetY == 0) {
        bgB = 0xA0000;
        bgG = 0x600;
        bgR = 0x3;
        brdB = 0x820000;
        brdG = 0x8900;
        brdR = 0x13;
    } else {
        bgB = 0xA0000;
        bgG = 0x0;
        bgR = 0x8;
        brdB = 0x280000;
        brdG = 0x2800;
        brdR = 0xBC;
    }
    layer = mobLayout->layer;
    if (g_DialogWindowLayer >= 0) {
        layer = g_DialogWindowLayer;
    }
    int i;
    for (i = 0; i < 4; i++) {
        verts[i].u = 0.0f;
        verts[i].v = 0.0f;
        verts[i].z = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        verts[i].color =
            (((unsigned int)(int)((float)mobPart->color.rgba[3] * 204.0f / 255.0f) << 24) | bgB) | (bgG | bgR);
    }
    verts[0].x = 3.0f;
    verts[0].y = 3.0f;
    verts[1].x = 477.0f;
    verts[1].y = 3.0f;
    verts[2].x = 3.0f;
    verts[2].y = 269.0f;
    verts[3].x = 477.0f;
    verts[3].y = 269.0f;
    Gfx_DrawPoly(0.0f, 0.0f, verts, mobPart->blend, mobPart->flip, -1, layer, mobPart->priority);
    for (i = 0; i < 4; i++) {
        verts[i].color =
            (((unsigned int)(int)((float)mobPart->color.rgba[3] * 255.0f / 255.0f) << 24) | brdB) | (brdG | brdR);
    }
    verts[0].x = 0.0f;
    verts[0].y = 0.0f;
    verts[1].x = 3.0f;
    verts[1].y = 0.0f;
    verts[2].x = 0.0f;
    verts[2].y = 272.0f;
    verts[3].x = 3.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, verts, 0x100, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 3.0f;
    verts[0].y = 0.0f;
    verts[1].x = 477.0f;
    verts[1].y = 0.0f;
    verts[2].x = 3.0f;
    verts[2].y = 3.0f;
    verts[3].x = 477.0f;
    verts[3].y = 3.0f;
    Gfx_DrawPoly(0.0f, 0.0f, verts, 0x100, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 477.0f;
    verts[0].y = 0.0f;
    verts[1].x = 480.0f;
    verts[1].y = 0.0f;
    verts[2].x = 477.0f;
    verts[2].y = 272.0f;
    verts[3].x = 480.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, verts, 0x100, mobPart->flip, -1, layer, mobPart->priority);
    verts[0].x = 3.0f;
    verts[0].y = 269.0f;
    verts[1].x = 477.0f;
    verts[1].y = 269.0f;
    verts[2].x = 3.0f;
    verts[2].y = 272.0f;
    verts[3].x = 477.0f;
    verts[3].y = 272.0f;
    Gfx_DrawPoly(0.0f, 0.0f, verts, 0x100, mobPart->flip, -1, layer, mobPart->priority);
    void *skillIcon = (void *)SkillIcon_Get();
    if (skillIcon) {
        SkillIcon_RequestFromFrame((SkillIcon *)skillIcon);
    }
    return 1;
}
}
