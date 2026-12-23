struct Spawn { char p[0x28]; int f28; };
struct Obj { char p[0xE8]; int fE8; char q[8]; int fF4; char r[0x78]; float f170; int f174; float f178; char s[0x18]; float f194; };
struct Node { Obj *o; Node *next; Node *Next() { return next; } };
struct Lst { char p[0x230]; Node head; };
struct Ent { int kind; int f4; char p[8]; float x, y; char q[8]; float f20; int f24, f28; unsigned char f2C; };
struct Map { int n; Ent *e; void *f8; };
struct Tb { short a, b; char p[16]; };
struct Pop { int x; };
extern "C" { extern Lst *g_FieldObjLists[4]; extern Pop D_08B655D0; extern unsigned char D_08A29450; extern const char D_089BC328[]; Tb *Treasure_GetTable(void); int FieldObj_IsMinimapIcon(Obj *); int FieldObj_IsTrap(Obj *); int FieldObj_IsTreasure(Obj *); int FieldObj_IsRareTreasure(Obj *); int FieldObj_IsStairs(Obj *); int FieldObj_IsCheckpoint(Obj *); int FieldObj_IsDoor(Obj *); int FieldObj_IsRecovery(Obj *); int FieldObj_IsSwitch(Obj *); int FieldObj_IsEnemyFlagObj(Obj *); int FieldObj_IsEnemyFlag(Obj *); int FieldObj_IsWall(Obj *); void *BgField_GetDesign(void); Spawn *DesignData_FindMarker(void *, int); void *__vec_new(void *, int, int, void *); void *memset(void *, int, unsigned); int MinimapFlags_Get(Pop *, int, bool *); void MinimapFlags_Remove(Pop *, int); void *File_Load(const char *, int, int, int, int, int); }
extern "C" int Minimap_Load(Map *m)
{
    Tb *tb = Treasure_GetTable();
    int n = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = g_FieldObjLists[i]->head.Next(); p != &g_FieldObjLists[i]->head; p = p->next) {
            if (FieldObj_IsMinimapIcon(p->o)) n++;
        }
    }
    m->e = (Ent *)__vec_new(0, n, sizeof(Ent), 0);
    memset(m->e, 0, n * sizeof(Ent));
    int k = 0;
    for (int i = 0; i < 4; i++) {
        for (Node *p = g_FieldObjLists[i]->head.Next(); p != &g_FieldObjLists[i]->head; p = p->next) {
            Obj *o = p->o;
            int ok = 0;
            int en = 0;
            if (FieldObj_IsTrap(o)) {
                m->e[k].kind = 2;
                m->e[k].f4 = o->fE8;
                ok = 1;
            } else if (FieldObj_IsTreasure(o)) {
                if (tb) {
                    Spawn *s = DesignData_FindMarker(BgField_GetDesign(), o->fF4);
                    if (!s) continue;
                    int id = s->f28 >> 16;
                    m->e[k].kind = 0;
                    m->e[k].f4 = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsRareTreasure(o)) {
                if (tb) {
                    Spawn *s = DesignData_FindMarker(BgField_GetDesign(), o->fF4);
                    if (!s) continue;
                    int id = s->f28 >> 16;
                    m->e[k].kind = 1;
                    m->e[k].f4 = tb[id].b;
                    ok = 1;
                }
            } else if (FieldObj_IsStairs(o)) {
                m->e[k].kind = 3;
                ok = 1;
            } else if (FieldObj_IsCheckpoint(o)) {
                m->e[k].kind = 4;
                ok = 1;
            } else if (FieldObj_IsDoor(o)) {
                m->e[k].kind = 5;
                m->e[k].f20 = -o->f194;
                ok = 1;
            } else if (FieldObj_IsRecovery(o)) {
                m->e[k].kind = 6;
                ok = 1;
            } else if (FieldObj_IsSwitch(o)) {
                m->e[k].kind = 7;
                ok = 1;
            } else if (FieldObj_IsEnemyFlagObj(o)) {
                m->e[k].kind = 8;
                ok = 1;
                en = FieldObj_IsEnemyFlag(o);
            } else if (FieldObj_IsWall(o)) {
                m->e[k].kind = 9;
                ok = 1;
            }
            if (ok) {
                m->e[k].x = o->f170;
                m->e[k].y = o->f178;
                m->e[k].f20 = o->f194;
                m->e[k].f24 = o->fE8;
                m->e[k].f28 = en;
                m->e[k].f2C = 0;
                if (m->e[k].kind == 8) {
                    bool b = false;
                    if (MinimapFlags_Get(&D_08B655D0, en, &b)) {
                        m->e[k].f28 = en;
                        m->e[k].f2C = b;
                        MinimapFlags_Remove(&D_08B655D0, en);
                    }
                }
                k++;
            }
        }
    }
    m->n = n;
    m->f8 = File_Load(D_089BC328, 0, 0, -1, 0, 0);
    D_08A29450 = 1;
    return 1;
}