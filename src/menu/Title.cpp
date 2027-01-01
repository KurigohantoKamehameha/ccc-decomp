#define State Title
#include "game/ref.h"
#include "game/addr.h"
#include "game/new_size.h"
#include "game/unsized.h"
#include "game/effect.h"
#include "game/save_dialog_task.h"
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
#ifdef CCC_PORT
#include "menu_pointer.h"
#include "quick_save.h"
#include "../dialog/update_notice.h"

#define TITLE_LOAD 1
#endif

extern "C" {
extern int g_TitleInstallSizeText;
extern int g_TitleGameId;
extern int g_TitleUserIdKey;
extern int g_TitleGameName;
extern int g_TitleInstallText1;
extern int g_TitleInstallText2;
extern int TitleState_vtable;
extern char s_interface_title_title_main_dat[UNSIZED], s_interface_title_title_bg_dat[UNSIZED],
    s_interface_title_0000_txb[UNSIZED], s_interface_title_0001_mob[UNSIZED], s_interface_title_msg_bin[UNSIZED],
    s_effect_field_ef_title_efp[UNSIZED], s_GAME_DNS[UNSIZED];
extern const char s_font[UNSIZED], s_list_add[UNSIZED], s_press[UNSIZED];
}

inline unsigned char Se()
{
    return g_Save.config.bgmVolume;
}

inline unsigned char Bg()
{
    return g_Save.config.voiceVolume;
}

inline void Se(Sound *self, unsigned char v)
{
    Sound_SetBgmLevel(self, v);
}

inline void Bg(Sound *self, unsigned char v)
{
    Sound_SetVoiceLevel(self, v);
}

inline Sound *GetSound()
{
    return g_Sound;
}

void Title_LoadAssets(void)
{
    Pos3W pos;
    pos.x = 240.0f;
    pos.y = 136.0f;
    pos.z = 0.0f;
    if (!g_Title) {
        LayoutRes_Load(s_interface_title_title_main_dat, 0x43, (int)1);
        LayoutRes_Load(s_interface_title_title_bg_dat, 0x42, (int)1);
        TexBank_Load(s_interface_title_0000_txb, 0x10E, 0);
        ResTable_Add(s_interface_title_0001_mob, 0x1B);
        Mob_MoveRootParts(LayoutRes_Get(0x43, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x43, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x43, 1), 6);
        Mob_MoveRootParts(LayoutRes_Get(0x42, 1), (const Vec3A *)&pos);
        Mob_SetFrame(LayoutRes_Get(0x42, 1), 0x10E);
        Mob_SetPriority(LayoutRes_Get(0x42, 1), 0);
        FileRef_Load((Addr)s_interface_title_msg_bin, (FileRef *)&g_TitleText, (Addr)&g_TitleTextSize);
        g_TitleEffectPack = (Addr)File_Load(s_effect_field_ef_title_efp, 0, 0, -1, 0, 0);
        EffectSystem_AddPack((int)g_TitleEffectPack, 1, 0);
        if (g_Camera) {
            GameCamera_SetMode(g_Camera, 5, 0);
            Pos3W place;
            place.x = 0.0f;
            place.y = 0.0f;
            place.z = 10.0f;
            (*(Pos3W *)&g_Camera->eye) = place;
            place.z = 0.0f;
            (*(Pos3W *)&g_Camera->target) = place;
            GameCamera_SetFov(g_Camera, 0.7853982f);
            Pos3W angles(0.0f, 0.0f, 0.0f);
            (*(Pos3W *)&g_Camera->angles) = angles;
            GameCamera_SetRoll(g_Camera, 0.0f);
        }
        if (!EffectSystem_IsOpen())
            EffectSystem_Open();
        void *title = 0;
        void *memory = Mem_New(0xB0);
        if (memory) {
            Title_Ctor((Title *)memory);
            title = memory;
        }
        g_Title = (Title *)title;
        Title_CreateMobs((Title *)title);
        Save_Reset();
        Se(GetSound(), g_Save.config.bgmVolume);
        Bg(GetSound(), g_Save.config.voiceVolume);
        Frame_SetEffectsBeforeUi(1);
    }
}

