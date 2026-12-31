#include "game/addr.h"
#include "game/unsized.h"
#include "game/force_inline.h"
#include "game/sg.h"
#include "game/atrac.h"
#include "game/sg_files.h"
#include "game/screen_state.h"
#include "game/byte_flag.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/text_field_funcs.h"
#include "game/flag_funcs.h"
#include "game/scroll_bar_funcs.h"
#include "game/sound_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/fade_rect_funcs.h"
#include "game/res_table_funcs.h"
#include "game/tex_bank_funcs.h"
#include "game/pak_funcs.h"
#include "game/libc_funcs.h"
#include "game/se_funcs.h"
#include "game/layout_res_funcs.h"
#include "game/file_funcs.h"
#include "game/sg_funcs.h"
#include "game/asset_selection.h"
#include "game/sg_entry_funcs.h"
#include "game/layout_globals.h"
#include "game/sg_globals.h"
#include "game/sound_globals.h"
#include "game/text_globals.h"
#include "game/se_ids.h"
#include "game/story_flags.h"

extern "C" {

extern const char s_sg01_b[UNSIZED], s_sg02_b[UNSIZED], s_sg03_b[UNSIZED], s_sg04_a[UNSIZED], s_sg04_b[UNSIZED],
    s_point4[UNSIZED], s_help[UNSIZED], s_fmt_s_s_3[UNSIZED], s_pak_2[UNSIZED];
extern const ScreenStateFunc Sg_UpdateClose_method;
extern unsigned int g_SgPage1TextSizeReady, g_SgPage2TextSizeReady, g_SgPage3TextSizeReady, g_SgPage4TextSizeReady;
extern Pos2W g_SgPage1TextSize, g_SgPage2TextSize, g_SgPage3TextSize, g_SgPage4TextSize;
int SgEntry_IsUnlockedByFlag71(int);
void Layout_ShowPartNamed(Layout *, const char *, int);
void Layout_PlayMotion(Layout *, int, bool, bool);
bool Layout_IsMotionStop(Layout *);
int Layout_Release(Layout *);
void Layout_SetFlags(Layout *, unsigned int);
void Layout_ClearFlags(Layout *, unsigned int);
}

inline int Current(Sg *sg)
{
    int r = 9;
    SgParams *q = &sg->params;
    int i = q->entry;
    if (i >= 0 && i < sg->list.count)
        r = sg->list.ids[i];
    return r;
}

inline void FreePool(SgFiles *pool)
{
    for (int i = 4; i >= 0; i--) {
        File_Free(pool->text[i]);
        pool->text[i] = 0;
        pool->size[i] = 0;
    }
    if (pool->lines.data) {
        File_Free(pool->lines.data);
        pool->lines.data = 0;
        pool->lines.size = 0;
    }
}

inline void PlayVoiceLine(Sound *sound, int voice, int channel, bool loop, int fade, int volume)
{
    Sound_PlayVoice(sound, voice, channel, loop, fade, volume);
}

inline void SetTextPage(SgParams &params, signed char page)
{
    params.textPage = page;
}

static inline void CloseProfileWhenStopped(Sg *sg)
{
    if (Layout_IsMotionStop(&sg->profileLayout)) {
        if (sg->openMode == 1) {
            Sg_SetState(&sg->state, Sg_UpdateClose_method, 0);
        } else {
            Layout_PlayMotion(&sg->layout, 0, 1, 0);
            Sg_SetPhase(&sg->state, 2);
        }
        Layout_Release(&sg->profileBarLayout);
        Layout_Release(&sg->profileLayout);
        FreePool(&g_SgFiles);
        TexBank_Free(0x265);
        ResTable_Remove(0x42C);
        LayoutRes_Unload(0x42C);
        const char *name = Sg_GetCharaPakName(sg, Sg_GetSelectedUnlockedIndex(sg));
        char pakPath[0x80];
        memset(pakPath, 0, 0x80);
        sprintf(pakPath, s_fmt_s_s_3, name, s_pak_2);
        Pak_Release((Addr)pakPath);
    }
}

