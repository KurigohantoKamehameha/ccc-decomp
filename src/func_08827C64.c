typedef struct { char pad[0x48]; int max; char gap4C[0x1E]; short flags; } Param;
typedef struct { char pad[0x1B8C]; Param *param; } State;
extern int Chara_GetKind(State *);
extern int func_088071B8(void);
int func_08827C64(State *s)
{
    int result = -1;
    if (s->param) {
        switch (Chara_GetKind(s)) {
        case 1: {
            Param *p = s->param;
            result = p->max;
            if (func_088071B8() == 2 && !(p->flags & 1)) {
                p->flags |= 1;
                result = (int)((float)result * 1.25f);
            }
            break;
        }
        case 2:
            result = s->param->max;
            break;
        }
    }
    return result;
}
