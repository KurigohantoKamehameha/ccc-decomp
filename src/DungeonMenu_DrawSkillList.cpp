#include "game/tex_ref.h"
#include "game/vec.h"
#include "game/dungeon_menu.h"
#include "game/mob.h"
#include "game/actor_funcs.h"
extern "C" {
extern const char D_089BBAD4[1], D_089BBB04[1], D_089BBB0C[1], D_089BBAE0[1], D_089A7898[1];
int Mob_FindPart(void *, const char *);
LayoutColor Mob_GetPartColor(void *, int);
void Mob_GetPartPos(void *, int, Vec2A *);
int Mob_GetPartPriority(void *, int);
TexRef *TexBank_GetImage(int);
void LayoutMob_GetPartPosNamed(Mob *, const char *, Vec2A *);
int Master_GetEquipSkill(void *, int, int);
int Skill_GetMpCost(int, void *, int);
int DungeonMenu_CanUseSkill(DungeonMenu *, int);
int Chara_GetMp(void *);
const char *ChaData_Text0(int);
int Skill_GetIcon(int);
void DungeonMenu_DrawTextAtPart(DungeonMenu *, Mob *, float, float, int, int, const char *, int, int);
void Number_Draw(Vec2A *, int, int, int, int, int, int);
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);

void DungeonMenu_DrawSkillList(DungeonMenu *dungeonMenu)
{
    LayoutColor c;
    Vec2A t, p, q;
    int part, text;
    void *act = Actor_FindByKind(0);
    int first = dungeonMenu->skillRow - dungeonMenu->skillCursor;
    if (dungeonMenu->skillCount != 0) {
        int n = dungeonMenu->skillCount < 7 ? dungeonMenu->skillCount : 7;
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBAD4);
        if (part == -1)
            return;
        text = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBB04);
        if (text == -1)
            return;
        c = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, text);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, text, &t);
        q.x = t.x;
        q.y = t.y;
        int layer = Mob_GetPartPriority(((Mob *)dungeonMenu->mob)->layout, text);
        text = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBB0C);
        if (text == -1)
            return;
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        p.x = t.x + 8.0f;
        p.y = t.y - 2.0f;
        Vec2A off;
        off.x = 0.0f;
        off.y = 0.0f;
        LayoutMob_GetPartPosNamed(((Mob *)dungeonMenu->mob), D_089BBAE0, &off);
        for (int i = 0; i < n; i++) {
            int col, col2;
            int idx = first + i;
            int id = Master_GetEquipSkill(act, idx, 1);
            int cost = Skill_GetMpCost(id, act, 0);
            int dy = 21 * i;
            if (!DungeonMenu_CanUseSkill(dungeonMenu, idx)) {
                col = (c.rgba[3] << 24) | 0x808080;
                col2 = col;
            } else if (Chara_GetMp(act) < cost) {
                col = (c.rgba[3] << 24) | 0x808080;
                col2 = col;
            } else {
                col = (c.rgba[3] << 24) | 0xF0F0F0;
                col2 = c.word;
                if (i == dungeonMenu->skillCursor)
                    col = (c.rgba[3] << 24) | 0x48300D;
            }
            DungeonMenu_DrawTextAtPart(dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, dy, 15, text, ChaData_Text0(id), col, 16);
            Number_Draw(&p, cost, 1, 1, col, 1, 15);
            int res = 0x1090020;
            TexRef *img = TexBank_GetImage(res);
            if (img) {
                float x = off.x + (float)img->halfWidth;
                float y = off.y + (float)img->halfHeight + dy;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, col, 0, 0, res, 1, layer);
            }
            res = Skill_GetIcon(id);
            img = TexBank_GetImage(res);
            if (img) {
                float x = q.x + (float)img->halfWidth;
                float y = q.y + (float)img->halfHeight + dy;
                Gfx_DrawSprite(x, y, 1.0f, 1.0f, 0.0f, col2, 0, 0, res, 1, layer);
            }
            p.y += 21.0f;
        }
    } else {
        int e = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBB0C);
        if (e != -1)
            DungeonMenu_DrawTextAtPart(dungeonMenu, ((Mob *)dungeonMenu->mob), 0.0f, 0.0f, 15, e, D_089A7898, 0xFFF0F0F0, 16);
    }
}
}
