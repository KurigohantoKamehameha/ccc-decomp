struct U { char p[0x18]; int kind; char q[0x114]; float speed; int time; };
struct B { char p[0xF4]; struct U *units[4]; };
int Battle_SetReturnSpeed(struct B *b)
{
    struct U **u = b->units;
    struct U *a = u[0];
    a->speed = 2.0f;
    a->time = 10;
    a = u[1];
    a->speed = 2.0f;
    a->time = 10;
    char zero = 0;
    if (u[0]->kind == 0x11 || u[0]->kind == 0x12 || u[0]->kind == 0x13 || u[0]->kind == 0x14 || u[0]->kind == 0x26)
        return 1;
    return zero;
}
