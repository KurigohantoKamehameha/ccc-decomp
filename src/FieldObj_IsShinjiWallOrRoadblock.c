typedef struct O { char p[0xE8]; int id; char pEC[0x34]; char name[1]; } O;
typedef struct N { O *obj; struct N *next; } N;
typedef struct Area { char pad[0x230]; N head; } Area;
extern Area *g_FieldObjLists[];
extern char D_089BDAC4[];
extern char D_089BDAD0[];
char *strstr(const char *, const char *);
int FieldObj_IsShinjiWallOrRoadblock(int id)
{
    int i;
    for (i = 0; i < 4; i++) {
        N *head = &g_FieldObjLists[i]->head;
        N *n;
        for (n = head->next; n != &g_FieldObjLists[i]->head; n = n->next) {
            O *o = n->obj;
            if (id == o->id) {
                if (strstr(o->name, D_089BDAC4) || strstr(o->name, D_089BDAD0))
                    return 1;
            }
        }
    }
    return 0;
}
