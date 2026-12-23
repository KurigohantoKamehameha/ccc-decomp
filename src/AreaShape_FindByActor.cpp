struct D { int f[4]; };
struct N { struct D *data; struct N *next; };
extern "C" struct N g_AreaShapeList;
extern "C" struct D *AreaShape_FindByActor(int k){ for (struct N *n = g_AreaShapeList.next; n != &g_AreaShapeList; n = n->next) { struct D *d = n->data; if (d->f[3] == k) return d; } return 0; }
