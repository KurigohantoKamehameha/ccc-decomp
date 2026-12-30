#include "game/gallery_tex_list.h"
#include "game/atrac.h"
#include "game/sg_dir_state_funcs.h"
#include "game/asset_buffer.h"
#include "game/gallery.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/flag_funcs.h"
#include "game/gallery_funcs.h"
#include "game/gallery_globals.h"
#include "game/gallery_screen.h"
#include "game/gallery_state_funcs.h"
#include "game/gallery_tex_list_funcs.h"
#include "game/layout.h"
#include "game/layout_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/libc_funcs.h"
#include "game/load_screen_funcs.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/movie_funcs.h"
#include "game/pak_funcs.h"
#include "game/panel_surface.h"
#include "game/res_table_funcs.h"
#include "game/screen_state.h"
#include "game/se_funcs.h"
#include "game/sound_funcs.h"
#include "game/sound_globals.h"
#include "game/state_of.h"
#include "game/state_prop.h"
#include "game/surface_funcs.h"
#include "game/surface_globals.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/tex_bank_funcs.h"
#include "game/vec.h"
#include "game/se_ids.h"

extern "C" {
extern int g_GallerySelectPart;
extern int g_GalleryPage01Part;
extern int g_GalleryPage1[1];
extern int g_GalleryPage2[1];
extern int g_GalleryPage3[1];
extern int g_GalleryPage4[1];
extern int g_GalleryPage5[1];
extern int g_GalleryMovies[1];
extern char s_pack_gallery[1];
extern char s_pack_gallery_pak[];
extern const ScreenStateFunc Gallery_LoadAssets_method;
extern const ScreenStateFunc Gallery_UpdateSelect_method;
extern const ScreenStateFunc Gallery_Unload_method;
extern const ScreenStateFunc Gallery_ReleasePack_method;
extern const ScreenStateFunc Gallery_Finish_method;
extern const char s_movie_demo_02d_pmf[1];
extern const char s_s_pak[1];
extern const ScreenStateFunc Gallery_UpdatePrevPage_method;
extern const ScreenStateFunc Gallery_UpdateNextPage_method;
extern const ScreenStateFunc Gallery_UpdateView_method;
extern const ScreenStateFunc Gallery_UpdateMovie_method;
extern const ScreenStateFunc Gallery_UpdateClose_method;
}

bool Gallery_Open(void)
{
    if (!g_Gallery) {
        struct GalleryScreen *gallery = 0;
        struct GalleryScreen *galleryScreen = (struct GalleryScreen *)Mem_New(0x1E0);
        if (galleryScreen) {
            Gallery_Ctor(galleryScreen);
            gallery = galleryScreen;
        }
        g_Gallery = gallery;
    }
    return g_Gallery != 0;
}

void Gallery_Close(void)
{
    if (g_Gallery) {
        g_Gallery->done = 1;
        g_Gallery = 0;
    }
}

int Gallery_IsDone(void)
{
    return (*(unsigned int *)&g_Gallery) < 1;
}

void Gallery_Update(GalleryScreen *screen)
{
    float position[4];
    Layout *layout;
    GalleryScreenParams *data;
    Gallery_CallState(((char *)&screen->state), screen);
    layout = &screen->layout;
    Layout_Update(layout);
    data = &screen->params;
    float x = (float)data->column;
    float y = (float)data->row;
    float px = x * 126.0f;
    float py = y * 74.0f;
    position[0] = px;
    position[1] = py;

    Layout_SetPartOffsetNamed(layout, (const char *)g_GallerySelectPart, (const Vec2 *)position);
    if (data->variant == 1)
        Gallery_Close();
}

extern const ScreenStateFunc Gallery_LoadPack_method;

extern "C" {
extern ScreenStateFunc Gallery_NoState_method;

StateOf<GalleryScreenParams> *GalleryState_Ctor(StateOf<GalleryScreenParams> *s)
{
    s->state.current = Gallery_NoState_method;
    s->state.previous = Gallery_NoState_method;
    s->state.phase = 0;
    s->params.column = 0;
    s->params.row = 0;
    s->params.image = 0;
    s->params.motion = 0;
    s->params.option = 0;
    s->params.index = 0;
    s->params.voice = -1;
    s->params.active = 1;
    s->params.variant = 0;
    return s;
}
}

