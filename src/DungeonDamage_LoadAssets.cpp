struct Prop { int f0; void *layout; char p8[0x14]; int *f1C; };
struct E { struct Prop *mob; int f4; int p[2]; int f10; int q[7]; };
struct S { char p[0x50]; struct E e[5]; };
#ifdef __cplusplus
extern "C" {
#endif
void *LayoutRes_Get(int, int);
struct Prop *Mob_CreateOrFail(int, void *, int, int, int);
void Mob_SetPriority(void *, int);
void List_PushBack(void *, void *);
void Task_SetPriority(void *, int);
extern void *g_TaskList;
void DungeonDamage_LoadAssets(struct S *s) {
    int i;
    for (i = 0; i < 5; i++) {
        s->e[i].f4 = 0;
        s->e[i].f10 = 0;
        s->e[i].mob = Mob_CreateOrFail(1, LayoutRes_Get(0x3F, 0), -1, 0, 0);
        *s->e[i].mob->f1C = 0x14;
        Mob_SetPriority(s->e[i].mob->layout, 0);
    }
    List_PushBack(g_TaskList, s);
    Task_SetPriority(s, 7);
}
#ifdef __cplusplus
}
#endif
