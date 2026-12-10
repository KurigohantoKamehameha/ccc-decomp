typedef struct { char pad[0x11E4]; unsigned char value; } State;
extern int func_08866618(State *, int);
extern void func_088666F0(State *, int, State **);

int func_088673F8(State *state, unsigned char value, int group, int kind)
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
                        func_088673F8(entry, value, 0, 0);
                    }
                }
                ++j;
                ++cursor;
            } while (j < 4);
        }
    }
    return ready;
}
