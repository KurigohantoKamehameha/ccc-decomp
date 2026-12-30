#include "game/model.h"
#include "game/mob.h"
#include "game/gfx_funcs.h"
#include "game/array_funcs.h"
#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/area_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/battle_effect_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/blink_funcs.h"
#include "game/box_funcs.h"
#include "game/camera_globals.h"
#include "game/chara_funcs.h"
#include "game/costume.h"
#include "game/costume_color_funcs.h"
#include "game/costume_palettes.h"
#include "game/costume_palettes_funcs.h"
#include "game/event_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene.h"
#include "game/game_camera_funcs.h"
#include "game/light_box.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_funcs.h"
#include "game/psp_funcs.h"
#include "game/rng.h"
#include "game/shadow_funcs.h"
#include "game/tex_ref.h"
#include "game/texture.h"
#include "game/types.h"
#include "game/vfpu_funcs.h"

extern "C" {
extern const double g_BlobShadowDivisor;
extern int g_FaceShapeNames[4];
extern int g_FacePartsShapeNames[4];
extern float g_BlinkLeftAngle;
extern float g_BlinkRightAngle;
extern const ColorPair g_GlassColors[1];
extern const ColorPair g_FemalePantsColors0[1];
extern const ColorPair g_FemaleLegColors0[1];
extern const ColorPair g_FemaleLegAltColors0[1];
extern const ColorPair g_FemalePantsColors1[1];
extern const ColorPair g_FemaleLegColors1[1];
extern const ColorPair g_FemaleLegAltColors1[1];
extern const ColorPair g_FemalePantsColors2[1];
extern const ColorPair g_FemalePantsColors3[1];
extern const ColorPair g_FemaleLegColors3[1];
extern const ColorPair g_FemaleLegAltColors3[1];
extern const ColorPair g_FemalePantsColors4[1];
extern const ColorPair g_FemaleLegColors4[1];
extern const ColorPair g_FemaleLegAltColors4[1];
extern const ColorPair g_MaleHandColors1[1];
extern const ColorPair g_MaleHandColors2[1];
extern const ColorPair g_MaleHandColors3[1];
extern const ColorPair g_MaleHandColors4[1];
extern char s_glass[1], s_hand[1], s_pants[1], s_weapon_00Shape[1], s_weapon_01Shape[1], s_weapon_02Shape[1],
    s_weapon_03Shape[1], s_weapon_04Shape[1], s_weapon_05Shape[1], s_weapon_06Shape[1], s_hair_aShape[1],
    s_hair_bShape[1], s_hair_cShape[1], s_hiShape[], s_leg[1];
extern const char s_L_hand_pShape[1], s_R_hand_pShape[1], s_L_hand_gShape[1], s_R_hand_gShape[1], s_L_hand_aShape[1],
    s_R_hand_aShape[1], s_L_hand_bShape[1], s_R_hand_bShape[1], s_cheekShape[1], s_glassShape[1], s_eye[1], s_ankle[1];
}

inline void *operator new(unsigned int size)
{
    return Mem_New(size);
}

struct NewCostumePalettes : CostumePalettes {
    NewCostumePalettes() { CostumePalettes_Ctor(this); }
};

void Actor_InitCostume(Actor *actor, int mode, int ankle, int second, int pants, int glassColor, int legColor,
    int accessory, int accessoryArg)
{
    switch (mode) {
    case 0:
        actor->costumePack = new NewCostumePalettes;
        Actor_SetCostumeTextures(actor, ankle, second);
        Actor_SetColorIds(actor, glassColor, legColor);
        Actor_SetAccessoryFlags(actor, accessory, accessoryArg);
        Actor_ApplyGlassColor(glassColor, actor);
        Actor_ApplyLegColor(legColor, actor);
        break;
    case 1:
        actor->costumePack = new NewCostumePalettes;
        Actor_SetCostumeTextures3(actor, ankle, second, pants);
        Actor_SetColorIds(actor, glassColor, legColor);
        Actor_SetAccessoryFlags(actor, accessory, accessoryArg);
        Actor_ApplyGlassColor(glassColor, actor);
        Actor_ApplyLegColor(legColor, actor);
        break;
    }
    if (actor->modelVariant >= 2 && actor->modelVariant < 4)
        Chara_SetDeathTextures(actor->textures, 0);
}

void Actor_FreeCostumePalettes(Actor *actor, int mode)
{
    switch (mode) {
    case 0:
    case 1:
        if (actor->costumePack) {
            CostumePalettes_Dtor(actor->costumePack, 3);
            actor->costumePack = 0;
        }
        break;
    }
}

void Actor_DrawBlobShadow(Actor *actor, int setState, float y)
{
    int color = 0xFF502800;
    int area = -1;
    int battleField = BattleEffect_GetFieldId();
    if (battleField >= 0)
        area = battleField;
    else {
        FieldScene *field = (FieldScene *)Field_Get();
        if (field)
            area = field->areaId;
    }
    int areaColor = Area_GetColor(area);
    int none = -1;
    if (areaColor == none)
        return;
    if (areaColor)
        color = areaColor;
    int status = 0;
    Vec3WA position;
    Mat4A matrix;
    if (setState) {
        status = (int)sceGuGetAllStatus();
        sceGuDisable(9);
        sceGuDisable(5);
        sceGuBlendFunc(0, 2, 3, 0, 0);
        sceGuTexFunc(0, 1);
        sceGuSetStatus(7, 0);
        sceGuEnable(1);
        sceGuDepthMask(1);
        Vfpu_Mat4Identity(&matrix);
        sceGuSetMatrix(2, &matrix);
        sceGuAmbient((int *)-1);
    }
    Model_GetWorldMatrixById(&actor->model, 0, &matrix);
    position.x = matrix.m[12];
    position.y = y;
    position.z = matrix.m[14];
    position.y += 0.01f;
    int alpha = (float)(unsigned int)((color >> 24) & 0xFF) * ((float)actor->model.alpha / 255.0f);
    int faded = (alpha & 0xFF) << 24 | ((color >> 16) & 0xFF) << 16 | ((color >> 8) & 0xFF) << 8 | (color & 0xFF);
    Gfx_DrawDisc(0, (Vec3 *)&position, 12, faded, 0, actor->settings->radius * 0.5f / g_BlobShadowDivisor);
    if (setState)
        sceGuSetAllStatus((void *)status);
}

