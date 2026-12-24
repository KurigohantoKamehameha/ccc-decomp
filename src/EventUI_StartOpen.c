typedef struct B2 { unsigned char a, b; } B2;
typedef struct O { char pad[0xB0]; char fB0[0x18]; int fC8; int fCC; int fD0; } O;
extern char EventUI_UpdateLoading_method[1];
void EventUI_SetParam(void *, B2 *);
void EventUI_SetState(void *, void *, int);
void EventUI_StartOpen(O *o, int a, int b)
{
    B2 t;
    o->fC8 = a; if (o->fC8 < 0) o->fC8 = 0;
    o->fD0 = b;
    t.a = 0;
    t.b = 0;
    EventUI_SetParam(o->fB0, &t);
    EventUI_SetState(o->fB0, EventUI_UpdateLoading_method, 0);
}
