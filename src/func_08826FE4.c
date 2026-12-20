typedef struct { char pad[0x48]; int max, unused, current; } Param;
typedef struct { char pad[0x1B8C]; Param *param; } State;
extern int Chara_GetKind(State *);
float func_08826FE4(State *s)
{
    float ratio = 0.0f;
    if (s->param) {
        switch (Chara_GetKind(s)) {
        case 1:
            ratio = ((float)s->param->current / (float)s->param->max) * 100.0f;
            break;
        case 2:
            ratio = ((float)s->param->current / (float)s->param->max) * 100.0f;
            break;
        }
    }
    return ratio;
}