void Actor_MakeGray(Actor *actor)
{
    Model *model = &actor->model;
    int count = Model_GetTextureCount(model);
    int i = 0;
    for (; i < count; ++i)
        Model_MakePaletteGray(model, i);

    ActorTextures *set = (ActorTextures *)actor->textureSet;
    if (set) {
        int j;
        int count = set->count;
        for (j = 0; j < count; ++j) {
            Texture *texture = (Texture *)(((TexRef *)((ActorTextures *)actor->textureSet)->textures)[j].texture);
            if (texture && texture->palette) {
                Palette *palette = texture->palette;
                int kind = Palette_GetKind(palette);
                int format = Palette_GetFormat(texture->palette);
                Palette_ToGray((void *)kind, (void *)format, (int)texture->palette->colors);
            }
        }
    }
}

void Actor_MakeSepia(Actor *actor)
{
    Model *model = &actor->model;
    int count = Model_GetTextureCount(model);
    int i = 0;
    for (; i < count; ++i)
        Model_MakePaletteSepia(model, i);

    ActorTextures *set = (ActorTextures *)actor->textureSet;
    if (set) {
        int j;
        int count = set->count;
        for (j = 0; j < count; ++j) {
            Texture *texture = (Texture *)(((TexRef *)((ActorTextures *)actor->textureSet)->textures)[j].texture);
            if (texture && texture->palette) {
                Palette *palette = texture->palette;
                int kind = Palette_GetKind(palette);
                int format = Palette_GetFormat(texture->palette);
                Palette_ToSepia(kind, format, (int)texture->palette->colors);
            }
        }
    }
}

void Actor_SetGlassColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_glass);
    if (index < 0)
        return;
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    for (i = 0; i < count; ++i)
        Palette_SetColor(kind, format, texture->palette->colors, i, colors[i].r, colors[i].g, colors[i].b, colors[i].a);
}

void Actor_SetHandColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_hand);
    if (index < 0)
        return;
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    for (i = 0; i < count; ++i)
        Palette_SetColor(kind, format, texture->palette->colors, i, colors[i].r, colors[i].g, colors[i].b, colors[i].a);
}

void Actor_SetPantsColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_pants);
    if (index < 0)
        return;
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    for (i = 0; i < count; ++i)
        Palette_SetColor(kind, format, texture->palette->colors, i, colors[i].r, colors[i].g, colors[i].b, colors[i].a);
}

void Actor_StartFade(Actor *actor, int state, int color, int length)
{
    actor->fade.state = state;
    actor->fade.from.v = actor->fade.cur.v;
    actor->fade.to.v = color;
    actor->fade.length = length;
    actor->fade.time = 0;
}

void Actor_StartFadeFrom(Actor *actor, int state, int from, int to, int length)
{
    actor->fade.state = state;
    actor->fade.from.v = from;
    actor->fade.to.v = to;
    actor->fade.length = length;
    actor->fade.time = 0;
}

float Actor_GetFadeRate(Actor *actor)
{
    if (actor->fade.state == 0)
        return 1.0f;
    if (actor->fade.length == 0)
        return 1.0f;
    return (float)(actor->fade.time / actor->fade.length);
}

inline void StepFade(ActorFade &fade)
{
    if (fade.state != 0 && fade.state == 1) {
        int t = fade.time + 1;
        fade.time = t;
        if (t < fade.length) {
            int n = fade.length * t;
            if (n > 0) {
                float f = n;
                fade.cur.c.r = (int)(fade.from.c.r + (fade.to.c.r - fade.from.c.r) / (float)f);
                fade.cur.c.g = (int)(fade.from.c.g + (fade.to.c.g - fade.from.c.g) / (float)f);
                fade.cur.c.b = (int)(fade.from.c.b + (fade.to.c.b - fade.from.c.b) / (float)f);
                fade.cur.c.a = (int)(fade.from.c.a + (fade.to.c.a - fade.from.c.a) / (float)f);
            }
        } else {
            fade.cur.v = fade.to.v;
        }
    }
}

void Actor_UpdateFade(Actor *actor)
{
    StepFade(actor->fade);
    if (actor->fade.state == 1) {
        actor->model.alpha = (int)(actor->fade.cur.c.a / 255.0f * (1.0f - actor->fadeStep / 5.0f) * 255.0f);
        actor->model.flags |= MODEL_ALPHA_SET;
        if (actor->fade.time >= actor->fade.length)
            actor->fade.state = 0;
    }
    Actor_UpdatePartFades(actor);
}

void Actor_ClearInvisible(Actor *actor)
{
    if (actor->stateFlags & ACTOR_STATE_INVISIBLE) {
        Actor_StartFade(actor, 0, 0xFFFFFFFF, 0);
        actor->model.alpha = 255;
        actor->model.flags |= MODEL_ALPHA_SET;
        actor->stateFlags &= ~ACTOR_STATE_INVISIBLE;
    }
}

