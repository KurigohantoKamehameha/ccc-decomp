#include "game/camera_globals.h"
#include "game/chunk_funcs.h"
#include "game/dialog_funcs.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/field_state_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/flow_state_globals.h"
#include "game/frame_funcs.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/gfx_funcs.h"
#include "game/gfx_vertex.h"
#include "game/heap_funcs.h"
#include "game/install_entry_funcs.h"
#include "game/install_funcs.h"
#include "game/install_task_funcs.h"
#include "game/layout_funcs.h"
#include "game/layout_globals.h"
#include "game/layout_mob_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/mob.h"
#include "game/mob_funcs.h"
#include "game/pad.h"
#include "game/pad_funcs.h"
#include "game/pak_funcs.h"
#include "game/res_table_funcs.h"
#include "game/rng.h"
#include "game/save.h"
#include "game/save_dialog_funcs.h"
#include "game/save_dialog_task_funcs.h"
#include "game/save_funcs.h"
#include "game/se_funcs.h"
#include "game/se_ids.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/system_dialog.h"
#include "game/system_dialog_funcs.h"
#include "game/system_dialog_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/text_funcs.h"
#include "game/text_globals.h"
#include "game/title_funcs.h"
#include "game/title_globals.h"
#include "game/title_scene_funcs.h"
#include "game/title_screen.h"
#include "game/title_state_funcs.h"
#include "game/vec.h"
#include "game/vec_copy.h"

extern "C" {
extern int g_TitleInstallSizeText;
extern int g_TitleGameId;
extern int g_TitleUserIdKey;
extern int g_TitleGameName;
extern int D_08A2970C;
extern int D_08A29710;
extern int TitleState_vtable;
extern char D_08A1FB10[1];
extern char D_08A1FB48[];
extern char D_08A1FB54[];
extern char s_interface_title_title_main_dat[1], s_interface_title_title_bg_dat[1], s_interface_title_0000_txb[1],
    s_interface_title_0001_mob[1], s_interface_title_msg_bin[1], s_effect_field_ef_title_efp[1], s_GAME_DNS[1];
extern const char s_font[1], s_list_add[1], s_press[1];
}

inline unsigned char Se()
{
    return g_Save.config.bgmVolume;
}

inline unsigned char Bg()
{
    return g_Save.config.voiceVolume;
}

struct Snd {
    void Se(unsigned char v) { Sound_SetBgmLevel((Sound *)this, v); }

    void Bg(unsigned char v) { Sound_SetVoiceLevel((Sound *)this, v); }
};

inline Snd *g_Snd()
{
    return (Snd *)g_Sound;
}

