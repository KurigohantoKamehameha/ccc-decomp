typedef struct {
    char pad[0xCC4];
    short stats[2];
} SaveView;

extern SaveView g_Save;

typedef union {
    unsigned int word;
    struct {
        unsigned char : 8;
        unsigned char : 8;
        unsigned char : 8;
        unsigned char alpha;
    } channel;
} Opacity;

extern const char *D_089B783C[10];
extern const char D_089B7864[1], D_089B7874[1];
extern int Layout_FindPart(void *, const char *);
extern void func_089A176C(void *, void *);
extern void Layout_Update(void *);
extern void func_0888CB7C(void *);
extern void Layout_SetPart(void *, int, const char *);
extern void func_088B7BC8(void *, int, Opacity);
extern void Layout_SetPartNamed(void *, const char *, const char *);
extern void func_0888CF60(void);
extern void func_088A2A4C(void);

void func_08889DEC(unsigned char *screen)
{
    func_089A176C(screen + 0x4B4, screen);
    Layout_Update(screen + 0x180);
    func_0888CB7C(screen);
    if (screen[0x49C] == 1) {
        short *stats = g_Save.stats;
        int value = stats[1];
        void *layout = screen + 0x120;
        int part = Layout_FindPart(layout, D_089B7864);
        int tens = value / 10;
        if (tens < 0) tens = 0;
        else if (tens >= 10) tens = 9;
        Layout_SetPart(layout, part, D_089B783C[tens]);
        if (!tens) {
            Opacity dim;
            dim.channel.alpha = 150;
            func_088B7BC8(layout, part, dim);
        } else {
            Opacity opaque;
            opaque.channel.alpha = 255;
            func_088B7BC8(layout, part, opaque);
        }
        Layout_SetPartNamed(layout, D_089B7874, D_089B783C[value % 10]);
    }
    func_0888CF60();
    func_088A2A4C();
}