void Actor_SetHands(Actor *actor, int side, int shape, unsigned char hide)
{
    const char *names[8] = {s_L_hand_pShape, s_R_hand_pShape, s_L_hand_gShape, s_R_hand_gShape, s_L_hand_aShape,
        s_R_hand_aShape, s_L_hand_bShape, s_R_hand_bShape};
    for (int i = 0; i < 4; ++i)
        Model_ShowMesh(&actor->model, names[i * 2 + side], 0);
    if (!hide) {
        int index = shape * 2 + side;
        if (index >= 0 && (unsigned int)index < 8)
            Model_ShowMesh(&actor->model, names[shape * 2 + side], 1);
    }
}

void Actor_ShowWeapon(Actor *actor, int weapon, int show)
{
    char *names[7] = {s_weapon_00Shape, s_weapon_01Shape, s_weapon_02Shape, s_weapon_03Shape, s_weapon_04Shape,
        s_weapon_05Shape, s_weapon_06Shape};
    if ((unsigned int)weapon < 7)
        Model_ShowMesh(&actor->model, names[weapon], (show != 0) & 0xFF);
}

template <int *names> inline void ShowOnly(Model *model, int shape)
{
    if (Model_FindMesh((int)model, (char *)names[shape])) {
        for (int i = 0; i < 4; i++) {
            if (i != shape)
                Model_ShowMesh(model, (const char *)names[i], 0);
        }
        Model_ShowMesh(model, (const char *)names[shape], 1);
    }
}

void Actor_SelectFace(Actor *actor, int shape)
{
    if (shape >= 0 && shape < 4) {
        ShowOnly<g_FaceShapeNames>(&actor->model, shape);
        ShowOnly<g_FacePartsShapeNames>(&actor->model, shape);
    }
}

void Actor_ShowCheek(Actor *actor, int show)
{
    Model_ShowMesh(&actor->model, s_cheekShape, (show != 0) & 0xFF);
}

void Actor_SetBlinkMode(Actor *actor, int hiMode)
{
    actor->hiShape = -1;
    actor->hiMode = hiMode;
    actor->hiStep = 0;
    actor->hiWait = 0;
    actor->hiAgain = 0;
    actor->blinkApplied = 0;
}

void Actor_UpdateBlink(Actor *actor)
{
    if (actor->settings) {
        unsigned int flags = actor->settings->flags;
        if (flags & ACTOR_SETTING_TEXTURE_SET) {
            Actor_BlinkTexture(actor);
        } else if (flags & ACTOR_SETTING_BLINK_BONE) {
            Actor_BlinkBone(actor);
        } else if (flags & ACTOR_SETTING_BLINK_SHAPE) {
            Actor_BlinkShape(actor);
        }
    }
}

void Actor_ShowGlasses(Actor *actor, int show)
{
    Model_ShowMesh(&actor->model, s_glassShape, (show != 0) & 0xFF);
}

void Actor_UpdateFace(Actor *actor)
{
    Actor_UpdateBlink(actor);
    Actor_UpdateFaceTextures(actor);
    Actor_UpdateAnimPaks(actor);
}

void Actor_SetHair(Actor *actor, unsigned int index, int show)
{
    char *names[3] = {s_hair_aShape, s_hair_bShape, s_hair_cShape};
    if (index < 3)
        Model_ShowMesh(&actor->model, names[index], (show != 0) & 0xFF);
}

void Actor_SetEyeTexture(Actor *actor, int current)
{
    actor->eyeTextures.current = current;
}

void Actor_SetMouthTexture(Actor *actor, int current)
{
    actor->mouthTextures.current = current;
}

void Actor_UpdateFaceTextures(Actor *actor)
{
    int eye = actor->eyeTextures.current;
    Model *model = &actor->model;
    int mouth;

    if (eye >= 0 && eye < actor->eyeTextures.count) {
        int open;
        Model_ReplaceTexture(model, (char *)s_eye, (TexRef *)actor->eyeTextures.textures + eye);
        open = 1;
        if (eye != 0)
            open = 0;
        Actor_UpdateHiShape(actor, open);
    }
    mouth = actor->mouthTextures.current;
    if (mouth >= 0 && mouth < actor->mouthTextures.count)
        Model_ReplaceTexture(model, "mouth", (TexRef *)actor->mouthTextures.textures + mouth);
    else
        Model_RestoreTexture(model, "mouth");
}

void Actor_UpdateHiShape(Actor *actor, int shown)
{
    if (!actor->hiShapeShown)
        Model_ShowMesh(&actor->model, s_hiShape, (shown == 1) & 0xFF);
}

void Actor_SetHiShape(Actor *actor, int shown)
{
    actor->hiShapeShown = shown == 1;
    if (actor->hiShapeShown)
        Model_ShowMesh(&actor->model, s_hiShape, 0);
}

void Actor_SetCostumeTextures(Actor *actor, int current, int part1)
{
    if (current >= 0 && current < 5)
        actor->costumeTextures.current = current;
    if (part1 >= 0 && part1 < 5)
        actor->costumeTextures.part1 = part1;
    actor->costumeTextures.part2 = -1;
    Actor_ApplyCostumeTextures(actor);
}

