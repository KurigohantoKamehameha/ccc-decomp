typedef struct Obj { int flags; int id; } Obj;
typedef struct S { char p[0x48]; Obj *obj; int state; } S;
void func_088D5CFC(S *);
int func_088D5D50(S *);
void func_088D5D88(S *);
void func_088E6D64(Obj *);
void func_088E48E4(int, int, int, int);
void func_088D5948(S *s)
{
    switch (s->state) {
    case 0:
        break;
    case 1:
        func_088D5CFC(s);
        s->state = 2;
        break;
    case 2:
        if (func_088D5D50(s)) s->state = 0;
        break;
    case 3:
        func_088E6D64(s->obj);
        func_088E48E4(s->obj->id, 0, 0, 0);
        break;
    case 4:
        func_088D5D88(s);
        break;
    }
}
