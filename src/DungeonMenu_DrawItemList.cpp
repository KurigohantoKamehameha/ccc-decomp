#include "game/tex_ref.h"
#include "game/vec.h"
#include "game/dungeon_menu.h"
#include "game/mob.h"
extern "C" {

struct Item {
    int a, b;
    char name[4];
};

extern const char D_089BBAD4[1], D_089BBB04[1], D_089BBB0C[1], D_089A7898[1];
int Mob_FindPart(void *, const char *);
LayoutColor Mob_GetPartColor(void *, int);
void Mob_GetPartPos(void *, int, Vec2A *);
int Mob_GetPartPriority(void *, int);
TexRef *TexBank_GetImage(int);
Item *Item_GetOwnedInCategory(int, int, int *);
int DungeonMenu_IsItemBlocked(DungeonMenu *, int, int);
void DungeonMenu_DrawTextAtPart(DungeonMenu *, Mob *, int, int, float, float, const char *, int, int);
void Number_Draw(Vec2A *, int, int, int, int, int, int);
void Gfx_DrawSprite(float, float, float, float, float, int, int, int, int, int, int);
void ScrollBar_Draw(void *);

void DungeonMenu_DrawItemList(DungeonMenu *dungeonMenu)
{
    LayoutColor c, c2;
    int n;
    Vec2A t, p, q;
    int part;
    int first = dungeonMenu->itemRow - dungeonMenu->itemCursor;
    if (dungeonMenu->itemCount != 0) {
        part = Mob_FindPart((((Mob *)dungeonMenu->mob)->layout), D_089BBAD4);
        if (part == -1)
            return;
        c = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, part);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        p.x = t.x + 8.0f;
        p.y = t.y - 2.0f;
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBB04);
        if (part == -1)
            return;
        c2 = Mob_GetPartColor(((Mob *)dungeonMenu->mob)->layout, part);
        Mob_GetPartPos(((Mob *)dungeonMenu->mob)->layout, part, &t);
        q.x = t.x;
        q.y = t.y;
        int layer = Mob_GetPartPriority(((Mob *)dungeonMenu->mob)->layout, part);
        TexRef *img1 = TexBank_GetImage(0x1340006);
        TexRef *img2 = TexBank_GetImage(0x1340044);
        part = Mob_FindPart(((Mob *)dungeonMenu->mob)->layout, D_089BBB0C);
        if (part != -1) {
            int normal = (c.rgba[3] << 24) | 0xF0F0F0;
            int sel = (c.rgba[3] << 24) | 0x48300D;
            int dis = (c.rgba[3] << 24) | 0x808080;
            for (int i = 0; i < 6; i++) {
                Item *e = Item_GetOwnedInCategory(first + i, 1, &n);
                if (e) {
                    int col = normal;
                    float dy = (float)(21 * i);
                    if (i == dungeonMenu->itemCursor)
                        col = sel;
                    if (DungeonMenu_IsItemBlocked(dungeonMenu, e->a, e->b))
                        col = dis;
                    DungeonMenu_DrawTextAtPart(dungeonMenu, ((Mob *)dungeonMenu->mob), 15, part, 0.0f, dy, e->name, col, 0);
                    Number_Draw(&p, n, 1, 1, col, 1, 15);
                    if (img1) {
                        float sx = 1.0f, sy = 1.0f, r = 0.0f;
                        float px = q.x + (float)img1->halfWidth;
                        float py = q.y + (float)img1->halfHeight + dy;
                        Gfx_DrawSprite(px, py, sx, sy, r, c2.word, 0, 0, 0x1340006, 1, layer);
                    }
                    if (img2)
                        Gfx_DrawSprite(q.x - 240.0f + 136.0f + 240.0f + 123.0f + (float)img2->halfWidth,
                            q.y - 136.0f + 38.0f + 136.0f + -35.0f + 2.0f + (float)img2->halfHeight + dy, 1.0f, 1.0f,
                            0.0f, col, 0, 0, 0x1340044, 1, layer);
                    p.y += 21.0f;
                }
            }
        }
    } else {
        part = Mob_FindPart((((Mob *)dungeonMenu->mob)->layout), D_089BBB0C);
        if (part != -1)
            DungeonMenu_DrawTextAtPart(dungeonMenu, ((Mob *)dungeonMenu->mob), 15, part, 0.0f, 0.0f, D_089A7898, 0xFFF0F0F0, 16);
    }
    if (dungeonMenu->itemCount)
        ScrollBar_Draw(dungeonMenu->scrollBar);
}
}