static inline void ShowUnlockedPages(Sg *sg, const AssetSelection &entry)
{
    if (entry.unlocked) {
        int level = entry.level;
        if (level >= 3) {
            Layout_ShowPartNamed(&sg->profileLayout, s_sg04_a, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_sg04_b, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_point4, 1);
            Layout_ShowPartNamed(&sg->profileLayout, s_sg03_b, 0);
            if (Sg_GetSelectedUnlockedIndex(sg) == 7)
                Layout_ShowPartNamed(&sg->profileLayout, s_help, 0);
        }
        if (level >= 2)
            Layout_ShowPartNamed(&sg->profileLayout, s_sg02_b, 0);
        if (level > 0)
            Layout_ShowPartNamed(&sg->profileLayout, s_sg01_b, 0);
    }
}

static inline void OpenVoiceList(Sg *sg, SgParams &params)
{
    params.menuRow = 0;
    params.voiceRow = 0;
    params.scroll = 0;
    params.textPage = -1;
    Layout_PlayMotion(&sg->layoutB0, 0, 1, 0);
    Layout_ClearFlags(&sg->layoutB0, g_LayoutHidden);
    FadeRect_FadeIn(&sg->fade);
    Sg_SetPhase(&sg->state, 4);
    {
        Atrac *atrac = (Atrac *)&g_Sound->channels;
        sg->savedVoice = atrac->voiceId;
    }
    Sound_StopVoice(g_Sound, 0, 0x1E);
}

static inline void HandleVoiceListInput(Sg *sg, SgParams &params)
{
    if (MenuInput_IsCrossPressed(1)) {
        Sg_SetPhase(&sg->state, 6);
    } else if (MenuInput_IsCirclePressed(-1)) {
        int voiceRow = params.voiceRow;
        if (Sg_GetEntryText((Addr)sg, voiceRow, 0))
            Sg_PlayVoice(sg, voiceRow);
        else
            Se_Play(SE_REFUSED);
    } else {
        MenuInput_SelectUpDownWrap((Selection *)&params.voiceRow, 10, 0);
    }
}

static inline void SetupTextScrollBar(Sg *sg)
{
    if (!g_SgPage4TextSizeReady) {
        float width = g_DefaultTextSize;
        float height2 = width + 12.0f;
        g_SgPage4TextSizeReady = 1;
        g_SgPage4TextSize.x = width;
        g_SgPage4TextSize.y = height2;
    }
    int height = TextField_CalcHeight((Addr)sg->texts[3].body, 0x1C);
    ScrollBar_SetupEx(&sg->scrollBar, 177.0f, height * g_SgPage4TextSize.y, 0xFFBEB450, height - 7, 0xFF323232, 1, 8);
    Pos2W pos;
    pos.x = 452.0f;
    pos.y = 58.0f;
    ScrollBar_SetPos(&sg->scrollBar, &pos);
}

static inline void SetupProfileParts(Sg *sg, AssetSelection &entry)
{
    if (Flag_Get(FLAG_GAME_CLEARED) && SgEntry_IsUnlockedByFlag71(Current(sg))) {
        entry.unlocked = 1;
        entry.level = 3;
        entry.cleared = 1;
    }
    Layout_ShowPartNamed(&sg->profileLayout, s_sg01_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg02_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg03_b, 1);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg04_a, 0);
    Layout_ShowPartNamed(&sg->profileLayout, s_sg04_b, 0);
    Layout_ShowPartNamed(&sg->profileLayout, s_point4, 0);
    ShowUnlockedPages(sg, entry);
    Layout *layout;
}