void Actor_SetCostumeTextures3(Actor *actor, int current, int part1, int part2)
{
    if (current >= 0 && current < 5)
        actor->costumeTextures.current = current;
    if (part1 >= 0 && part1 < 5)
        actor->costumeTextures.part1 = part1;
    if (part2 >= 0 && part2 < 6)
        actor->costumeTextures.part2 = part2;
    Actor_ApplyCostumeTextures(actor);
}

void Actor_SetColorIds(Actor *actor, int first, int second)
{
    actor->glassColorId = first;
    actor->legColorId = second;
}

void Actor_SetAccessoryFlags(Actor *actor, int flags, int arg)
{
    actor->accessoryFlags = flags;
    actor->accessoryArg = arg;
    if (flags & 1)
        Actor_ShowGlasses(actor, 1);
    else
        Actor_ShowGlasses(actor, 0);
}

int Actor_GetCostumePart0(Actor *actor)
{
    return actor->costumeTextures.current;
}

int Actor_GetMaleCostumePart1(Actor *actor)
{
    return actor->costumeTextures.part1;
}

int Actor_GetFemaleCostumePart1(Actor *actor)
{
    return actor->costumeTextures.part1;
}

int Actor_GetCostumePart2(Actor *actor)
{
    return actor->costumeTextures.part2;
}

int Actor_GetGlassColorId(Actor *actor)
{
    return actor->glassColorId;
}

int Actor_GetLegColorId(Actor *actor)
{
    return actor->legColorId;
}

int Actor_GetAccessoryFlags(Actor *actor)
{
    return actor->accessoryFlags;
}

void Actor_ShowShape(Actor *actor, const char *name, int show)
{
    if (!name)
        return;
    Model_ShowMesh(&actor->model, name, (show != 0) & 0xFF);
}

void Actor_SetShapeEnabled(Actor *actor, int enabled)
{
    unsigned int *p;
    if ((unsigned char)enabled) {
        actor->stateFlags &= ~ACTOR_STATE_SHAPE_DISABLED;
        p = (unsigned int *)AreaShape_FindByActor(actor);
        if (p)
            *p &= ~1;
    } else {
        actor->stateFlags |= ACTOR_STATE_SHAPE_DISABLED;
        p = (unsigned int *)AreaShape_FindByActor(actor);
        if (p)
            *p |= 1;
    }
}

void Actor_FreePartFades(Actor *actor)
{
    if (actor->partFades) {
        __vec_delete(actor->partFades, -1, 0x1C, 0, 1, 0);
        actor->partFades = 0;
    }
    actor->partFadeCount = 0;
}

struct ColorFade : ActorFade {
    void Step()
    {
        if (state != 0 && state == 1) {
            int now = time + 1;
            time = now;
            if (now < length) {
                int steps = length * now;
                if (steps > 0) {
                    float divisor = steps;
                    cur.c.r = (int)(from.c.r + (to.c.r - from.c.r) / (float)divisor);
                    cur.c.g = (int)(from.c.g + (to.c.g - from.c.g) / (float)divisor);
                    cur.c.b = (int)(from.c.b + (to.c.b - from.c.b) / (float)divisor);
                    cur.c.a = (int)(from.c.a + (to.c.a - from.c.a) / (float)divisor);
                }
            } else {
                cur.v = to.v;
            }
        }
    }
};

struct PartFade : ColorFade {
    int part;
};

void Actor_UpdatePartFades(Actor *actor)
{
    if (actor->partFades) {
        for (int i = 0; i < actor->partFadeCount; i++) {
            PartFade *fade = &((PartFade *)actor->partFades)[i];
            fade->Step();
            Model_SetMaterialAlpha(&actor->model, fade->part, fade->cur.c.a);
        }
    }
}

void Actor_StartTint(Actor *actor, int tintMode, int tintFrom, int tintTo, int tintLength)
{
    actor->tintMode = tintMode;
    actor->tintFrom = tintFrom;
    actor->tintTo = tintTo;
    actor->tintLength = tintLength;
    actor->tintTime = 0;
}

void Actor_StartOverlay(Actor *actor, int overlayLength, int overlayMode, int overlayFrom, int overlayTo)
{
    actor->overlayState = 1;
    actor->overlayMode = overlayMode;
    actor->overlayFrom = overlayFrom;
    actor->overlayTo = overlayTo;
    actor->overlayTime = 0.0f;
    actor->overlayLength = (float)overlayLength;
}

void Actor_UpdateOverlay(Actor *actor)
{
    if (actor->overlayState > 0) {
        float time = actor->overlayTime;
        if (time < actor->overlayLength) {
            actor->overlayTime = time + 1.0f;
            if (actor) {
            }
            return;
        }
        actor->overlayState = 2;
    }
}

void Actor_EndOverlay(Actor *actor)
{
    float n = 0.0f, f = 1000.0f;
    unsigned int c = 0xFFFFFF;
    if (actor->overlayState > 0) {
        sceGuFog(n, f, c);
        sceGuDisable(7);
        Model_SetFog(&actor->model, n, f, c);
        Model_ClearFlags(&actor->model, 0x10000);
    }
}

