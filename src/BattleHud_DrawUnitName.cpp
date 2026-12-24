#include "game/actor.h"
#include "game/battle.h"
#include "game/layout.h"
#include "game/vec_copy.h"
#include "game/battle_hud_funcs.h"
#include "game/battle_funcs.h"
#include "game/chara_funcs.h"
#include "game/layout_funcs.h"
#include "game/chara_ids.h"

struct BattleUnitView : BattleUnit {
    int Id() const { return kind; }

    Actor *Act() const { return actor; }
};

extern "C" {
extern const char s_btl_name_00[1], s_btl_name_01[1];
}

void BattleHud_DrawUnitName(BattleUnitView *view, int which, int pri)
{
    Pos3 pos;
    LayoutColor c;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    c.word = 0;
    Battle *b = Battle_Get();
    int v = 0, u = 0, w = 80;
    if (b) {
        if (which == 0) {
            Layout *l = (Layout *)b->hud;
            Layout_ReadPartPos3(l, Layout_FindPart(l, s_btl_name_00), (Vec4 *)&pos);
            c = Layout_GetPartColorNamed((Layout *)b->hud, s_btl_name_00);
            u = 0;
            v = 0x30;
        } else if (which == 1) {
            Layout *l = (Layout *)b->hud;
            Layout_ReadPartPos3(l, Layout_FindPart(l, s_btl_name_01), (Vec4 *)&pos);
            c = Layout_GetPartColorNamed((Layout *)b->hud, s_btl_name_01);
            u = 0;
            v = 0x40;
        }
    }
    Actor *act = view->actor;
    int id = view->kind;
    int tex;

    if (Chara_GetKind(act) == 2) {
        tex = 0x1F400B0;
        if (id < 0x61)
            tex = 0x1F4003C;
        int y = -1, x = -1;
        switch (id) {
        case 0x3A:
            x = 0x0;
            y = 0x0;
            break;
        case 0x3C:
            x = 0x0;
            y = 0x10;
            break;
        case 0x3B:
            x = 0x0;
            y = 0x20;
            break;
        case 0x39:
            x = 0x0;
            y = 0x30;
            break;
        case 0x3D:
            x = 0x0;
            y = 0x40;
            break;
        case 0x3F:
            x = 0x0;
            y = 0x50;
            break;
        case 0x40:
            x = 0x0;
            y = 0x60;
            break;
        case 0x3E:
            x = 0x0;
            y = 0x70;
            break;
        case 0x42:
            x = 0x0;
            y = 0x80;
            break;
        case 0x44:
            x = 0x0;
            y = 0x90;
            break;
        case 0x45:
            x = 0x0;
            y = 0xA0;
            break;
        case 0x43:
            x = 0x0;
            y = 0xB0;
            break;
        case 0x47:
            x = 0x0;
            y = 0xC0;
            break;
        case 0x49:
            x = 0x0;
            y = 0xD0;
            break;
        case 0x4A:
            x = 0x0;
            y = 0xE0;
            break;
        case 0x48:
            x = 0x0;
            y = 0xF0;
            break;
        case 0x4C:
            x = 0x80;
            y = 0x0;
            break;
        case 0x4E:
            x = 0x80;
            y = 0x10;
            break;
        case 0x4F:
            x = 0x80;
            y = 0x20;
            break;
        case 0x4D:
            x = 0x80;
            y = 0x30;
            break;
        case 0x51:
            x = 0x80;
            y = 0x40;
            break;
        case 0x53:
            x = 0x80;
            y = 0x50;
            break;
        case 0x52:
            x = 0x80;
            y = 0x60;
            break;
        case 0x56:
            x = 0x80;
            y = 0x70;
            break;
        case 0x58:
            x = 0x80;
            y = 0x80;
            break;
        case 0x59:
            x = 0x80;
            y = 0x90;
            break;
        case 0x57:
            x = 0x80;
            y = 0xA0;
            break;
        case 0x5B:
            x = 0x80;
            y = 0xB0;
            break;
        case 0x5D:
            x = 0x80;
            y = 0xC0;
            break;
        case 0x5C:
            x = 0x80;
            y = 0xD0;
            break;
        case 0x60:
            x = 0x80;
            y = 0xE0;
            break;
        case 0x62:
            x = 0x0;
            y = 0x0;
            break;
        case 0x61:
            x = 0x0;
            y = 0x10;
            break;
        case 0x65:
            x = 0x0;
            y = 0x20;
            break;
        case 0x67:
            x = 0x0;
            y = 0x30;
            break;
        case 0x66:
            x = 0x0;
            y = 0x40;
            break;
        case 0x6A:
            x = 0x0;
            y = 0x50;
            break;
        case 0x6C:
            x = 0x0;
            y = 0x60;
            break;
        case 0x6F:
            x = 0x0;
            y = 0x70;
            break;
        case 0x79:
            x = 0x0;
            y = 0x80;
            break;
        case 0x7E:
            x = 0x0;
            y = 0x90;
            break;
        case 0x8E:
            x = 0x80;
            y = 0xC0;
            break;
        case 0x8F:
            x = 0x0;
            y = 0xA0;
            break;
        case 0x91:
            x = 0x0;
            y = 0xB0;
            break;
        case 0x90:
            x = 0x0;
            y = 0xC0;
            break;
        case 0x92:
            x = 0x0;
            y = 0xD0;
            break;
        case 0x85:
            x = 0x0;
            y = 0xE0;
            break;
        case 0x86:
            x = 0x0;
            y = 0xF0;
            break;
        case 0x84:
            x = 0x80;
            y = 0x0;
            break;
        case 0x88:
            x = 0x80;
            y = 0x10;
            break;
        case 0x80:
            x = 0x80;
            y = 0x20;
            break;
        case 0x81:
            x = 0x80;
            y = 0x30;
            break;
        case 0x7F:
            x = 0x80;
            y = 0x40;
            break;
        case 0x83:
            x = 0x80;
            y = 0x50;
            break;
        case 0x8A:
            x = 0x80;
            y = 0x60;
            break;
        case 0x89:
            x = 0x80;
            y = 0x70;
            break;
        case 0x8D:
            x = 0x80;
            y = 0x80;
            break;
        case 0x94:
            x = 0x80;
            y = 0x90;
            break;
        case 0x97:
            x = 0x80;
            y = 0xA0;
            break;
        case 0x74:
            x = 0x80;
            y = 0xB0;
            break;
        case 0x41:
        case 0x46:
        case 0x4B:
        case 0x50:
        case 0x54:
        case 0x55:
        case 0x5A:
        case 0x5E:
        case 0x5F:
        case 0x63:
        case 0x64:
        case 0x68:
        case 0x69:
        case 0x6B:
        case 0x6D:
        case 0x6E:
        case 0x70:
        case 0x71:
        case 0x72:
        case 0x73:
        case 0x75:
        case 0x76:
        case 0x77:
        case 0x78:
        case 0x7A:
        case 0x7B:
        case 0x7C:
        case 0x7D:
        case 0x82:
        case 0x87:
        case 0x8B:
        case 0x8C:
        case 0x93:
        case 0x95:
        case 0x96:
            break;
        }
        if ((x | y) >= 0) {
            pos.x -= 48.0f;
            u = x;
            v = y;
            w = 0x80;
        } else
            tex = 0x1F4003B;
    } else {
        tex = 0x1F4003B;
        switch (id) {
        case CHARA_SABER:
        case CHARA_GAWAIN:
            u = 0x0;
            v = 0x0;
            break;
        case CHARA_ARCHER:
            u = 0x0;
            v = 0x10;
            break;
        case CHARA_CASTER:
            u = 0x0;
            v = 0x20;
            break;
        case CHARA_GILGAMESH:
            u = 0x0;
            v = 0x60;
            break;
        case CHARA_ELIZABETH_PARTNER:
            u = 0x0;
            v = 0x70;
            break;
        case CHARA_BB_MOONCANCER:
        case CHARA_BB:
            u = 0xA0;
            v = 0x0;
            w = 0x60;
            break;
        case CHARA_CU_CHULAINN:
        case CHARA_ELIZABETH:
            u = 0x50;
            v = 0x30;
            break;
        case CHARA_ELIZABETH_2:
            u = 0x50;
            v = 0x40;
            break;
        case CHARA_PASSIONLIP:
        case CHARA_MELTLILITH:
            u = 0x50;
            v = 0x0;
            break;
        case CHARA_KARNA:
            if (act->charaId == 0x4C) {
                u = 0x50;
                v = 0x60;
            } else {
                u = 0x50;
                v = 0x30;
            }
            break;
        case CHARA_KIARA:
            u = 0xA0;
            v = 0x10;
            w = 0x60;
            break;
        case CHARA_ROBIN:
            u = 0xA0;
            v = 0x20;
            break;
        case 0x19:
            u = 0x50;
            v = 0x10;
            break;
        case CHARA_ARCHER_3:
            u = 0x50;
            v = 0x20;
            break;
        case CHARA_CASTER_3:
            u = 0x50;
            v = 0x50;
            break;
        case 0x2A:
        case CHARA_ARCHER_2:
        case CHARA_CASTER_2:
        case CHARA_GILGAMESH_2:
            u = 0x50;
            v = 0x70;
            break;
        case CHARA_GAWAIN_2:
            u = 0xA0;
            v = 0x30;
            break;
        case 0x16:
        case 0x17:
        case CHARA_ROBIN_2:
        case 0x1B:
        case 0x1C:
        case 0x1D:
            break;
        }
    }
    {
        float fw = w, py = pos.y, fu = u, fv = v;
        BattleHud_DrawImageRect((c.a << 24) | 0xFFFFFF, tex, 0, 0, pri, pos.x, py, fw, 16.0f, fu, fv);
    }
}