static inline void SetupPage3ScrollBar(Sg *sg, SgParams &params)
{
    if (!g_SgPage3TextSizeReady) {
        float width = g_DefaultTextSize;
        float lineHeight = width + 12.0f;
        g_SgPage3TextSizeReady = 1;
        g_SgPage3TextSize.x = width;
        g_SgPage3TextSize.y = lineHeight;
    }
    int height = TextField_CalcHeight((Addr)sg->texts[2].body, 0x1C);
    ScrollBar_SetupEx(&sg->scrollBar, 177.0f, height * g_SgPage3TextSize.y, 0xFFBEB450, height - 7, 0xFF323232, 1, 8);
    Pos2W pos;
    pos.x = 452.0f;
    pos.y = 58.0f;
    ScrollBar_SetPos(&sg->scrollBar, &pos);
    ScrollBar_SetAdditive(&sg->scrollBar);
    Sg_SetPhase(&sg->state, 18);
    params.scroll = 0;
}

FORCE_INLINE void HandleProfileMenuInput(Sg *sg, SgParams &params, const AssetSelection &selection, const int &playSe)
{
    if (MenuInput_IsCrossPressed(playSe)) {
        Layout_PlayMotion(&sg->profileLayout, 1, 1, 0);
        Sg_SetPhase(&sg->state, 1);
    } else if (MenuInput_IsCirclePressed(-1)) {
        Se_Play(SE_CONFIRM);
        switch (params.menuRow) {
        case 0:
            Sg_SetPhase(&sg->state, 3);
            break;
        case 1: {
            if (!g_SgPage1TextSizeReady) {
                float width = g_DefaultTextSize;
                float lineHeight = width + 12.0f;
                g_SgPage1TextSizeReady = 1;
                g_SgPage1TextSize.x = width;
                g_SgPage1TextSize.y = lineHeight;
            }
            int count = TextField_CalcHeight((Addr)sg->texts[0].body, 0x1C);
            ScrollBar_SetupEx(
                &sg->scrollBar, 177.0f, count * g_SgPage1TextSize.y, 0xFFBEB450, count - 7, 0xFF323232, 1, 8);
            Pos2W pos;
            pos.x = 452.0f;
            pos.y = 58.0f;
            ScrollBar_SetPos(&sg->scrollBar, &pos);
            ScrollBar_SetAdditive(&sg->scrollBar);
            params.scroll = 0;
            Sg_SetPhase(&sg->state, 8);
            break;
        }
        case 2: {
            if (!g_SgPage2TextSizeReady) {
                float width = g_DefaultTextSize;
                float lineHeight = width + 12.0f;
                g_SgPage2TextSizeReady = 1;
                g_SgPage2TextSize.x = width;
                g_SgPage2TextSize.y = lineHeight;
            }
            int count = TextField_CalcHeight((Addr)sg->texts[1].body, 0x1C);
            ScrollBar_SetupEx(
                &sg->scrollBar, 177.0f, count * g_SgPage2TextSize.y, 0xFFBEB450, count - 7, 0xFF323232, 1, 8);
            Pos2W pos;
            pos.x = 452.0f;
            pos.y = 58.0f;
            ScrollBar_SetPos(&sg->scrollBar, &pos);
            ScrollBar_SetAdditive(&sg->scrollBar);
            Sg_SetPhase(&sg->state, 13);
            params.scroll = 0;
            break;
        }
        case 3: {
            SetupPage3ScrollBar(sg, params);
            break;
        }
        case 4: {
            SetupTextScrollBar(sg);
            ScrollBar_SetAdditive(&sg->scrollBar);
            Sg_SetPhase(&sg->state, 23);
            params.scroll = 0;
            break;
        }
        }
    } else {
        int count = selection.level;
        if (count > 0) {
            int selectedUnlockedIndex = Sg_GetSelectedUnlockedIndex(sg);
            if (count == 3 && selectedUnlockedIndex == 8)
                count = 4;
            MenuInput_SelectUpDownWrap((Selection *)&params.menuRow, count, 0);
        }
    }
}

