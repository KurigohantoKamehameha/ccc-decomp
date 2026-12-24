#include "game/save.h"
#include "game/layout.h"
#include "game/vec_copy.h"
extern "C" {
#include "game/pad.h"
#include "game/popup_dialog_funcs.h"
#include "game/mob_funcs.h"
#include "game/save_funcs.h"
#include "game/sound_funcs.h"
#include "game/pad_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/chunk_funcs.h"

union Color {
    int word;
    unsigned char rgba[4];
};

struct Ind : Layout {
    void Tint(Color c);
};

struct ModeSelect {
    char p[0x34];
    unsigned char done;
    char q[0x13];
    Mob *mob;
    int f4C;
    Ind ind;
    char text[0x10];
    char dialog[0x130];
    int state, difficulty;
};

extern void *g_Sound;
extern const char s_shar_csr[1], s_shar_32x32[1];
void MenuIndicator_Update(void *);
Color Mob_GetPartColor(void *, int);
void Layout_SetPartAlpha(Layout *, int, Color);
}

inline void Ind::Tint(Color c)
{
    for (int i = 0; i < partCount; i++)
        Layout_SetPartAlpha(this, i, c);
}

inline bool Hit(int i)
{
    return g_Pad.btn[i].pressed == 0;
}

inline void Play(int id, bool ch)
{
    Sound_PlaySeIndex((Sound *)g_Sound, id, ch, 0, 0x7F, 0x40);
}

inline void Add(Pos3W &d, Pos3W &a, Pos3W &b)
{
    Pos3W r;
    Vfpu_Vec3Add(&r, &a, &b);
    d = Pos3W(r.x, r.y, r.z);
}

extern "C" void ModeSelect_Update(ModeSelect *modeSelect)
{
    switch (modeSelect->state) {
    case 0:
        Mob_Play(modeSelect->mob, -1, 1, 0);
        modeSelect->state = 10;
    case 10:
        if (modeSelect->mob->flags & 2) {
            if (!g_Save.clearCount) {
                modeSelect->state = 11;
            } else {
                modeSelect->state = 20;
                PopupDialog_SetMode((PopupDialog *)modeSelect->dialog, 1);
                PopupDialog_SetText((PopupDialog *)modeSelect->dialog, (const char *)Chunk_Find(modeSelect->text, 3), 0);
            }
        }
        break;
    case 11: {
        int moved = 0;
        if (Hit(9)) {
            Save_SetDifficulty(modeSelect->difficulty);
            Mob_Play(modeSelect->mob, -1, 0, 0);
            modeSelect->state = 12;
            Play(3, false);
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 2)) {
            if (--modeSelect->difficulty < 0)
                modeSelect->difficulty = 2;
            moved = 1;
        } else if (Pad_IsMenuRepeat((PadRepeat *)&g_Pad, 4)) {
            if (++modeSelect->difficulty >= 3)
                modeSelect->difficulty = 0;
            moved = 1;
        }
        if (moved)
            Play(2, true);
    } break;
    case 12:
        if (modeSelect->mob->flags & 2) {
            modeSelect->done = 1;
            modeSelect->state = 30;
            return;
        }
        break;
    case 20:
        if (!PopupDialog_IsOpen((PopupDialog *)modeSelect->dialog)) {
            modeSelect->state = 21;
            PopupDialog_SetMode((PopupDialog *)modeSelect->dialog, 2);
            PopupDialog_SetText((PopupDialog *)modeSelect->dialog, (const char *)Chunk_Find(modeSelect->text, 4), 0);
        }
        break;
    case 21:
        if (!PopupDialog_IsOpen((PopupDialog *)modeSelect->dialog))
            modeSelect->state = 11;
        break;
    case 30:
        return;
    }
    Mob_Update(modeSelect->mob);
    Mob_UpdateParts((MobLayout *)modeSelect->mob->layout, 0, 0, 0);
    Pos3W off(0.0f, modeSelect->difficulty * 21.0f, 0.0f);
    int part = Mob_FindPart(modeSelect->mob->layout, s_shar_csr);
    if (part != -1) {
        Pos3W p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(modeSelect->mob->layout, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(modeSelect->mob->layout, part, &p);
    }
    part = Mob_FindPart(modeSelect->mob->layout, s_shar_32x32);
    if (part != -1) {
        Pos3W p(0.0f, 0.0f, 0.0f);
        Mob_GetPartPos(modeSelect->mob->layout, part, &p);
        Add(p, p, off);
        Mob_SetPartPos(modeSelect->mob->layout, part, &p);
    }
    MenuIndicator_Update(&modeSelect->ind);
    PopupDialog_Update((SvtSelect *)modeSelect->dialog);
    int last = Mob_FindPart(modeSelect->mob->layout, s_shar_csr);
    if (last != -1) {
        Color c = Mob_GetPartColor(modeSelect->mob->layout, last);
        modeSelect->ind.Tint(c);
        Pos3W t;
        Mob_GetPartPos(modeSelect->mob->layout, last, &t);
        Pos2W u(t.x, t.y);
        *(Pos2W *)&modeSelect->ind.pos = u;
    }
}
