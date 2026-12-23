typedef struct {
    int a, b;
} Pair;
typedef struct {
    char pad[0x50], layout[0x60], seq[0x10];
    int state;
} State;
extern Pair D_089BA344[7];
extern char D_089BA238[1];
extern void Layout_Setup(void *, int, int, int, void *, int), Layout_SetPartNamed(void *, int, int),
    Layout_PlayMotion(void *, int, int, void *), func_089A38E8(void *, int),
    func_089A38A8(void *, char *, void *);
extern int Layout_IsMotionStop(void *);
void func_088A4FAC(State *s)
{
    switch (s->state) {
    case 0: {
        void *layout = s->layout;
        Layout_Setup(layout, 0x402, 0x400, 0x296, 0, 1);
        unsigned int i = 0;
        Pair *entry = D_089BA344;
        do {
            Layout_SetPartNamed(layout, entry->a, entry->b);
            ++i;
            ++entry;
        } while (i < 7);
        Layout_PlayMotion(layout, 0, 1, 0);
        func_089A38E8(s->seq, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionStop(s->layout))
            func_089A38A8(s->seq, D_089BA238, 0);
        break;
    }
}
