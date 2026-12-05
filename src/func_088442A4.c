typedef struct { char pad[0x18]; int id; char gap[0x34]; int mode; char gap54[0x6C]; int target, current; } Unit;
extern int func_0883FE08(int);
extern int func_0883FE44(int);
int func_088442A4(Unit *u)
{
    int result = 0;
    switch (u->mode) {
    case 1:
        if (!func_0883FE08(u->id) && u->current >= u->target)
            result = 1;
        break;
    case 2:
        if (!func_0883FE44(u->id) && u->current >= u->target)
            result = 1;
        break;
    }
    return result;
}
