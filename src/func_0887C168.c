extern int func_088866F4(int id, int *flags, int *extra);
extern int Flag_Get(int);
int func_0887C168(int id)
{
    struct {
        int words[8];
        int extra[7];
    } scratch;
    unsigned int i;
    int count;
    const int *cursor;
    if (id >= 0 && func_088866F4(id, &scratch.words[2], scratch.extra)) {
        count = 0;
        i = 1;
        cursor = scratch.words + 1;
        goto loop;
    }
    return 0;
loop:
    do {
        int flag = cursor[2];
        if (flag >= 0 && Flag_Get(flag)) {
            ++count;
        }
        ++i;
        ++cursor;
    } while (i < 6);
    int lower = 0;
    int value = 0;
    if (count >= lower) {
        if (5 < count) {
            count = 5;
        }
        value = count;
    }
    return value;
}