int Gallery_Ctor(GalleryScreen *screen)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = &Gallery_vtable;
    Layout_Init(&screen->layout);
    Surface_Ctor(&screen->image);
    GalleryState_Ctor((StateOf<GalleryScreenParams> *)&screen->state);
    Layout_Ctor(&screen->indicator);
    screen->f1A0 = 0;
    GalleryTexList_Ctor((char *)&screen->textures);
    FileBuf_Ctor(&screen->text);
    screen->voiceId = 0xffffffff;
    screen->delay = 0;
    Task_AddChild(g_RootTask, (Task *)screen);
    Task_SetPriority((Task *)screen, 7);
    Gallery_SetState(&screen->state, Gallery_LoadPack_method, 0);
    LoadScreen_SetMode(1);
    return (int)screen;
}

void Gallery_Dtor(GalleryScreen *screen, int f)
{
    if (screen) {
        screen->vtable = (void *)Gallery_vtable;
        FileBuf_Dtor((int)((char *)&screen->text), 2);
        Layout_Dtor(&screen->indicator, 2);
        GalleryState_Dtor(((char *)&screen->state), 2);
        Surface_Dtor(&screen->image, 2);
        Layout_Delete(&screen->layout, 2);
        Task_Dtor((Task *)screen, 0);
        if (f & 1)
            Mem_Free(screen);
    }
}

void Gallery_LoadPack(GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Pak_Request(s_pack_gallery, 0, -1, 0, 0);
        Gallery_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (!Pak_PendingCount())
            Gallery_SetState(&screen->state, Gallery_LoadAssets_method, false);
        break;
    }
}

extern char s_interface_gallery_gallery_data_dat[1];
extern char s_interface_gallery_gallery_mot_mob[1];
extern char s_interface_gallery_gallery_tex_txb[1];
extern char s_interface_gallery_msg_bin[1];
extern const ScreenStateFunc Gallery_Unload_method;
extern const ScreenStateFunc Gallery_UpdateOpen_method;

void Gallery_LoadAssets(char *s)
{
    AssetBuffer *assets = (&g_GalleryText);
    (&g_GalleryText)->data = 0;
    assets->size = 0;
    int loaded = (int)LayoutRes_Load(s_interface_gallery_gallery_data_dat, 0x448, (int)1);
    void *task = s + 0x100;
    if (!loaded || !ResTable_Add(s_interface_gallery_gallery_mot_mob, 0x447) ||
        !TexBank_Load(s_interface_gallery_gallery_tex_txb, 0x2EE, 0))
        Gallery_SetState((ScreenState *)task, Gallery_Unload_method, 0);
    if (!FileRef_Load((int)s_interface_gallery_msg_bin, (FileRef *)&assets->data, (int)&assets->size))
        Gallery_SetState((ScreenState *)task, Gallery_Unload_method, 0);
    FileRef_Set((PopupDialog *)(s + 0x1C4), (int)((&g_GalleryText)->data), (int)assets->size);
    Gallery_SetState((ScreenState *)task, Gallery_UpdateOpen_method, 0);
}

typedef struct Pair {
    int a, b;
} Pair;

extern "C" {
extern Pair g_GalleryParts[5];
}

