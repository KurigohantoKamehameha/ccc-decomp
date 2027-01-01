#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
#include "game/dispatch.h"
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

#ifdef CCC_PORT
#include "../../port/compat/menu_pointer.h"
#endif

extern "C" {
extern int g_GallerySelectPart;
extern int g_GalleryPage01Part;
extern int g_GalleryPage1[UNSIZED];
extern int g_GalleryPage2[UNSIZED];
extern int g_GalleryPage3[UNSIZED];
extern int g_GalleryPage4[UNSIZED];
extern int g_GalleryPage5[UNSIZED];
extern int g_GalleryMovies[UNSIZED];
extern char s_pack_gallery[UNSIZED];
extern char s_pack_gallery_pak[];
extern const ScreenStateFunc Gallery_LoadAssets_method;
extern const ScreenStateFunc Gallery_UpdateSelect_method;
extern const ScreenStateFunc Gallery_Unload_method;
extern const ScreenStateFunc Gallery_ReleasePack_method;
extern const ScreenStateFunc Gallery_Finish_method;
extern const char s_movie_demo_02d_pmf[UNSIZED];
extern const char s_s_pak[UNSIZED];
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
    Gallery_CallState(&screen->state, screen);
    layout = &screen->layout;
    Layout_Update(layout);
    data = &screen->params;
    float column = (float)data->column;
    float row = (float)data->row;
    float cursorX = column * 126.0f;
    float cursorY = row * 74.0f;
    position[0] = cursorX;
    position[1] = cursorY;

    Layout_SetPartOffsetNamed(layout, (const char *)AS_POINTER(g_GallerySelectPart), (const Vec2 *)position);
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

Addr Gallery_Ctor(GalleryScreen *screen)
{
    Task_Ctor((Task *)screen, 0);
    screen->vtable = &Gallery_vtable;
    Layout_Init(&screen->layout);
    Surface_Ctor(&screen->image);
    GalleryState_Ctor((StateOf<GalleryScreenParams> *)&screen->state);
    Layout_Ctor(&screen->indicator);
    screen->f1A0 = 0;
    GalleryTexList_Ctor(&screen->textures);
    FileBuf_Ctor(&screen->text);
    screen->voiceId = 0xffffffff;
    screen->delay = 0;
    Task_AddChild(g_RootTask, (Task *)screen);
    Task_SetPriority((Task *)screen, 7);
    Gallery_SetState(&screen->state, Gallery_LoadPack_method, 0);
    LoadScreen_SetMode(1);
    return (Addr)screen;
}

void Gallery_Dtor(GalleryScreen *screen, int flags)
{
    if (screen) {
        screen->vtable = Gallery_vtable;
        FileBuf_Dtor((Addr)&screen->text, 2);
        Layout_Dtor(&screen->indicator, 2);
        GalleryState_Dtor(&screen->state, 2);
        Surface_Dtor(&screen->image, 2);
        Layout_Delete(&screen->layout, 2);
        Task_Dtor((Task *)screen, 0);
        if (flags & 1)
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

extern char s_interface_gallery_gallery_data_dat[UNSIZED];
extern char s_interface_gallery_gallery_mot_mob[UNSIZED];
extern char s_interface_gallery_gallery_tex_txb[UNSIZED];
extern char s_interface_gallery_msg_bin[UNSIZED];
extern const ScreenStateFunc Gallery_Unload_method;
extern const ScreenStateFunc Gallery_UpdateOpen_method;

void Gallery_LoadAssets(GalleryScreen *screen)
{
    AssetBuffer *assets = &g_GalleryText;
    g_GalleryText.data = 0;
    assets->size = 0;
    Addr loaded = (Addr)LayoutRes_Load(s_interface_gallery_gallery_data_dat, 0x448, (int)1);
    ScreenState *state = &screen->state;
    if (!loaded || !ResTable_Add(s_interface_gallery_gallery_mot_mob, 0x447) ||
        !TexBank_Load(s_interface_gallery_gallery_tex_txb, 0x2EE, 0))
        Gallery_SetState(state, Gallery_Unload_method, 0);
    if (!FileRef_Load((Addr)s_interface_gallery_msg_bin, (FileRef *)&assets->data, (Addr)&assets->size))
        Gallery_SetState(state, Gallery_Unload_method, 0);
    FileRef_Set((PopupDialog *)&screen->text, (Addr)(g_GalleryText.data), (int)assets->size);
    Gallery_SetState(state, Gallery_UpdateOpen_method, 0);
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
        Surface_SetResource(&gallery->image, -1);
        gallery->image.enabled = 1;
        gallery->image.flags |= g_SurfaceHidden;
        Layout_Setup(&gallery->layout, 0x448, 0x447, 0x2EE, 1, 1);
        unsigned int i = 0;
        Pair *entry = g_GalleryParts;
        do {
            Layout_SetPartNamed(&gallery->layout, (const char *)AS_POINTER(entry->a), entry->b);
            i++;
            ++entry;
        } while (i < 5);
        Gallery_SetPage(gallery, 0);
        Layout_PlayMotion(&gallery->layout, 0, 1, 0);
        Gallery_SetPhase(&gallery->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&gallery->layout)) {
            Layout_TryPlayMotion(&gallery->layout, 1, 1, 0);
            Gallery_SetState(&gallery->state, Gallery_UpdateSelect_method, 0);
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
    Pak_Release((Addr)(&s_pack_gallery_pak));
    Gallery_SetState(&screen->state, Gallery_Finish_method, 0);
}

void Gallery_Finish(GalleryScreen *screen)
{
    struct GalleryScreenParams next;
    next.column = screen->params.column;
    next.row = screen->params.row;
    next.image = screen->params.image;
    next.motion = screen->params.motion;
    next.option = screen->params.option;
    next.index = screen->params.index;
    next.voice = screen->params.voice;
    next.active = screen->params.active;
    next.variant.v = 1;
    Gallery_SetParam(&screen->state, &next);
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
        Movie_Play((Addr)path);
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
    Layout_SetPartNamed(layout, (const char *)AS_POINTER(g_GalleryPage01Part), page + pageBase);
    int i;
    for (i = 0; i < count; ++i) {
        GalleryPart *part = &parts[i];
        Addr name = part->name;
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

Addr Gallery_GetEntry(Addr gallery, unsigned int kind, int index)
{
    int pageTable;

    struct {
        GalleryPart *list;
        int count;
    } table;

    table.list = 0;
    table.count = 0;
    pageTable = Gallery_GetPageTable((GalleryScreen *)gallery, kind, &table.list, &table.count);
    if (pageTable == 0 || index < 0 || table.count <= index) {
        return 0;
    }
    return (Addr)table.list + index * 20;
}

int Gallery_GetEntryMovie(Addr gallery, int kind, int index)
{
    GalleryPart *entry = (GalleryPart *)Gallery_GetEntry(gallery, kind, index);
    if (!Gallery_CheckEntryFlags(gallery, (GalleryPart *)(Addr)entry))
        return -1;
    return entry->movie;
}

struct S1 {
    char pad0[0x4];
    int path;
};

Addr Gallery_GetEntryPath(Addr gallery, int category, int index)
{
    S1 *entry = (S1 *)Gallery_GetEntry(gallery, category, index);
    int isOpen = Gallery_CheckEntryFlags(gallery, (GalleryPart *)(Addr)entry);
    if (isOpen == 0) {
        return 0;
    }
    return entry->path;
}

int Gallery_IsEntryUnlocked(GalleryScreen *gallery, int kind, int index)
{
    return Gallery_CheckEntryFlags((UAddr)gallery, (GalleryPart *)Gallery_GetEntry((Addr)gallery, kind, index));
}

unsigned int Gallery_CheckEntryFlags(UAddr unused, GalleryPart *entry)
{
    if (entry) {
        for (int i = 0; i < entry->count; i++) {
            if (Flag_Get(entry->choices[i].flag))
                return 1;
        }
    }
    return 0;
}

unsigned int Gallery_IsEntryAlwaysShown(GalleryScreen *gallery, int kind, int index)
{
    GalleryPart *entry = (GalleryPart *)Gallery_GetEntry((Addr)gallery, kind, index);
    if (entry == 0 || entry->choices == 0 || entry->choices->resource != 0x2EE002B)
        return 0;
    return 1;
}

struct Ent {
    int flag;
    int image;
    int tex;
    REF(const char) path;
    unsigned char kind;
};

struct Rec {
    int f0, f4;
    REF(Ent) list;
    int count;
};

inline void Next(GalleryTexList *self)
{
    int count = self->count;
    if (++self->current >= count)
        self->current = 0;
    self->f1C = false;
}

void Gallery_UpdateView(GalleryScreen *galleryScreen)
{
    GalleryScreenParams *cur = &galleryScreen->params;
    switch (galleryScreen->state.phase) {
    case 0: {
        Layout_PlayMotion(&galleryScreen->layout, 3, 1, 0);
        const char *path =
            (const char *)Gallery_GetEntryPath((Addr)galleryScreen, cur->option, cur->column * 2 + cur->row);
        if (path)
            Pak_Request(path, 0, -1, 0, 0);
        Gallery_SetPhase(&galleryScreen->state, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(&galleryScreen->layout) && Pak_PendingCount() == 0) {
            Rec *record = (Rec *)Gallery_GetEntry((Addr)galleryScreen, cur->option, cur->column * 2 + cur->row);
            if (record) {
                for (int i = 0; i < record->count; i++) {
                    const char *path = record->list[i].path;
                    if (path && Flag_Get(record->list[i].flag)) {
                        int tex = record->list[i].tex;
                        if (TexBank_Load((char *)path, tex, 0)) {
                            tex <<= 16;
                            GalleryTexList_Add(&galleryScreen->textures, tex, record->list[i].kind);
                            if (galleryScreen->image.image < 0) {
                                Surface_SetResource(&galleryScreen->image, tex);
                                galleryScreen->image.flags &= ~g_SurfaceHidden;
                            }
                        }
                    }
                }
            }
            Gallery_SetPhase(&galleryScreen->state, 2);
        }
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1))
            Gallery_SetPhase(&galleryScreen->state, 3);
        else if (MenuInput_IsCirclePressed(-1)) {
            if (galleryScreen->textures.count >= 2) {
                Next(&galleryScreen->textures);
                Se_Play(6);
                Surface_SetResource(&galleryScreen->image, GalleryTexList_GetCurrent(&galleryScreen->textures));
            }
        }
        break;
    case 3:
        Layout_PlayMotion(&galleryScreen->layout, 6, 1, 0);
        Surface_SetResource(&galleryScreen->image, -1);
        galleryScreen->image.flags |= g_SurfaceHidden;
        Gallery_SetPhase(&galleryScreen->state, 4);
        break;
    case 4:
        if (Layout_IsMotionStop(&galleryScreen->layout)) {
            int e = cur->option, idx = cur->column * 2 + cur->row;
            Rec *record = (Rec *)Gallery_GetEntry((Addr)galleryScreen, e, idx);
            if (record)
                for (int i = 0; i < record->count; i++)
                    TexBank_Free(record->list[i].tex);
            const char *path = (const char *)Gallery_GetEntryPath((Addr)galleryScreen, e, idx);
            if (path) {
                char buf[128];
                memset(buf, 0, 128);
                sprintf(buf, s_s_pak, path);
                Pak_Release((Addr)buf);
            }
            GalleryTexList_Clear(&galleryScreen->textures);
            Gallery_SetState(&galleryScreen->state, Gallery_UpdateSelect_method, false);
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

void Gallery_CallState(const void *state, GalleryScreen *gallery)
{
    if (HAS_METHOD(state))
        CALL_METHOD(((O *)gallery), state);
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

void Gallery_SetPhase(ScreenState *screenState, int phase)
{
    screenState->phase = phase;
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
#ifdef CCC_PORT
    static const MenuGrid grid = {51.0f, 71.0f, 126.0f, 75.0f, 3, 2, 1, 0};
    MenuPointer_ReportGrid(&grid, cur->column, cur->row);
#endif
    if (MenuInput_IsCrossPressed(1)) {
        Gallery_SetState(&gallery->state, Gallery_UpdateClose_method, false);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int option = cur->option, idx = Index(cur);
        if (Gallery_GetEntryPath((Addr)gallery, option, idx)) {
            Se_Play(SE_CONFIRM);
            Gallery_SetState(&gallery->state, Gallery_UpdateView_method, false);
        } else {
            int id = Gallery_GetEntryMovie((Addr)gallery, option, idx);
            if (id >= 0) {
                Se_Play(SE_CONFIRM);
                GalleryScreenParams t = gallery->params;
                t.voice = id;
                Gallery_SetParam(&gallery->state, &t);
                Gallery_SetState(&gallery->state, Gallery_UpdateMovie_method, false);
            } else
                Se_Play(SE_REFUSED);
        }
    } else {
        bool ch = false;
        GalleryScreenParams t = gallery->params;
        int column = t.column, b = t.row, option = t.option;
        if (MenuInput_IsLPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState(&gallery->state, Gallery_UpdatePrevPage_method, false);
            if (--t.option < 0)
                t.option = 5;
            Gallery_SetParam(&gallery->state, &t);
            ch = true;
        } else if (MenuInput_IsRPressed(1)) {
            t.image = 0;
            t.motion = 0;
            Gallery_SetState(&gallery->state, Gallery_UpdateNextPage_method, false);
            if (++t.option >= 6)
                t.option = 0;
            Gallery_SetParam(&gallery->state, &t);
            ch = true;
        } else {
            if (MenuInput_SelectLeftRightRepeat(&t.column, 2, 0, 1)) {
                if (column == 0 && t.column == 2) {
                    Gallery_SetState(&gallery->state, Gallery_UpdatePrevPage_method, false);
                    if (--t.option < 0)
                        t.option = 5;
                    ch = true;
                } else if (column == 2 && t.column == 0) {
                    Gallery_SetState(&gallery->state, Gallery_UpdateNextPage_method, false);
                    if (++t.option >= 6)
                        t.option = 0;
                    ch = true;
                }
                Gallery_SetParam(&gallery->state, &t);
            }
            if (MenuInput_SelectUpDownWrap((Selection *)&t.row, 1, 0))
                Gallery_SetParam(&gallery->state, &t);
        }
        if (ch) {
            GalleryScreenParams n = gallery->params;
            n.image = n.column;
            n.motion = n.row;
            n.index = n.option;
            n.column = column;
            n.row = b;
            n.option = option;
            Gallery_SetParam(&gallery->state, &n);
        }
    }
}