void Title_LoadAssets(void)
{
    Pos3W pos;
    pos.x = 240.0f;
    pos.y = 136.0f;
    pos.z = 0.0f;
    if (!g_Title) {
        LayoutRes_Load(s_interface_title_title_main_dat, 0x43, (void *)1);
        LayoutRes_Load(s_interface_title_title_bg_dat, 0x42, (void *)1);
        TexBank_Load(s_interface_title_0000_txb, 0x10E, 0);
        ResTable_Add(s_interface_title_0001_mob, 0x1B);
        Mob_MoveRootParts(LayoutRes_Get(0x43, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x43, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x43, 1), 6);
        Mob_MoveRootParts(LayoutRes_Get(0x42, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x42, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x42, 1), 0);
        FileRef_Load((int)s_interface_title_msg_bin, (FileRef *)&g_TitleText, (int)&g_TitleTextSize);
        g_TitleEffectPack = (int)File_Load(s_effect_field_ef_title_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack((int)g_TitleEffectPack, 1, 0);
        if (g_Camera) {
            GameCamera_SetMode(g_Camera, 5, 0);
            Pos3W a;
            a.x = 0.0f;
            a.y = 0.0f;
            a.z = 10.0f;
            (*(Pos3W *)&g_Camera->eye) = a;
            a.z = 0.0f;
            (*(Pos3W *)&g_Camera->target) = a;
            GameCamera_SetFov(g_Camera, 0.7853982f);
            Pos3W c(0.0f, 0.0f, 0.0f);
            (*(Pos3W *)&g_Camera->angles) = c;
            GameCamera_SetRoll(g_Camera, 0.0f);
        }
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        void *r = 0;
        void *p = Mem_New(0xB0);
        if (p) {
            Title_Ctor((State *)p);
            r = p;
        }
        g_Title = (Title *)r;
        Title_CreateMobs((Title *)r);
        Save_Reset();
        g_Snd()->Se(g_Save.config.bgmVolume);
        g_Snd()->Bg(g_Save.config.voiceVolume);
        Frame_SetEffectsBeforeUi(1);
    }
}

void Title_Close(void)
{
    if (!g_Title)
        return;
    GameCamera_SetMode(g_Camera, 1, 0);
    Vec3W v;
    v.x = 0.0f;
    v.y = 100000.0f;
    v.z = 10.0f;
    (*(Vec3W *)&g_Camera->eye) = v;
    v.x = 0.0f;
    v.y = 10000.0f;
    v.z = 0.0f;
    (*(Vec3W *)&g_Camera->target) = v;
    Sound_StopStream((Sound *)g_Sound);
    if (EffectSystem_IsOpen())
        EffectSystem_Close();
    if (g_TitleEffectPack) {
        EffectSystem_RemovePack(g_TitleEffectPack);
        File_Free((void *)g_TitleEffectPack);
        g_TitleEffectPack = 0;
    }
    FileRef_Free((FileRef *)&g_TitleText);
    g_TitleText = 0;
    g_TitleTextSize = 0;
    LayoutRes_Unload(0x43);
    LayoutRes_Unload(0x42);
    TexBank_Free(0x10E);
    ResTable_Remove(0x1B);
    Mob_Delete(g_Title->mob);
    Mob_Delete(g_Title->menuMob);
    g_Title->done = 1;
    g_Title = 0;
    Frame_SetEffectsBeforeUi(0);
}

int Title_IsDone(void)
{
    if (g_Title == 0) {
        return 0;
    }
    return (g_Title->flags & 1);
}

int Title_GetResult(void)
{
    return g_TitleResult;
}

typedef struct State {
    char pad[0x44];
    const void *type;
    int field48, field4C, field50, field54, time, field5C, field60, field64;
    char buffer[12];
    int fields[6];
    int pad8C, field90, field94, field98, field9C, fieldA0, fieldA4, fieldA8, fieldAC;
} State;

State *Title_Ctor(State *state)
{
    Task_Ctor((Task *)state, 0);
    state->type = Title_vtable;
    void *buffer = state->buffer;
    FileBuf_Ctor((FileRef *)buffer);
    state->field60 = 0;
    state->field64 = 0;
    state->field48 = 0;
    state->field4C = 0;
    state->field50 = 0;
    state->field90 = 1;
    state->fieldA0 = 0;
    state->fieldA4 = 0;
    state->field94 = 0;
    state->field98 = 0;
    state->field9C = 0;
    state->field54 = 0;
    state->fieldA8 = 0;
    state->field5C = 0;

    Rng random;
    int roll = random.Next() % 150;
    state->fieldAC = 0;
    state->time = roll + 250;

    for (unsigned int index = 0; index < 6; ++index) {
        state->fields[index] = 0;
    }
    FileRef_Set((PopupDialog *)buffer, (int)g_TitleText, g_TitleTextSize);
    return state;
}

void Title_Dtor(Title *title, int f)
{
    if (title) {
        title->vtable = (void *)Title_vtable;
        Title_DeleteEffects(title);
        FileBuf_Dtor((int)((char *)&title->text), 2);
        Task_Dtor((Task *)title, 0);
        if (f & 1)
            Mem_Free(title);
    }
}

void Title_CreateMobs(Title *title)
{
    unsigned int uVar1;
    int iVar2;

    uVar1 = (unsigned int)LayoutRes_Get(0x43, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    title->mob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    uVar1 = (unsigned int)LayoutRes_Get(0x42, 1);
    iVar2 = (int)Mob_CreateOrFail(1, (Script *)uVar1, 0xffffffff, 0, 0);
    title->menuMob = (Mob *)iVar2;
    **(unsigned int **)(iVar2 + 0x1c) = 0x1b;
    Task_AddChild((Task *)g_RootTask, (Task *)title);
    Task_SetPriority((Task *)title, 2);
    return;
}

struct SaveSlot {
    char pad0[0x48];
    char data[1];
};

struct SaveMenu {
    char pad0[0x48];
    SaveSlot *slot;
};

void Title_UpdateLoadSave(Title *shop)
{
    switch (shop->installState) {
    case 0:
        Mob_Play(shop->mob, -1, 0, 0);
        SaveDialogTask_Request((SaveDialogTask *)((SaveMenu *)g_SystemDialog)->slot, 1);
        shop->installState = 10;
        break;
    case 10:
        if (SystemDialog_IsBusy((SystemDialog *)((SaveMenu *)g_SystemDialog)))
            break;
        if (!SaveDialog_GetResult((SaveDialog *)((SaveMenu *)g_SystemDialog)->slot->data, 0)) {
            Save_LoadFromDialog();
            shop->installState = 60;
            Title_StartFade(shop, 0, 0xFF, 0x1E);
            Sound_StopVoiceById((int)g_Sound, 0, 0x1E);
            int bgm = shop->bgm;
            Sound_ReleaseSe((int)g_Sound, bgm, 0x1A);
        } else {
            Mob_Play(shop->mob, -1, 7, 0);
            shop->installState = 50;
        }
        break;
    case 50:
        if (shop->mob->flags & 2)
            shop->state = 0;
        break;
    case 60:
        if (++shop->fadeFrame == shop->fadeFrames) {
            shop->installState = 61;
            shop->flags |= 1;
        }
        break;
    case 61:
        break;
    }
}

void Title_Draw(Title *title)
{
    if (title->flags & 1)
        return;
    Mob_NegatePriorities(title->menuMob->layout);
    Mob_Draw(title->menuMob->layout, 0, 0, 0);
    Mob_RestorePriorities(title->menuMob->layout);
    Mob_Draw(title->mob->layout, 0, 0, 0);
    Pos2 pos(0.0f, 0.0f);
    LayoutMob_GetPartPosNamed(title->mob, (int)s_font, (Vec4 *)&pos);
    LayoutColor color = LayoutMob_GetPartColorNamed(title->mob, s_font);
    Pos2 scale(1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        char buf[0x200];
        const char *t = (const char *)Chunk_Find(&title->text, i);
        if (t) {
            float half = Text_Measure(t, (int)g_DefaultTextSize, 0) >> 1;
            if (i == 1)
                sprintf(buf, t, g_TitleInstallSizeText);
            else
                sprintf(buf, t);
            Pos2 p(pos.x - half, pos.y);
            Text_DrawVec(
                (const Vec2 *)&p, (const Vec2 *)&scale, (const Vec2 *)&g_LayoutTextScale, buf, color.word, 0, 14, 0);
        }
        pos.y += 18.0f;
    }
    Title_DrawFade(title);
}

void Title_PlayCursorMotion(Title *title, int a, int b)
{
    int c = -1;
    if (a == 0 && b == 1)
        c = 2;
    else if (a == 1 && b == 2)
        c = 8;
    else if (a == 2 && b == 0)
        c = 9;
    else if (a == 0 && b == 2)
        c = 0xB;
    else if (a == 2 && b == 1)
        c = 0xA;
    else if (a == 1 && b == 0)
        c = 4;
    if (c >= 0)
        Mob_Play((Mob *)(*(int *)&title->mob), -1, c, 0);
}

typedef struct DrawPressStartMob DrawPressStartMob;

typedef struct Scene {
    char pad00[4];
    DrawPressStartMob *mob;
} Scene;

void Title_DrawPressStart(Title *title)
{
    LayoutColor color;
    int frame = title->blinkFrame;
    float alpha;
    if (frame <= 20) {
        alpha = 1.0f - 0.4f * frame / 20.0f;
    } else {
        alpha = 0.4f * (frame - 20) / 20.0f + 0.6f;
    }
    {
        int part = Mob_FindPart((Script *)(((Scene *)title->mob)->mob), s_list_add);
        if (part) {
            color = Mob_GetPartColor((Script *)(((Scene *)title->mob)->mob), part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor((Script *)(((Scene *)title->mob)->mob), part, color);
        }
    }
    {
        int part = Mob_FindPart((Script *)(((Scene *)title->mob)->mob), s_press);
        if (part) {
            color = Mob_GetPartColor((Script *)(((Scene *)title->mob)->mob), part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor((Script *)(((Scene *)title->mob)->mob), part, color);
        }
    }
}

void Title_StartFade(Title *title, int fadeFrom, int fadeTo, int fadeFrames)
{
    title->fadeFrom = fadeFrom;
    title->fadeTo = fadeTo;
    title->fadeFrame = 0;
    title->fadeFrames = fadeFrames;
}

void Title_DrawFade(Title *fade)
{
    if (fade->fadeFrames) {
        TexColorVertex vertices[4];
        memset(vertices, 0, sizeof(vertices));
        vertices[0].x = 0.0f;
        vertices[0].y = 0.0f;
        vertices[1].x = 480.0f;
        vertices[1].y = 0.0f;
        vertices[2].x = 0.0f;
        vertices[2].y = 272.0f;
        vertices[3].x = 480.0f;
        vertices[3].y = 272.0f;
        int start = fade->fadeFrom;
        float baseline = (float)start;
        float ratio = (float)(fade->fadeTo - start) / (float)fade->fadeFrames;
        float elapsed = (float)fade->fadeFrame;
        float delta = ratio;
        delta *= elapsed;
        float alpha = baseline + delta;
        int i = 0;
        unsigned int color = (unsigned int)(unsigned char)(int)alpha << 24;
        do {
            vertices[i].color = color;
            vertices[i].z = 0.0f;
        } while (++i < 4);
        Gfx_DrawPoly(vertices, 0, 0, -1, 0, 6, 0.0f, 0.0f);
    }
}

void Title_DeleteEffects(Title *title)
{
    for (int i = 5; i >= 0; i--) {
        Effect_Delete(title->effects[i]);
        title->effects[i] = 0;
    }
    Effect *start = title->startEffect;
    title->effectFrame = 0;
    if (start) {
        Effect_Delete(start);
        title->startEffect = 0;
    }
}

struct S {
    char p[0x48];
    int state, step, installState, flags, idleTimer, bgm;
    Mob *mob, *menuMob;
    char q[0x24];
    Effect *startEffect;
    int cursor, stateFrame, fadeFrame, fadeFrames;
};

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Title_UpdateMenu(void *titleArg)
{
    S *title = (S *)titleArg;
    switch (title->step) {
    case 0: {
        Mob_Play(title->mob, -1, 1, 0);
        Mob_Play(title->menuMob, -1, 3, 0);
        title->menuMob->flags |= 1;
        int z = 0;
        title->step = 1;
        Sound_PlayVoice((SoundView *)g_Sound, 0, 0, z, 0, 0x7F);
        Effect *e = title->startEffect = EffectSystem_Create(0x2032348, 1);
        if (e)
            e->flags |= 0x8000;
        break;
    }
    case 1:
        title->stateFrame++;
        if (title->stateFrame == 30)
            title->step = 10;
        break;
    case 10:
        if (Hit(9) || Hit(1)) {
            Play(3, false);
            Mob_Play(title->mob, -1, 5, 0);
            title->step = 11;
        }
        break;
    case 11:
        if (title->mob->flags & 2)
            title->step = 20;
        break;
    case 20: {
        int moved = 0;
        int prev = title->cursor;
        if (Hit(9) || Hit(1)) {
            switch (prev) {
            case 0: {
                Save_InitNew();
                title->step = 50;
                Play(3, false);
                Title_StartFade((Title *)title, 0, 0xFF, 30);
                Sound_StopVoiceById((int)g_Sound, 0, 30);
                int bgm = title->bgm;
                Sound_ReleaseSe((int)g_Sound, bgm, 0x1A);
                break;
            }
            case 1:
                Play(3, false);
                title->state = 1;
                title->installState = 0;
                break;
            case 2:
                Play(3, false);
                title->state = 2;
                title->installState = 0;
                break;
            }
            g_TitleResult = title->cursor;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 2)) {
            if (--title->cursor < 0)
                title->cursor = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 4)) {
            if (++title->cursor >= 3)
                title->cursor = 0;
            moved = 1;
        }
        if (moved) {
            Play(2, true);
            Title_PlayCursorMotion((Title *)title, prev, title->cursor);
        }
        break;
    }
    case 50:
        if (++title->fadeFrame == title->fadeFrames)
            title->flags |= 1;
        break;
    }
}

struct Buf {
    int a[4];
};

void Title_CheckInstall(Title *title)
{
    Title *self = title;
    switch (self->installState) {
    case 0:
        Mob_Play(self->mob, -1, 12, 0);
        self->installState = 1;
        break;
    case 1:
        if (self->mob->flags & 2)
            self->installState = 10;
        break;
    case 10:
        if (Hit(10)) {
            Mob_Play(self->mob, -1, 13, 0);
            self->installState = 50;
            Se_Play(SE_CANCEL);
        } else if (Hit(9)) {
            Buf b;
            InstallEntry_Ctor(&b, s_GAME_DNS, 1);
            InstallTask_Create(0, 0, g_TitleGameId, g_TitleUserIdKey, g_TitleGameName, D_08A2970C, D_08A29710, 8);
            void *p;
            p = InstallTask_Get();
            if (p)
                InstallTask_Start((InstallTask *)p);
            self->installState = 11;
            Sound_StopVoiceById((int)g_Sound, 0, 30);
            Se_Play(SE_CONFIRM);
            InstallEntry_Dtor(&b, 2);
        } else if (Hit(11)) {
            SaveDialogTask_Request((SaveDialogTask *)g_SystemDialog->saveDialog, 2);
            Se_Play(SE_CONFIRM);
            self->installState = 80;
        }
        break;
    case 11: {
        void *p = InstallTask_Get();
        if (!p) {
            self->installState = 10;
        } else if (InstallTask_IsInstalled((InstallTask *)p)) {
            int r = InstallTask_GetResult((InstallTask *)p);
            if (r == 2) {
                self->installState = 30;
            } else {
                self->installState = 40;
                if (r == 1)
                    Se_Play(SE_CANCEL);
            }
            if (30 == self->installState || self->installState == 40)
                InstallTask_Destroy();
        }
        break;
    }
    case 30:
        if (Install_SetMessage(4, 0))
            self->installState = 31;
        break;
    case 31:
        if (!Dialog_GetError())
            self->installState = 40;
        break;
    case 40: {
        Mob_Play(self->mob, -1, 13, 0);
        int z = 0;
        Sound_PlayVoice((SoundView *)g_Sound, 0, 0, z, 0, 0x7F);
        self->installState = 50;
        break;
    }
    case 80:
        if (!SystemDialog_IsBusy((SystemDialog *)g_SystemDialog))
            self->installState = 10;
        break;
    case 50:
        if (self->mob->flags & 2) {
            self->state = 0;
            self->installState = 20;
        }
        break;
    }
}

int **TitleState_Ctor(int **arg0)
{
    *arg0 = &TitleState_vtable;
    return arg0;
}

template <class T> struct R {
    T *p;

    R(T *q) : p(q) {}
};

struct P2 {
    int x;
    static void operator delete(void *p);
};

inline void P2::operator delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

struct T {
    void *vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(3), p); }
};

