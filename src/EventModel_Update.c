typedef struct Obj { int flags; int id; } Obj;
typedef struct S { char p[0x48]; Obj *obj; int state; } S;
void EventModel_RequestPak(S *);
int EventModel_IsPakReady(S *);
void EventModel_FreePak(S *);
void func_088E6D64(Obj *);
void func_088E48E4(int, int, int, int);
void EventModel_Update(S *s)
{
    switch (s->state) {
    case 0:
        break;
    case 1:
        EventModel_RequestPak(s);
        s->state = 2;
        break;
    case 2:
        if (EventModel_IsPakReady(s)) s->state = 0;
        break;
    case 3:
        func_088E6D64(s->obj);
        func_088E48E4(s->obj->id, 0, 0, 0);
        break;
    case 4:
        EventModel_FreePak(s);
        break;
    }
}
