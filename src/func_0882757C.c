typedef struct {
    char pad[0x12];
    short smallMax, small;
    char gap[0x36];
    int max;
    int gap50, current;
} Param;
typedef struct {
    char pad[0x1B8C];
    Param *p;
} State;
extern int func_08826A4C(State *);
float func_0882757C(State *s)
{
    float result = 0;
    if (s->p)
        switch (func_08826A4C(s)) {
        case 0: {
            Param *p = s->p;
            int max = p->smallMax;
            if (max)
                result = ((float)p->small / (float)max) * 100.0f;
            break;
        }
        case 1: {
            Param *p = s->p;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        case 2: {
            Param *p = s->p;
            int max = p->max;
            if (max)
                result = ((float)p->current / (float)max) * 100.0f;
            break;
        }
        }
    return result;
}
