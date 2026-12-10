typedef struct { char pad[0x138]; int value; } State;
extern int func_08866618(State *, int);
extern void func_088666F0(State *, int, State **);

int func_0886A2D0(State *state, int value, int group, int kind)
{
    int ready = func_08866618(state, kind);
    if (ready) {
        if (group == 0) {
            state->value = value;
        } else {
            State *entries[4];
            int i = 0;
            do {
                entries[i] = 0;
                ++i;
            } while (i < 4);
            func_088666F0(state, group, entries);
            int j = 0;
            State **cursor = entries;
            do {
                State *entry = *cursor;
                if (entry) {
                    if (entry == state) {
                        state->value = value;
                    } else {
                        volatile int savedIndex = j;
                        func_0886A2D0(entry, value, 0, 0);
                        j = savedIndex;
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return 0;
}