void Gallery_UpdateOpen(GalleryScreen *gallery)
{
    GalleryScreenParams request;
    GalleryScreenParams *snapshot = &request;
    request.column = gallery->params.column;
    request.row = gallery->params.row;
    request.image = gallery->params.image;
    request.motion = gallery->params.motion;
    request.option = gallery->params.option;
    request.index = gallery->params.index;
    request.voice = gallery->params.voice;
    request.active = gallery->params.active;
    request.variant = gallery->params.variant.v;
    switch (gallery->state.phase) {
    case 0: {
        Vec2A origin;
        origin.y = origin.x = 0.0f;
        (*(Vec2A *)&gallery->image) = origin;
        gallery->image.priority = 14;
        Surface_SetResource((Surface *)(Vec2A *)&gallery->image, -1);
        gallery->image.enabled = 1;
        gallery->image.flags |= g_SurfaceHidden;
        Layout_Setup(&gallery->layout, 0x448, 0x447, 0x2EE, 1, 1);
        unsigned int i = 0;
        Pair *entry = g_GalleryParts;
        do {
            Layout_SetPartNamed(&gallery->layout, (const char *)entry->a, entry->b);
            i++;
            ++entry;
        } while (i < 5);
        Gallery_SetPage(gallery, 0);
        Layout_PlayMotion(&gallery->layout, 0, 1, 0);
        Gallery_SetPhase((ScreenState *)((char *)&gallery->state), 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&gallery->layout)) {
            Layout_TryPlayMotion(&gallery->layout, 1, 1, 0);
            Gallery_SetState((ScreenState *)((char *)&gallery->state), Gallery_UpdateSelect_method, 0);
        }
        break;
    }
}

void Gallery_UpdateClose(GalleryScreen *screen)
{
    switch (screen->state.phase) {
    case 0:
        Layout_PlayMotion(&screen->layout, 2, 1, 0);
        Gallery_SetPhase(&screen->state, 1);
        break;
    case 1:
        if (Layout_IsMotionStop(&screen->layout))
            Gallery_SetState(&screen->state, Gallery_Unload_method, false);
        break;
    }
}

void Gallery_Unload(GalleryScreen *gallery)
{
    Layout_Release(&gallery->layout);
    FileRef_Free((FileRef *)&g_GalleryText);
    g_GalleryText.data = 0;
    g_GalleryText.size = 0;
    TexBank_Free(0x2EE);
    ResTable_Remove(0x447);
    LayoutRes_Unload(0x448);
    Gallery_SetState(&gallery->state, Gallery_ReleasePack_method, 0);
}

void Gallery_ReleasePack(GalleryScreen *screen)
{
    Pak_Release((int)((&s_pack_gallery_pak)));
    Gallery_SetState(&screen->state, Gallery_Finish_method, 0);
}

void Gallery_Finish(GalleryScreen *screen)
{
    struct GalleryScreenParams p;
    p.column = screen->params.column;
    p.row = screen->params.row;
    p.image = screen->params.image;
    p.motion = screen->params.motion;
    p.option = screen->params.option;
    p.index = screen->params.index;
    p.voice = screen->params.voice;
    p.active = screen->params.active;
    p.variant.v = 1;
    Gallery_SetParam(&screen->state, (const GalleryScreenParams *)&p);
}

struct TransitionSelection {
    GallerySelection selection;

    explicit TransitionSelection(const GallerySelection &source)
    {
        selection.first = source.first;
        selection.second = source.second;
        selection.image = source.image;
        selection.motion = source.motion;
        selection.option = source.option;
        selection.index = source.index;
        selection.voice = source.voice;
        selection.variant = source.variant;
    }
};

// namespace

