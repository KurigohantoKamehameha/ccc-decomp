typedef struct Ent { int id; int v; } Ent;
extern Ent *D_08A28384;
extern int D_08A28388;
Ent *func_0882397C(int id)
{
    int i;
    if (D_08A28384) {
        for (i = 0; i < D_08A28388; i++) {
            if (D_08A28384[i].id == id) return &D_08A28384[i];
        }
    }
    return 0;
}