void TitleState_Dtor(void *tArg, int f)
{
    T *t = (T *)tArg;
    if (t) {
        t->vt = FlowState_vtable;
        if (f & 1) {
            R<T> r(t);
            Heap_FreeOrFail(Heap_Get(3), r.p);
        }
    }
}

int TitleState_Open(void)
{
    int r0 = TitleScene_Create();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Open();
    return 0x1;
}

int TitleState_UpdateOpen(int a, int b, int c, int d)
{
    if (TitleScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}

void TitleState_Update(void)
{
}

void TitleState_Close(int a, int b, int c, int d)
{
    TitleScene_Close(a, b, c, d);
}

int TitleState_UpdateClose(void)
{
    int r0 = TitleScene_UpdateClose();
    if (r0 == 0) {
        return 0;
    }
    TitleScene_Destroy();
    return 0x1;
}

inline void *operator new(unsigned int, void *p)
{
    return p;
}

struct A {
    A() { FieldState_Ctor(this, 0); }

    int x[4];
};

struct NewR {
    A *p;

    NewR(A *q) : p(q) {}
};

void *TitleState_New(void)
{
    A *z = 0;
    NewR r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, D_08A1FB10, 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}

void Title_RequestPack(void)
{
    Pak_Request((char *)((&D_08A1FB48)), 0, -1, 0, 0);
    g_GameState.flags = 0;
    Flag_Set(0x1B, 0);
}

void Title_ReleasePack(void)
{
    Pak_Release((int)D_08A1FB54);
}