void Gallery_UpdatePrevPage(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0: {
        GallerySelection selection;
        selection.first = gallery->sequence.selection.first;
        selection.second = gallery->sequence.selection.second;
        selection.image = gallery->sequence.selection.image;
        selection.motion = gallery->sequence.selection.motion;
        selection.option = gallery->sequence.selection.option;
        selection.index = gallery->sequence.selection.index;
        selection.voice = gallery->sequence.selection.voice;
        selection.variant = gallery->sequence.selection.variant;
        selection.active = 0;
        ScreenState *sequence = (ScreenState *)&gallery->sequence;
        Gallery_SetParam(sequence, (const GalleryScreenParams *)&selection);
        Layout_PlayMotion(&gallery->layout, 5, 1, 0);
        Gallery_SetPhase(sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &gallery->layout;
        if (Layout_GetFrame(layout) == 4) {
            GallerySelection selection;
            selection.image = gallery->sequence.selection.image;
            selection.motion = gallery->sequence.selection.motion;
            selection.index = gallery->sequence.selection.index;
            selection.voice = gallery->sequence.selection.voice;
            selection.active = gallery->sequence.selection.active;
            selection.variant = gallery->sequence.selection.variant;
            selection.first = selection.image;
            selection.second = selection.motion;
            selection.option = selection.index;
            Gallery_SetPage((GalleryScreen *)gallery, selection.index);
            Gallery_SetParam((ScreenState *)&gallery->sequence, (const GalleryScreenParams *)&selection);
        }
        if (Layout_IsMotionStop(layout)) {
            TransitionSelection next(gallery->sequence.selection);
            next.selection.active = 1;
            ScreenState *sequence = (ScreenState *)&gallery->sequence;
            Gallery_SetParam(sequence, (const GalleryScreenParams *)&next.selection);
            Layout_TryPlayMotion(layout, 1, 1, 0);
            Gallery_SetState(sequence, Gallery_UpdateSelect_method, 0);
        }
        break;
    }
    }
}

// namespace

void Gallery_UpdateNextPage(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0: {
        Layout_PlayMotion(&gallery->layout, 4, 1, 0);
        GallerySelection selection;
        selection.first = gallery->sequence.selection.first;
        selection.second = gallery->sequence.selection.second;
        selection.image = gallery->sequence.selection.image;
        selection.motion = gallery->sequence.selection.motion;
        selection.option = gallery->sequence.selection.option;
        selection.index = gallery->sequence.selection.index;
        selection.voice = gallery->sequence.selection.voice;
        selection.variant = gallery->sequence.selection.variant;
        selection.active = 0;
        ScreenState *sequence = (ScreenState *)&gallery->sequence;
        Gallery_SetParam(sequence, (const GalleryScreenParams *)&selection);
        Gallery_SetPhase(sequence, 1);
        break;
    }
    case 1: {
        Layout *layout = &gallery->layout;
        if (Layout_GetFrame(layout) == 4) {
            GallerySelection selection;
            selection.image = gallery->sequence.selection.image;
            selection.motion = gallery->sequence.selection.motion;
            selection.index = gallery->sequence.selection.index;
            selection.voice = gallery->sequence.selection.voice;
            selection.active = gallery->sequence.selection.active;
            selection.variant = gallery->sequence.selection.variant;
            selection.first = selection.image;
            selection.second = selection.motion;
            selection.option = selection.index;
            Gallery_SetPage((GalleryScreen *)gallery, selection.index);
            Gallery_SetParam((ScreenState *)&gallery->sequence, (const GalleryScreenParams *)&selection);
        }
        if (Layout_IsMotionStop(layout)) {
            TransitionSelection next(gallery->sequence.selection);
            next.selection.active = 1;
            ScreenState *sequence = (ScreenState *)&gallery->sequence;
            Gallery_SetParam(sequence, (const GalleryScreenParams *)&next.selection);
            Layout_TryPlayMotion(layout, 1, 1, 0);
            Gallery_SetState(sequence, Gallery_UpdateSelect_method, 0);
        }
        break;
    }
    }
}

void Gallery_UpdateMovie(Gallery *gallery)
{
    switch (gallery->sequence.phase) {
    case 0:
        gallery->delay = 30;
        Gallery_SetPhase((ScreenState *)&gallery->sequence, 1);
        break;
    case 1:
        if (--gallery->delay <= 0) {
            Atrac *bank = (Atrac *)&g_Sound->channels;
            gallery->voiceId = bank->voiceId;
            Sound_StopVoice(g_Sound, 0, 0);
            Gallery_SetPhase((ScreenState *)&gallery->sequence, 2);
        }
        break;
    case 2: {
        char path[128];
        GallerySelection *selection = &gallery->sequence.selection;
        int voice = selection->voice;
        memset(path, 0, sizeof(path));
        sprintf(path, s_movie_demo_02d_pmf, voice);
        Movie_Play((int)path);
        Gallery_SetPhase((ScreenState *)&gallery->sequence, 3);
        break;
    }
    case 3: {
        int id = gallery->voiceId;
        int play = 1;
        Sound_PlayVoice(g_Sound, id, 0, play, 30, 127);
        Gallery_SetState((ScreenState *)&gallery->sequence, Gallery_UpdateSelect_method, 0);
        break;
    }
    }
}

