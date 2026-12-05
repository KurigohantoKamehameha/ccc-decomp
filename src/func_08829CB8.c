typedef struct Actor {
    char pad[0x1C]; unsigned int flags; char gap20[0x914]; struct Actor *partner;
    char gap938[0x1264]; int timer; struct Actor *target;
} Actor;
extern Actor *func_08829A90(Actor *, void *, int, void *);
extern int func_08805944(void);
extern void func_0896D138(Actor *, Actor *);
int func_08829CB8(Actor *s)
{
    Actor *target = func_08829A90(s, 0, -1, 0);
    if (target) {
        unsigned int flag = 0x80000000u;
        int duration;
        s->flags |= flag;
        if (s->partner) {
            s->partner->flags |= flag;
            s->partner->target = target;
        }
        duration = 30;
        if (func_08805944() == 4)
            duration = 90;
        s->timer = duration;
        s->target = target;
        unsigned int flags = target->flags;
        target->target = s;
        target->flags = flags | flag;
        func_0896D138(s, target);
        return 1;
    }
    return 0;
}
