extern "C" {
struct Mob { int f0; int f4; char p[0x14]; int *f1C; };
struct S { char p[0x48]; Mob *mob; };
extern const char D_089BBA8C[1], D_089BBA94[1], D_089BBA9C[1], D_089BBAA8[1], D_089BBAB0[1], D_089BBABC[1], D_089BBAC8[1], D_089BBAD4[1], D_089BBAE0[1];
extern void *D_08A29A48;
void *LayoutRes_Get(int, int);
Mob *Mob_CreateOrFail(int, void *, int, int, int);
void func_088BA2D0(Mob *, int);
int Mob_FindPart(int, const char *);
void Mob_SetPartFrame(int, int, int);
void Mob_SetPartImage(int, int, int, int);
void func_088BA188(Mob *, const char *, int);
void List_PushBack(void *, S *);
void Task_SetPriority(S *, int);
void Task_SetEnabled(S *, int);
void DungeonMenu_SetupMob(S *s)
{
    s->mob = Mob_CreateOrFail(1, LayoutRes_Get(0x31, 1), -1, 0, 0);
    *s->mob->f1C = 0x14;
    func_088BA2D0(s->mob, 1);
    const char *names[9] = { D_089BBA8C, D_089BBA94, D_089BBA9C, D_089BBAA8, D_089BBAB0, D_089BBABC, D_089BBAC8, D_089BBAD4, D_089BBAE0 };
    int tex[9] = { 0x1340044, 0x134000C, 0x134000C, 0x1090001, 0x1340011, 0x1090000, 0x134000C, 0x1340016, 0x1090020 };
    for (int i = 0; i < 9; i++) {
        int part = Mob_FindPart(s->mob->f4, names[i]);
        if (part != -1) {
            Mob_SetPartFrame(s->mob->f4, part, tex[i] >> 16);
            Mob_SetPartImage(s->mob->f4, part, 0, tex[i]);
        }
    }
    func_088BA188(s->mob, D_089BBAE0, 0);
    func_088BA188(s->mob, D_089BBA8C, 0);
    func_088BA188(s->mob, D_089BBAD4, 0);
    List_PushBack(D_08A29A48, s);
    Task_SetPriority(s, 7);
    Task_SetEnabled(s, 0);
}
}