void Gallery_SetPage(GalleryScreen *gallery, int page)
{
    GalleryPart *parts = 0;
    int count = 0;
    if (!Gallery_GetPageTable(gallery, page, &parts, &count))
        return;
    Layout *layout = &gallery->layout;
    int pageBase = 0x1340017;
    Layout_SetPartNamed(layout, (const char *)g_GalleryPage01Part, page + pageBase);
    int i;
    for (i = 0; i < count; ++i) {
        GalleryPart *part = &parts[i];
        int name = part->name;
        int found = 0;
        int j;
        for (j = 0; j < part->count; ++j) {
            GalleryChoice *choice = &part->choices[j];
            int resource = choice->resource;
            if (choice->flag >= 0 && Flag_Get(choice->flag)) {
                Layout_SetPartImageNamed(layout, (const char *)name, resource);
                found = 1;
                break;
            }
            if (resource == 0x2EE002B) {
                Layout_SetPartImageNamed(layout, (const char *)name, resource);
                found = 1;
                break;
            }
        }
        if (!found)
            Layout_SetPartImageNamed(layout, (const char *)name, 0x2EE0005);
    }
}

int Gallery_GetPageTable(GalleryScreen *gallery, int kind, GalleryPart **list, int *count)
{
    switch (kind) {
    case 0:
        *list = (GalleryPart *)g_GalleryPage1;
        *count = 6;
        return 1;
    case 1:
        *list = (GalleryPart *)g_GalleryPage2;
        *count = 6;
        return 1;
    case 2:
        *list = (GalleryPart *)g_GalleryPage3;
        *count = 6;
        return 1;
    case 3:
        *list = (GalleryPart *)g_GalleryPage4;
        *count = 6;
        return 1;
    case 4:
        *list = (GalleryPart *)g_GalleryPage5;
        *count = 6;
        return 1;
    case 5:
        *list = (GalleryPart *)g_GalleryMovies;
        *count = 6;
        return 1;
    }
    return 0;
}

int Gallery_GetEntry(int a, unsigned int kind, int idx)
{
    int ok;
    int r[2];
    r[0] = 0;
    r[1] = 0;
    ok = Gallery_GetPageTable((GalleryScreen *)a, kind, (GalleryPart **)r, r + 1);
    if (ok == 0 || idx < 0 || r[1] <= idx) {
        return 0;
    }
    return r[0] + idx * 20;
}

int Gallery_GetEntryMovie(int gallery, int kind, int index)
{
    GalleryPart *entry = (GalleryPart *)Gallery_GetEntry(gallery, kind, index);
    if (!Gallery_CheckEntryFlags(gallery, (int)entry))
        return -1;
    return entry->movie;
}

struct S1 {
    char pad0[0x4];
    int path;
};

int Gallery_GetEntryPath(int p0, int arg1, int arg2)
{
    S1 *r0 = (S1 *)Gallery_GetEntry(p0, arg1, arg2);
    int r1 = Gallery_CheckEntryFlags(p0, (int)r0);
    if (r1 == 0) {
        return 0;
    }
    return r0->path;
}

int Gallery_IsEntryUnlocked(GalleryScreen *gallery, int b, int idx)
{
    return Gallery_CheckEntryFlags((unsigned int)gallery, Gallery_GetEntry((int)gallery, b, idx));
}

unsigned int Gallery_CheckEntryFlags(unsigned int unused, int entry)
{
    if (entry) {
        for (int i = 0; i < ((GalleryPart *)entry)->count; i++) {
            if (Flag_Get(((GalleryPart *)entry)->choices[i].flag))
                return 1;
        }
    }
    return 0;
}

