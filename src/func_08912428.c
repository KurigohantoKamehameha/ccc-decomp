typedef struct Sound { char pad0[0x19C61]; unsigned char level; } Sound;
void func_08911218(void *, int, int);
void func_08912428(Sound *s, void *ch, int vol, int arg)
{
    if (ch) {
        int v = (int)(vol * (s->level / 10.0f));
        int neg = v < 0;
        int r = 0;
        if (!neg) {
            r = v;
            if ((0x7F < r) != 0) r = 0x7F;
        }
        func_08911218(ch, r, arg);
    }
}