void Actor_SetLegColor(Actor *actor, const Rgba *colors, int count)
{
    Model *model;
    Texture *texture;
    int index, kind, format, i;

    if (!colors)
        return;
    model = &actor->model;
    index = Model_FindTextureIndexLike(model, s_leg);
    if (index < 0)
        return;
    texture = (Texture *)Model_GetTexture(model, index);
    if (!texture || !texture->palette)
        return;
    kind = Model_GetPaletteKind(model, index);
    format = Model_GetPaletteFormat(model, index);
    switch (Actor_GetFemaleCostumePart1(actor)) {
    case 0: {
        int n;
        for (n = 0; n < count; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 1: {
        int n;
        for (n = 0; n < count; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 2:
        break;
    case 3: {
        int n;
        for (n = 0; n < 5; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    case 4: {
        int n;
        for (n = 0; n < 10; ++n)
            Palette_SetColor(
                kind, format, texture->palette->colors, n, colors[n].r, colors[n].g, colors[n].b, colors[n].a);
    } break;
    }
}

inline TexRef *GetBlinkTexture(Actor *actor, int index)
{
    return &((TexRef *)((ActorTextures *)actor->textureSet)->textures)[index];
}

void Actor_BlinkTexture(Actor *actor)
{
    int shape = 0;
    if (actor->settings->flags & ACTOR_SETTING_TEXTURE_SET) {
        switch (actor->hiMode) {
        case 0:
            switch (actor->hiStep) {
            case 0:
                shape = 0;
                actor->hiWait = Blink_GetRandomWait(actor);
                actor->hiStep++;
                break;
            case 3:
                shape = 0;
                Rng rng;
                int wait = rng.Next() % 5 + 5;
                actor->hiStep = 1;
                actor->hiWait = wait;
                break;
            case 1:
                shape = 0;
                actor->hiWait--;
                if (actor->hiWait <= 0) {
                    actor->hiWait = 2;
                    actor->hiStep++;
                }
                break;
            case 2:
                shape = 1;
                actor->hiWait--;
                if (actor->hiWait <= 0) {
                    if (Blink_ShouldRepeat(actor)) {
                        actor->hiStep = 3;
                        actor->hiAgain = 1;
                    } else {
                        actor->hiAgain = 0;
                        actor->hiStep = 0;
                    }
                }
                break;
            }
            break;
        case 1:
            shape = 1;
            break;
        case 2:
            shape = 0;
            break;
        case 3:
            shape = 1;
            break;
        case 4:
            shape = 2;
            break;
        }
        if (shape == 1 || shape == 2) {
            Model_ReplaceTexture(&actor->model, (char *)s_eye, GetBlinkTexture(actor, shape != 1));
            Actor_UpdateHiShape(actor, 0);
        } else {
            if (actor->eyeTextures.current >= 0 && actor->eyeTextures.current < actor->eyeTextures.count)
                Model_ReplaceTexture(
                    &actor->model, (char *)s_eye, &((TexRef *)actor->eyeTextures.textures)[actor->eyeTextures.current]);
            else
                Model_RestoreTexture(&actor->model, (char *)s_eye);
            Actor_UpdateHiShape(actor, 1);
        }
        actor->hiShape = shape;
    }
}

struct Row {
    float x, y, z, w;

    Row(float x_, float y_, float z_, float w_) : x(x_), y(y_), z(z_), w(w_) {}
};

struct __attribute__((aligned(16))) Matrix {
    union {
        int words[16];
        float m[16];
    };
};

inline int GetRepeatWait()
{
    Rng rng;
    return rng.Next() % 5 + 5;
}

void Actor_BlinkBone(Actor *actor)
{
    if (actor->model.motion) {
        int closed = 0;
        if (actor->settings->flags & ACTOR_SETTING_BLINK_BONE) {
            switch (actor->hiMode) {
            case 0:
                switch (actor->hiStep) {
                case 0:
                    closed = 0;
                    actor->hiWait = Blink_GetRandomWait(actor);
                    actor->hiStep++;
                    break;
                case 3:
                    closed = 0;
                    int wait = GetRepeatWait();
                    actor->hiStep = 1;
                    actor->hiWait = wait;
                    break;
                case 1:
                    closed = 0;
                    if (--actor->hiWait <= 0) {
                        actor->hiWait = 2;
                        actor->hiStep++;
                    }
                    break;
                case 2:
                    closed = 1;
                    if (--actor->hiWait <= 0) {
                        if (Blink_ShouldRepeat(actor)) {
                            actor->hiStep = 3;
                            actor->hiAgain = 1;
                        } else {
                            actor->hiAgain = 0;
                            actor->hiStep = 0;
                        }
                    }
                    break;
                }
                break;
            case 1:
                closed = 1;
                break;
            case 2:
                closed = 0;
                break;
            case 3:
                closed = 1;
                break;
            }
            int bone = Model_FindBone(&actor->model, 0x320);
            if (bone < 0)
                return;
            Matrix *matrix = (Matrix *)Model_GetBoneMatrix(&actor->model, bone);
            if (!matrix)
                return;
            if (closed == 1) {
                if (actor->model.flags & 0x20000) {
                    Matrix turned = *matrix;
                    Row pos(turned.m[12], turned.m[13], turned.m[14], turned.m[15]);
                    turned.m[12] = turned.m[13] = turned.m[14] = turned.m[15] = 0.0f;
                    sceVfpuMatrix4RotX(&turned, &turned, g_BlinkLeftAngle);
                    turned.m[12] = pos.x;
                    turned.m[13] = pos.y;
                    turned.m[14] = pos.z;
                    turned.m[15] = pos.w;
                    Model_SetBoneMatrix(&actor->model, bone, &turned);
                    actor->blinkApplied = 1;
                } else if (!actor->blinkApplied) {
                    Matrix turned = *matrix;
                    Row pos(turned.m[12], turned.m[13], turned.m[14], turned.m[15]);
                    turned.m[12] = turned.m[13] = turned.m[14] = turned.m[15] = 0.0f;
                    sceVfpuMatrix4RotX(&turned, &turned, g_BlinkRightAngle);
                    turned.m[12] = pos.x;
                    turned.m[13] = pos.y;
                    turned.m[14] = pos.z;
                    turned.m[15] = pos.w;
                    Model_SetBoneMatrix(&actor->model, bone, &turned);
                    actor->blinkApplied = 1;
                }
            } else
                actor->blinkApplied = 0;
            actor->hiShape = closed;
        }
    }
}

void Actor_BlinkShape(Actor *actor)
{
    int shape = 0;
    if (actor->settings->flags & ACTOR_SETTING_BLINK_SHAPE) {
        switch ((unsigned int)actor->hiMode) {
        case 0:
            switch (actor->hiStep) {
            case 0:
                shape = 0;
                actor->hiWait = Blink_GetRandomWait(actor);
                actor->hiStep++;
                break;
            case 1:
                shape = 0;
                if (--actor->hiWait <= 0) {
                    actor->hiWait = 2;
                    actor->hiStep++;
                }
                break;
            case 2:
                shape = 1;
                if (--actor->hiWait <= 0) {
                    if (Blink_ShouldRepeat(actor)) {
                        actor->hiStep = 3;
                        actor->hiAgain = 1;
                    } else {
                        actor->hiAgain = 0;
                        actor->hiStep = 0;
                    }
                }
                break;
            case 3:
                shape = 0;
                Rng r;
                actor->hiWait = r.Next() % 5 + 5;
                actor->hiStep = 1;
                break;
            }
            break;
        case 1:
            shape = 1;
            break;
        case 2:
            shape = 0;
            break;
        case 3:
            shape = 1;
            break;
        case 4:
            shape = 2;
            break;
        }
        if (shape == 1 || shape == 2)
            Actor_UpdateHiShape(actor, 0);
        else
            Actor_UpdateHiShape(actor, 1);
        actor->hiShape = shape;
    }
}

inline Palette *GetPalette(Texture *texture)
{
    return texture ? texture->palette : 0;
}

void Actor_ApplyCostumeTextures(Actor *actor)
{
    int ankle = actor->costumeTextures.current, second = actor->costumeTextures.part1;
    int pants = actor->costumeTextures.part2, mode = (int)actor->costumeTextures.mode;
#define TEXTURES ((CostumeTextures *)actor->costumeTextures.textures)
    switch (mode) {
    case 0:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, (char *)s_ankle, (TexRef *)&TEXTURES->ankle[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, (char *)s_leg, (TexRef *)&TEXTURES->part1[second]);
            if (pants >= 0)
                Model_ReplaceTexture(&actor->model, (char *)s_pants, (TexRef *)&TEXTURES->part2[pants]);
            Texture *glass = (Texture *)Model_FindTextureLike(&actor->model, s_glass);
            Texture *leg = (Texture *)Model_FindTextureLike(&actor->model, s_leg);
            Texture *pantsTexture = (Texture *)Model_FindTextureLike(&actor->model, s_pants);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(leg), GetPalette(pantsTexture));
        }
        break;
    case 1:
        if (TEXTURES) {
            if (ankle >= 0)
                Model_ReplaceTexture(&actor->model, (char *)s_ankle, (TexRef *)&TEXTURES->ankle[ankle]);
            if (second >= 0)
                Model_ReplaceTexture(&actor->model, (char *)s_hand, (TexRef *)&TEXTURES->part1[second]);
            Palette *none = 0;
            Texture *glass = (Texture *)Model_FindTextureLike(&actor->model, s_glass);
            Texture *hand = (Texture *)Model_FindTextureLike(&actor->model, s_hand);
            if (actor->costumePack)
                CostumePalettes_Copy(actor->costumePack, GetPalette(glass), GetPalette(hand), none);
        }
        break;
    }
}

inline void Set(Actor *actor, int v)
{
    actor->model.flags |= MODEL_COLOR_SET;
    actor->model.color = v;
}

void Actor_UpdateTint(Actor *actor)
{
    if (actor->tintMode) {
        int cur = ++actor->tintTime;
        int total = actor->tintLength;
        if (cur < total) {
            LayoutColor c;
            c.r = (unsigned)(actor->tintFrom >> 0 & 0xFF) +
                  (int)((actor->tintTo >> 0 & 0xFF) - (unsigned)(actor->tintFrom >> 0 & 0xFF)) / (float)total * cur;
            c.g = (unsigned)(actor->tintFrom >> 8 & 0xFF) +
                  (int)((actor->tintTo >> 8 & 0xFF) - (unsigned)(actor->tintFrom >> 8 & 0xFF)) / (float)total * cur;
            c.b = (unsigned)(actor->tintFrom >> 16 & 0xFF) +
                  (int)((actor->tintTo >> 16 & 0xFF) - (unsigned)(actor->tintFrom >> 16 & 0xFF)) / (float)total * cur;
            c.a = (unsigned)(actor->tintFrom >> 24 & 0xFF) +
                  (int)((actor->tintTo >> 24 & 0xFF) - (unsigned)(actor->tintFrom >> 24 & 0xFF)) / (float)total * cur;
            Set(actor, c.word);
        } else {
            if (actor->tintMode == 2)
                actor->tintMode = 0;
            if (actor->tintMode != 3) {
                actor->model.color = 0xFF9B9B9B;
                actor->model.flags |= MODEL_COLOR_SET;
            } else
                Set(actor, actor->tintTo);
        }
    }
}

void Actor_ApplyOverlay(Actor *actor)
{
    float near = 0.0f, far = 1000.0f;
    if (actor->overlayState <= 0)
        return;
    int a = 255, b = a, g = a, r = a;
    float len = actor->overlayLength, time = actor->overlayTime;
    int from = actor->overlayFrom, to = actor->overlayTo;
    float t = 255.0f / len * time;
    switch (actor->overlayMode) {
    case 0: {
        near = 255.0f;
        far = near - 255.0f;
        r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
        g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
        b = (int)((unsigned)(from >> 16 & 0xFF) +
                  (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    case 1:
        near = 255.0f - t;
        far = near - 255.0f;
        r = from & 0xFF;
        g = from >> 8 & 0xFF;
        b = from >> 16 & 0xFF;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 2:
        b = 255;
        g = 255;
        r = 255;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 3: {
        float lum = (float)((to & 0xFF) + (to >> 8 & 0xFF) + (to >> 16 & 0xFF)) / 3.0f / 255.0f * 255.0f;
        near = -((255.0f - lum) / len * time);
        far = near + 255.0f;
        from = (to >> 24 & 0xFF) < 255 ? -1 : 0xFFFFFF;
        r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
        g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
        b = (int)((unsigned)(from >> 16 & 0xFF) +
                  (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    case 4:
        near = -t;
        far = near + 255.0f;
        r = to & 0xFF;
        g = to >> 8 & 0xFF;
        b = to >> 16 & 0xFF;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    int color = (b << 16) | (g << 8) | r;
    sceGuFog(near, far, color);
    sceGuEnable(7);
    actor->model.flags |= MODEL_ALPHA_SET;
    actor->model.alpha = (int)((float)a / 255.0f * 255.0f);
    Model_SetFog(&actor->model, near, far, color);
    Model_SetFlags(&actor->model, 0x10000);
}

int Actor_ApplyGlassColor(int id, Actor *actor)
{
    float r, g, b;
    const ColorPair *pair;
    if (!actor || !actor->costumePack)
        return 0;
    r = 255.0f;
    g = 255.0f;
    b = 255.0f;
    if (!CostumeColor_GetRgb(id, &r, &g, &b))
        return 0;
    int index = id - 1;
    pair = (const ColorPair *)((unsigned int)(index * 8) + (unsigned int)g_GlassColors);
    Actor_SetGlassColor(actor, (const Rgba *)pair->from, pair->to);
    Actor_SetColorIds(actor, id, Actor_GetLegColorId(actor));
    return 1;
}

int Actor_HasAccessory(Actor *actor)
{
    if (!actor)
        return 0;
    if (!(Actor_GetAccessoryFlags(actor) & 1))
        return 0;
    return 1;
}

int Actor_HasOtherCostume(Actor *actor)
{
    if (!actor)
        return 0;
    if (actor->id == 1) {
        switch (Actor_GetFemaleCostumePart1(actor)) {
        case 2:
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            int one = 1;
            return one;
        default:
            one = 1;
            return one;
        }
    } else if (actor->id == 0) {
        switch (Actor_GetMaleCostumePart1(actor)) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
            int unit = 1;
            return unit;
        }
    }
    return 0;
}

#define PAINT_LEGS(legs, altLegs, pants)                                                                               \
    {                                                                                                                  \
        int from, to;                                                                                                  \
        if (bareLegs) {                                                                                                \
            Actor_SetLegColor(actor, (const Rgba *)legs[legFrom].from, legs[color].to);                                \
            from = pants[pantsFrom].from;                                                                              \
            to = pants[color].to;                                                                                      \
        } else {                                                                                                       \
            Actor_SetLegColor(actor, (const Rgba *)altLegs[legFrom].from, altLegs[color].to);                          \
            from = pants[pantsFrom].from;                                                                              \
            to = pants[color].to;                                                                                      \
        }                                                                                                              \
        Actor_SetPantsColor(actor, (const Rgba *)from, to);                                                            \
    }
#define PAINT_HAND(hand) Actor_SetHandColor(actor, (const Rgba *)hand[color].from, hand[color].to);

#define PAINT_LEGS(legs, altLegs, pants)                                                                               \
    {                                                                                                                  \
        int from, to;                                                                                                  \
        if (bareLegs) {                                                                                                \
            Actor_SetLegColor(actor, (const Rgba *)legs[legFrom].from, legs[color].to);                                \
            from = pants[pantsFrom].from;                                                                              \
            to = pants[color].to;                                                                                      \
        } else {                                                                                                       \
            Actor_SetLegColor(actor, (const Rgba *)altLegs[legFrom].from, altLegs[color].to);                          \
            from = pants[pantsFrom].from;                                                                              \
            to = pants[color].to;                                                                                      \
        }                                                                                                              \
        Actor_SetPantsColor(actor, (const Rgba *)from, to);                                                            \
    }
#define PAINT_HAND(hand) Actor_SetHandColor(actor, (const Rgba *)hand[color].from, hand[color].to);

unsigned char Actor_ApplyLegColor(int id, Actor *actor)
{
    float r, g, b;
    if (actor && actor->costumePack) {
        r = 255.0f;
        g = 255.0f;
        b = 255.0f;
        if (CostumeColor_GetRgb(id, &r, &g, &b)) {
            if (actor->id == 1) {
                int color = id - 1;
                int pantsFrom = color;
                int legFrom = color;
                int type = Actor_GetFemaleCostumePart1(actor);
                if (type != 1) {
                    if (color == 0)
                        pantsFrom = 10;
                    else if (color == 10)
                        pantsFrom = 0;
                }
                bool bareLegs = true;
                int variant = Actor_GetVariant(actor);
                if (variant == 2 || variant == 3)
                    bareLegs = false;
                switch (type) {
                case 0:
                    PAINT_LEGS(g_FemaleLegColors0, g_FemaleLegAltColors0, g_FemalePantsColors0) break;
                case 1:
                    PAINT_LEGS(g_FemaleLegColors1, g_FemaleLegAltColors1, g_FemalePantsColors1) break;
                case 2:
                    Actor_SetPantsColor(
                        actor, (const Rgba *)g_FemalePantsColors2[pantsFrom].from, g_FemalePantsColors2[color].to);
                    break;
                case 3:
                    PAINT_LEGS(g_FemaleLegColors3, g_FemaleLegAltColors3, g_FemalePantsColors3) break;
                case 4:
                    PAINT_LEGS(g_FemaleLegColors4, g_FemaleLegAltColors4, g_FemalePantsColors4) break;
                }
            } else if (actor->id == 0) {
                int color = id - 1;
                switch (Actor_GetMaleCostumePart1(actor)) {
                case 0:
                    break;
                case 1:
                    PAINT_HAND(g_MaleHandColors1) break;
                case 2:
                    PAINT_HAND(g_MaleHandColors2) break;
                case 3:
                    PAINT_HAND(g_MaleHandColors3) break;
                case 4:
                    PAINT_HAND(g_MaleHandColors4) break;
                }
            }
            Actor_SetColorIds(actor, Actor_GetGlassColorId(actor), id);
            return 1;
        }
    }
    return 0;
}

#undef PAINT_LEGS
#undef PAINT_HAND

#undef PAINT_LEGS
#undef PAINT_HAND

void Actor_DrawShadow(Actor *actor)
{
    Actor *self = actor;
    float v =
        ((self->model.color & 0xFF) + (self->model.color >> 8 & 0xFF) + (self->model.color >> 16 & 0xFF)) / 450.0f;
    if (v > 1.0f)
        v = 1.0f;
    float alpha;
    int *light = (int *)BgField_GetLight();
    if (light)
        alpha = (unsigned int)(light[12] >> 24 & 0xFF) / 255.0f;
    GameCamera_ApplyViewport(g_Camera, 0);
    Shadow_DrawOnGround((Shadow *)self->effect, (CollisionMesh *)BgField_GetShadowCollision(),
        (int *)BgField_GetShadowSeen(), (int)(((char *)g_Camera) + 0x50), &self->right,
        self->model.alpha / 255.0f * alpha * (v * v));
}

inline void SetColor(Actor *actor, int color)
{
    actor->model.flags |= MODEL_COLOR_SET;
    actor->model.color = color;
}

inline void Mix(ActorColor &out, int from, int to, float rate)
{
    out.c.r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) * rate);
    out.c.g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) * rate);
    out.c.b = (int)((unsigned)(from >> 16 & 0xFF) + (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) * rate);
    out.c.a = 255;
}

void Actor_UpdateLightTint(Actor *actor)
{
    bool inBox = false;
    float rate;
    int target;
    if (!Field_IsActive())
        return;
    if (actor->tintMode)
        return;
    Vec3A pos;
    float dist;
    int color = actor->model.color, boxColor = color;
    if (BgField_GetLightBox()) {
        LightBoxList *list = (LightBoxList *)BgField_GetLightBox();
        int count = list->count;
        if (count > 0) {
            Actor_GetPos(actor, &pos);
            LightBox *box = list->boxes;
            for (int i = 0; i < count; i++, box++) {
                if (box->type > 0 && box->type < 2) {
                    Mat44A matrix;
                    Vfpu_Mat4Identity(&matrix);
                    sceVfpuMatrix4RotY(&matrix, &matrix, box->yaw);
                    Vfpu_Mat4Translate(&matrix, &matrix, &box->position);
                    if (Box_ContainsPoint((Vec3 *)&pos, (Vec3 *)&box->lo, (Vec3 *)&box->hi, &matrix)) {
                        boxColor = box->color;
                        inBox = true;
                    }
                }
            }
        }
    }
    if ((actor->options & 0x8000) && !Event_IsActive()) {
        ActorColor mixed;
        int phase = actor->safeTime % 40;
        if (phase < 20) {
            rate = phase / 20.0f;
            target = 0xFF969696;
        } else {
            rate = 1.0f - (phase - 20) / 20.0f;
            target = 0xFF00C8C8;
        }
        rate *= 0.15f;
        Mix(mixed, color, target, rate);
        SetColor(actor, mixed.v);
    } else {
        ActorColor mixed;
        int usable = 1;
        FieldObj *obj = FieldObj_FindNearest(&actor->position, 0x40001000, FIELD_OBJ_DISABLED, &dist);
        if (obj) {
            int flags = obj->flags;
            if ((flags & FIELD_OBJ_TREASURE) && (flags & FIELD_OBJ_USED))
                usable = 0;
            else if ((flags & 0x40000000) && !(flags & FIELD_OBJ_USED))
                usable = 0;
            if (dist < 1.25f && usable) {
                if (flags & FIELD_OBJ_TREASURE)
                    target = 0xFFDCDCDC;
                else
                    target = 0xFF9BDCDC;
                Mix(mixed, color, target, 0.15f);
                SetColor(actor, mixed.v);
                goto out;
            }
        }
        if (inBox) {
            if (boxColor != color) {
                target = boxColor;
                Mix(mixed, color, target, 0.15f);
                SetColor(actor, mixed.v);
            }
        } else if (color != BgField_GetBaseAmbient()) {
            int ambient = BgField_GetBaseAmbient();
            Mix(mixed, color, ambient, 0.15f);
            SetColor(actor, mixed.v);
        }
    }
out:;
}