unsigned int Gallery_IsEntryAlwaysShown(GalleryScreen *gallery, int kind, int index)
{
    GalleryPart *entry = (GalleryPart *)Gallery_GetEntry((int)gallery, kind, index);
    if (entry == 0 || entry->choices == 0 || entry->choices->resource != 0x2EE002B)
        return 0;
    return 1;
}

struct Ent {
    int flag;
    int image;
    int tex;
    const char *path;
    unsigned char kind;
};

struct Rec {
    int f0, f4;
    Ent *list;
    int count;
};

inline void Next(GalleryTexList *self)
{
    int k = self->count;
    if (++self->current >= k)
        self->current = 0;
    self->f1C = false;
}

void Gallery_UpdateView(void *s)
{
    GalleryScreenParams *cur = &((GalleryScreen *)s)->params;
    switch (((GalleryScreen *)s)->state.phase) {
    case 0:
        Layout_PlayMotion((Layout *)(&((GalleryScreen *)s)->layout), 3, 1, 0);
        const char *path =
            (const char *)Gallery_GetEntryPath((int)((GalleryScreen *)s), cur->option, cur->column * 2 + cur->row);
        if (path)
            Pak_Request(path, 0, -1, 0, 0);
        Gallery_SetPhase((ScreenState *)(&((GalleryScreen *)s)->state), 1);
        break;
    case 1:
        if (Layout_IsMotionStop((Layout *)(&((GalleryScreen *)s)->layout)) && Pak_PendingCount() == 0) {
            Rec *record = (Rec *)Gallery_GetEntry((int)((GalleryScreen *)s), cur->option, cur->column * 2 + cur->row);
            if (record) {
                for (int i = 0; i < record->count; i++) {
                    const char *path = record->list[i].path;
                    if (path && Flag_Get(record->list[i].flag)) {
                        int tex = record->list[i].tex;
                        if (TexBank_Load((char *)path, tex, 0)) {
                            tex <<= 16;
                            GalleryTexList_Add((&((GalleryScreen *)s)->textures), tex, record->list[i].kind);
                            if (((GalleryScreen *)s)->image.image < 0) {
                                Surface_SetResource((&((GalleryScreen *)s)->image), tex);
                                ((GalleryScreen *)s)->image.flags &= ~g_SurfaceHidden;
                            }
                        }
                    }
                }
            }
            Gallery_SetPhase((ScreenState *)(&((GalleryScreen *)s)->state), 2);
        }
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1))
            Gallery_SetPhase((ScreenState *)(&((GalleryScreen *)s)->state), 3);
        else if (MenuInput_IsCirclePressed(-1)) {
            if (((GalleryScreen *)s)->textures.count >= 2) {
                Next(&((GalleryScreen *)s)->textures);
                Se_Play(6);
                Surface_SetResource(
                    (&((GalleryScreen *)s)->image), GalleryTexList_GetCurrent((&((GalleryScreen *)s)->textures)));
            }
        }
        break;
    case 3:
        Layout_PlayMotion((Layout *)(&((GalleryScreen *)s)->layout), 6, 1, 0);
        Surface_SetResource((&((GalleryScreen *)s)->image), -1);
        ((GalleryScreen *)s)->image.flags |= g_SurfaceHidden;
        Gallery_SetPhase((ScreenState *)(&((GalleryScreen *)s)->state), 4);
        break;
    case 4:
        if (Layout_IsMotionStop((Layout *)(&((GalleryScreen *)s)->layout))) {
            int e = cur->option, idx = cur->column * 2 + cur->row;
            Rec *record = (Rec *)Gallery_GetEntry((int)((GalleryScreen *)s), e, idx);
            if (record)
                for (int i = 0; i < record->count; i++)
                    TexBank_Free(record->list[i].tex);
            const char *path = (const char *)Gallery_GetEntryPath((int)((GalleryScreen *)s), e, idx);
            if (path) {
                char buf[128];
                memset(buf, 0, 128);
                sprintf(buf, s_s_pak, path);
                Pak_Release((int)buf);
            }
            GalleryTexList_Clear((&((GalleryScreen *)s)->textures));
            Gallery_SetState((ScreenState *)(&((GalleryScreen *)s)->state), Gallery_UpdateSelect_method, false);
        }
        break;
    }
}