static inline void CloseVoiceList(Sg *sg)
{
    Layout *layout = &sg->layoutB0;
    int isMotionStop = Layout_IsMotionStop(layout);
    if (isMotionStop) {
        Layout_SetFlags(layout, g_LayoutHidden);
        Sg_SetPhase(&sg->state, 0);
        int savedVoice = sg->savedVoice;
        if (savedVoice >= 0)
            PlayVoiceLine(g_Sound, savedVoice, 0, 1, 0x1E, 0x7F);
    }
}

#define TEXT_PAGE_PHASES(first, SHOW_PAGE)                                                                             \
    case first:                                                                                                        \
        Layout_PlayMotion(&sg->layout110, 0, 1, 0);                                                                    \
        Layout_ClearFlags(&sg->layout110, g_LayoutHidden);                                                             \
        FadeRect_FadeIn(&sg->fade);                                                                                    \
        SHOW_PAGE;                                                                                                     \
        Sg_SetPhase(&sg->state, first + 1);                                                                            \
        break;                                                                                                         \
    case first + 1:                                                                                                    \
        if (Layout_IsMotionStop(&sg->layout110))                                                                       \
            Sg_SetPhase(&sg->state, first + 2);                                                                        \
        break;                                                                                                         \
    case first + 2:                                                                                                    \
        if (MenuInput_IsCrossPressed(1))                                                                               \
            Sg_SetPhase(&sg->state, first + 3);                                                                        \
        break;                                                                                                         \
    case first + 3:                                                                                                    \
        Layout_PlayMotion(&sg->layout110, 1, 1, 0);                                                                    \
        FadeRect_FadeOut(&sg->fade);                                                                                   \
        Sg_SetPhase(&sg->state, first + 4);                                                                            \
        break;                                                                                                         \
    case first + 4:                                                                                                    \
        if (Layout_IsMotionStop(&sg->layout110)) {                                                                     \
            Layout_SetFlags(&sg->layout110, g_LayoutHidden);                                                           \
            q.textPage = -1;                                                                                           \
            Sg_SetPhase(&sg->state, 0);                                                                                \
        }                                                                                                              \
        break;

void Sg_UpdateProfile(Sg *sg, int unused)
{
    SgParams q = sg->params;
    AssetSelection g = SgEntry_Get(Sg_GetSelectedEntry(sg));
    SetupProfileParts(sg, g);
    switch (sg->state.phase) {
    case 0: {
        int playSe = 1;
        HandleProfileMenuInput(sg, q, g, playSe);
        break;
    }
    case 1:
        CloseProfileWhenStopped(sg);
        break;
    case 2:
        if (Layout_IsMotionStop(&sg->layout)) {
            sg->mode = 0;
            Layout_SetFlags(&sg->profileBarLayout, g_LayoutHidden);
            Sg_SetPhase(&sg->state, 0);
        }
        break;
    case 3:
        OpenVoiceList(sg, q);
        break;
    case 4:
        if (Layout_IsMotionStop(&sg->layoutB0))
            Sg_SetPhase(&sg->state, 5);
        break;
    case 5:
        HandleVoiceListInput(sg, q);
        break;
    case 6:
        Layout_PlayMotion(&sg->layoutB0, 1, 1, 0);
        FadeRect_FadeOut(&sg->fade);
        Sg_SetPhase(&sg->state, 7);
        break;
    case 7: {
        {
            CloseVoiceList(sg);
        }
        break;
    }
        TEXT_PAGE_PHASES(8, q.textPage = 0)
        TEXT_PAGE_PHASES(13, SetTextPage(q, 1))
        TEXT_PAGE_PHASES(18, SetTextPage(q, 2))
        TEXT_PAGE_PHASES(23, SetTextPage(q, 3))
    }
    Sg_SetParam(&sg->state, &q);
    SgEntry_Dtor(&g, 2);
}

#undef TEXT_PAGE_PHASES

#undef TEXT_PAGE_PHASES