void Title_Close(void)
{
    if (!g_Title)
        return;
    GameCamera_SetMode(g_Camera, 1, 0);
    Vec3W pos;
    pos.x = 0.0f;
    pos.y = 100000.0f;
    pos.z = 10.0f;
    (*(Vec3W *)&g_Camera->eye) = pos;
    pos.x = 0.0f;
    pos.y = 10000.0f;
    pos.z = 0.0f;
    (*(Vec3W *)&g_Camera->target) = pos;
    Sound_StopEffects(g_Sound);
    if (EffectSystem_IsOpen())
        EffectSystem_Close();
    if (g_TitleEffectPack) {
        EffectSystem_RemovePack(g_TitleEffectPack);
        File_Free((void *)AS_POINTER(g_TitleEffectPack));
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

Title *Title_Ctor(Title *title)
{
    Task_Ctor((Task *)title, 0);
    title->vtable = Title_vtable;
    void *text = &title->text;
    FileBuf_Ctor((FileRef *)text);
    title->mob = 0;
    title->menuMob = 0;
    title->state = 0;
    title->step = 0;
    title->installState = 0;
    title->cursor = 1;
    title->fadeFrom = 0;
    title->fadeTo = 0;
    title->stateFrame = 0;
    title->fadeFrame = 0;
    title->fadeFrames = 0;
    title->flags = 0;
    title->blinkFrame = 0;
    title->bgm = 0;

    Rng random;
    int roll = random.Next() % 150;
    title->effectFrame = 0;
    title->idleTimer = roll + 250;

    for (unsigned int index = 0; index < 6; ++index) {
        title->effects[index] = 0;
    }
    FileRef_Set((PopupDialog *)text, (int)g_TitleText, g_TitleTextSize);
    return title;
}

void Title_Dtor(Title *title, int flags)
{
    if (title) {
        title->vtable = Title_vtable;
        Title_DeleteEffects(title);
        FileBuf_Dtor((Addr)&title->text, 2);
        Task_Dtor((Task *)title, 0);
        if (flags & 1)
            Mem_Free(title);
    }
}

void Title_CreateMobs(Title *title)
{
    Mob *mob = Mob_CreateOrFail(1, LayoutRes_Get(0x43, 1), -1, 0, 0);
    title->mob = mob;
    mob->packs[0] = 0x1B;
    mob = Mob_CreateOrFail(1, LayoutRes_Get(0x42, 1), -1, 0, 0);
    title->menuMob = mob;
    mob->packs[0] = 0x1B;
    Task_AddChild(g_RootTask, (Task *)title);
    Task_SetPriority((Task *)title, 2);
}

void Title_UpdateLoadSave(Title *title)
{
    switch (title->installState) {
    case 0:
        Mob_Play(title->mob, -1, 0, 0);
        SaveDialogTask_Request(g_SystemDialog->saveDialog, 1);
        title->installState = 10;
        break;
    case 10:
        if (SystemDialog_IsBusy(g_SystemDialog))
            break;
        if (!SaveDialog_GetResult(&g_SystemDialog->saveDialog->dialog, 0)) {
            Save_LoadFromDialog();
            title->installState = 60;
            Title_StartFade(title, 0, 0xFF, 0x1E);
            Sound_StopVoiceById((Addr)g_Sound, 0, 0x1E);
            int bgm = title->bgm;
            Sound_ReleaseSe((Addr)g_Sound, bgm, 0x1A);
        } else {
            Mob_Play(title->mob, -1, 7, 0);
            title->installState = 50;
        }
        break;
    case 50:
        if (title->mob->flags & MOB_ENDED)
            title->state = 0;
        break;
    case 60:
        if (++title->fadeFrame == title->fadeFrames) {
            title->installState = 61;
            title->flags |= 1;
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
    LayoutMob_GetPartPosNamed(title->mob, (Addr)s_font, (Vec4 *)&pos);
    LayoutColor color = LayoutMob_GetPartColorNamed(title->mob, s_font);
    Pos2 scale(1.0f, 1.0f);
    for (int i = 0; i < 5; i++) {
        char line[0x200];
        const char *text = (const char *)Chunk_Find(&title->text, i);
        if (text) {
            float half = Text_Measure(text, (int)g_DefaultTextSize, 0) >> 1;
            if (i == 1)
                sprintf(line, text, g_TitleInstallSizeText);
            else
                sprintf(line, text);
            Pos2 linePos(pos.x - half, pos.y);
            Text_DrawVec((const Vec2 *)&linePos, (const Vec2 *)&scale, (const Vec2 *)&g_LayoutTextScale, line,
                color.word, 0, 14, 0);
        }
        pos.y += 18.0f;
    }
    Title_DrawFade(title);
}

void Title_PlayCursorMotion(Title *title, int from, int to)
{
    int motion = -1;
    if (from == 0 && to == 1)
        motion = 2;
    else if (from == 1 && to == 2)
        motion = 8;
    else if (from == 2 && to == 0)
        motion = 9;
    else if (from == 0 && to == 2)
        motion = 0xB;
    else if (from == 2 && to == 1)
        motion = 0xA;
    else if (from == 1 && to == 0)
        motion = 4;
    if (motion >= 0)
        Mob_Play(title->mob, -1, motion, 0);
}

typedef struct DrawPressStartMob DrawPressStartMob;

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
        int part = Mob_FindPart(title->mob->layout, s_list_add);
        if (part) {
            color = Mob_GetPartColor(title->mob->layout, part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor(title->mob->layout, part, color);
        }
    }
    {
        int part = Mob_FindPart(title->mob->layout, s_press);
        if (part) {
            color = Mob_GetPartColor(title->mob->layout, part);
            color.rgba[3] = (unsigned char)(int)(color.rgba[3] * alpha);
            Mob_SetPartColor(title->mob->layout, part, color);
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

void Title_DrawFade(Title *title)
{
    if (title->fadeFrames) {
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
        int start = title->fadeFrom;
        float baseline = (float)start;
        float ratio = (float)(title->fadeTo - start) / (float)title->fadeFrames;
        float elapsed = (float)title->fadeFrame;
        float delta = ratio;
        delta *= elapsed;
        float alpha = baseline + delta;
        int i = 0;
        unsigned int color = (unsigned int)(unsigned char)(int)alpha << 24;
        do {
            vertices[i].color = color;
            vertices[i].z = 0.0f;
        } while (++i < 4);
        Gfx_DrawPoly(vertices, 0.0f, 0.0f, 0, 0, -1, 0, 6);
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

inline bool IsPressed(int button)
{
    return g_Pad.btn[button].pressed == PAD_PRESSED;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex(g_Sound, id, ch, 0, 0x7F, 0x40);
}

void Title_UpdateMenu(Title *title)
{
    switch (title->step) {
    case 0: {
        Mob_Play(title->mob, -1, 1, 0);
        Mob_Play(title->menuMob, -1, 3, 0);
        title->menuMob->flags |= MOB_LOOPS;
        int resume = 0;
        title->step = 1;
        Sound_PlayVoice(g_Sound, 0, 0, resume, 0, 0x7F);
        Effect *effect = title->startEffect = EffectSystem_Create(0x2032348, 1);
        if (effect)
            effect->flags |= EFFECT_DRAWN_OVERLAY;
#ifdef CCC_PORT
        if (QuickSave_LoadAfterRestart()) {
            g_TitleResult = TITLE_LOAD;
            title->state = 1;
            title->installState = 60;
            Title_StartFade(title, 0xFF, 0xFF, 2);
            Sound_StopVoiceById((Addr)g_Sound, 0, 2);
            Sound_ReleaseSe((Addr)g_Sound, title->bgm, 0x1A);
        }
#endif
        break;
    }
    case 1:
        title->stateFrame++;
        if (title->stateFrame == 30)
            title->step = 10;
        break;
    case 10:
        if (IsPressed(PAD_CIRCLE) || IsPressed(PAD_START)) {
            Play(3, false);
            Mob_Play(title->mob, -1, 5, 0);
            title->step = 11;
        }
        break;
    case 11:
        if (title->mob->flags & MOB_ENDED)
            title->step = 20;
        break;
    case 20: {
        int moved = 0;
        int oldCursor = title->cursor;
#ifdef CCC_PORT
        // The chosen row is marked by a bar and not by a symbol.
        MenuPointer_ReportMark(20.0f, 108.0f + title->cursor * 23.5f);
        MenuPointer_ReportList(title, title->cursor, 3, title->cursor, 3);
        UpdateNotice_ShowOnTitle();
#endif
        if (IsPressed(PAD_CIRCLE) || IsPressed(PAD_START)) {
            switch (oldCursor) {
            case 0: {
                Save_InitNew();
                title->step = 50;
                Play(3, false);
                Title_StartFade(title, 0, 0xFF, 30);
                Sound_StopVoiceById((Addr)g_Sound, 0, 30);
                int bgm = title->bgm;
                Sound_ReleaseSe((Addr)g_Sound, bgm, 0x1A);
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
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_UP)) {
            if (--title->cursor < 0)
                title->cursor = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, PAD_DOWN)) {
            if (++title->cursor >= 3)
                title->cursor = 0;
            moved = 1;
        }
        if (moved) {
            Play(2, true);
            Title_PlayCursorMotion(title, oldCursor, title->cursor);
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
        if (self->mob->flags & MOB_ENDED)
            self->installState = 10;
        break;
    case 10:
        if (IsPressed(PAD_CROSS)) {
            Mob_Play(self->mob, -1, 13, 0);
            self->installState = 50;
            Se_Play(SE_CANCEL);
        } else if (IsPressed(PAD_CIRCLE)) {
            Buf entry;
            InstallEntry_Ctor(&entry, s_GAME_DNS, 1);
            InstallTask_Create(
                0, 0, g_TitleGameId, g_TitleUserIdKey, g_TitleGameName, g_TitleInstallText1, g_TitleInstallText2, 8);
            void *task;
            task = InstallTask_Get();
            if (task)
                InstallTask_Start((InstallTask *)task);
            self->installState = 11;
            Sound_StopVoiceById((Addr)g_Sound, 0, 30);
            Se_Play(SE_CONFIRM);
            InstallEntry_Dtor(&entry, 2);
        } else if (IsPressed(PAD_SQUARE)) {
            SaveDialogTask_Request(g_SystemDialog->saveDialog, 2);
            Se_Play(SE_CONFIRM);
            self->installState = 80;
        }
        break;
    case 11: {
        void *task = InstallTask_Get();
        if (!task) {
            self->installState = 10;
        } else if (InstallTask_IsInstalled((InstallTask *)task)) {
            int result = InstallTask_GetResult((InstallTask *)task);
            if (result == 2) {
                self->installState = 30;
            } else {
                self->installState = 40;
                if (result == 1)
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
        int resume = 0;
        Sound_PlayVoice(g_Sound, 0, 0, resume, 0, 0x7F);
        self->installState = 50;
        break;
    }
    case 80:
        if (!SystemDialog_IsBusy(g_SystemDialog))
            self->installState = 10;
        break;
    case 50:
        if (self->mob->flags & MOB_ENDED) {
            self->state = 0;
            self->installState = 20;
        }
        break;
    }
}

REF(int) * TitleState_Ctor(REF(int) * state)
{
    *state = &TitleState_vtable;
    return state;
}

template <class T> struct R {
    REF(T) p;

    R(T *q) : p(q) {}
};

struct P2 {
    int x;
    static inline void operator delete(void *p);
};

inline void P2::operator delete(void *p)
{
    Heap_FreeOrFail(Heap_Get(3), p);
}

struct T {
    REF(void) vt;

    static void operator delete(void *p) { Heap_FreeOrFail(Heap_Get(3), p); }
};

void TitleState_Dtor(void *stateArg, int mode)
{
    T *state = (T *)stateArg;
    if (state) {
        state->vt = FlowState_vtable;
        if (mode & 1) {
            R<T> owned(state);
            Heap_FreeOrFail(Heap_Get(3), owned.p);
        }
    }
}

int TitleState_Open(void)
{
    int titleScene = TitleScene_Create();
    if (titleScene == 0) {
        return 0;
    }
    TitleScene_Open();
    return 0x1;
}

int TitleState_UpdateOpen(int unused0, int unused1, int unused2, int unused3)
{
    if (TitleScene_UpdateOpen(unused0, unused1, unused2, unused3))
        return 1;
    return 0;
}

void TitleState_Update(void)
{
}

void TitleState_Close(int unused0, int unused1, int unused2, int unused3)
{
    TitleScene_Close(unused0, unused1, unused2, unused3);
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

inline void *operator new(NewSize, void *p)
{
    return p;
}

struct A {
    A() { FieldState_Ctor(this, 0); }

    int x[4];
};

struct NewR {
    REF(A) p;

    NewR(A *q) : p(q) {}
};

void *TitleState_New(void)
{
    A *z = 0;
    NewR r(z);
    void *m = Heap_NewTaggedOrFail(Heap_Get(3), 8, 2, 0x10, "p:/Game2/Fate/Fate//IePSPlib/System/IePSPMemory.h", 0x9E);
    A *res = r.p;
    if (m)
        res = new (m) A;
    return res;
}

void Title_RequestPack(void)
{
    Pak_Request("pack/title", 0, -1, 0, 0);
    g_GameState.flags = 0;
    Flag_Set(0x1B, 0);
}

void Title_ReleasePack(void)
{
    Pak_Release((Addr) "pack/title.pak");
}