void Gallery_StaticInit(void)
{
    g_GalleryText.data = 0;
    g_GalleryText.size = 0;
}

void GalleryState_Dtor(void *p, int flag)
{
    if (p && (flag & 1))
        Mem_Free(p);
}

struct O;
typedef void (O::*Fn)();

void Gallery_CallState(const void *f, GalleryScreen *gallery)
{
    if (*((const Fn *)f))
        (((O *)gallery)->**((const Fn *)f))();
}

void Gallery_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force)
{
    bool same = state->current == *method;
    bool changed = !same;
    if (force)
        changed = true;
    if (changed) {
        state->previous = state->current;
        state->current = *method;
        state->phase = 0;
    }
}

void Gallery_SetState(ScreenState *state, ScreenStateFunc method, bool force)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    Gallery_SetStateRef(state, &copy, force);
}

void Gallery_SetPhase(ScreenState *screenState, int x)
{
    screenState->phase = x;
}

void Gallery_SetParam(ScreenState *state, const GalleryScreenParams *galleryScreenParams)
{
    if (*galleryScreenParams != ((StateOf<GalleryScreenParams> *)state)->params) {
        GalleryScreenParams *params = &((StateOf<GalleryScreenParams> *)state)->params;
        *params = *galleryScreenParams;
    }
}

bool Gallery_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method)
{
    return state->current == *method;
}

bool Gallery_IsState(ScreenState *state, ScreenStateFunc method)
{
    ScreenStateFunc copy, unused;
    unused = method;
    copy = method;
    return Gallery_StateRefEquals(state, &copy);
}

inline int Index(const GalleryScreenParams *galleryScreenParams)
{
    return galleryScreenParams->column * 2 + galleryScreenParams->row;
}

void Gallery_UpdateSelect(GalleryScreen *gallery)
{
    GalleryScreenParams *cur = &gallery->params;
    if (MenuInput_IsCrossPressed(1)) {
        Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdateClose_method, false);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int e = cur->option, idx = Index(cur);
        if (Gallery_GetEntryPath((int)gallery, e, idx)) {
            Se_Play(SE_CONFIRM);
            Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdateView_method, false);
        } else {
            int id = Gallery_GetEntryMovie((int)gallery, e, idx);
            if (id >= 0) {
                Se_Play(SE_CONFIRM);
                GalleryScreenParams t = gallery->params;
                t.voice = id;
                Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&t);
                Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdateMovie_method, false);
            } else
                Se_Play(SE_REFUSED);
        }
    } else {
        bool ch = false;
        GalleryScreenParams t = gallery->params;
        int a = t.column, b = t.row, e = t.option;
        if (MenuInput_IsLPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdatePrevPage_method, false);
            if (--t.option < 0)
                t.option = 5;
            Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else if (MenuInput_IsRPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdateNextPage_method, false);
            if (++t.option >= 6)
                t.option = 0;
            Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&t);
            ch = true;
        } else {
            if (MenuInput_SelectLeftRightRepeat(&t.column, 2, 0, 1)) {
                if (a == 0 && t.column == 2) {
                    Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdatePrevPage_method, false);
                    if (--t.option < 0)
                        t.option = 5;
                    ch = true;
                } else if (a == 2 && t.column == 0) {
                    Gallery_SetState((ScreenState *)&gallery->state, Gallery_UpdateNextPage_method, false);
                    if (++t.option >= 6)
                        t.option = 0;
                    ch = true;
                }
                Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&t);
            }
            if (MenuInput_SelectUpDownWrap((Selection *)&t.row, 1, 0))
                Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&t);
        }
        if (ch) {
            GalleryScreenParams n = gallery->params;
            n.image = n.column;
            n.motion = n.row;
            n.index = n.option;
            n.column = a;
            n.row = b;
            n.option = e;
            Gallery_SetParam((ScreenState *)&gallery->state, (const GalleryScreenParams *)&n);
        }
    }
}
