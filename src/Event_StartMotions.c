typedef struct E { int id; int a; int b; } E;
typedef struct X { char p[0x1C0]; void *list; } X;
int EventRes_GetMotionStartCount(void *);
E *EventRes_GetMotionStart(void *, int);
void EventRes_ClearMotionStarts(void *);
int Actor_FindById(int);
void func_0882220C(int, int, int, float);
void Event_StartMotions(X *x)
{
    int i;
    if (EventRes_GetMotionStartCount(x->list) > 0) {
        for (i = 0; i < EventRes_GetMotionStartCount(x->list); i++) {
            E *e = EventRes_GetMotionStart(x->list, i);
            int h;
            if (e->id < 0) continue;
            h = Actor_FindById(e->id);
            if (h == 0) continue;
            func_0882220C(h, e->a, e->b, 0.0f);
        }
        EventRes_ClearMotionStarts(x->list);
    }
}
