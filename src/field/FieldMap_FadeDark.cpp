extern "C" {
void FieldMap_SetColor(int *param_1, unsigned int param_2);

typedef struct Sub {
    char p[0x1E0];
    int v;
} Sub;

void FieldMap_FadeDark(unsigned int *map, int duration)
{
    int color;
    if (map[1] != 0) {
        if (duration == 0) {
            map[0x19] = -1;
            map[0x18] = -1;
            FieldMap_SetColor((int *)map, 0xff282828);
            return;
        }
        map[0x19] = 0;
        map[0x18] = duration;
        map[0x1a] = (color = ((Sub *)((*map) + 0x10))[0].v);
        map[0x1b] = -0xd7d7d8;
        map[0x1c] = map[0x1a];
    }
    return;
}
}
