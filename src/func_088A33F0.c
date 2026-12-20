#include "game/layout.h"

typedef struct __attribute__((aligned(16))) {
    float x, y;
} Point;

typedef struct {
    Point pos;
    char gap[0x18];
    int layer;
    char gap2[8];
    unsigned flags;
    int enabled;
    char pad[0x14];
} Icon;

typedef struct {
    char pad[0x44];
    const void *type;
    char gap[8];
    Layout layout;
    Icon icons[3];
} Menu;

extern const char D_08A2CA58[1], D_089B9EFC[1];
extern const char *D_08A28F2C;
extern unsigned D_08A29338, D_089BB8A4;
extern void *D_08A29A48;
extern void List_Init(void *, void *);
extern void List_PushBack(void *, void *);
extern void func_088B9400(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern int LayoutRes_Load(const char *, int, int);
extern void func_088B67B0(Layout *, int, int, int, int, int);
extern void Layout_ShowPartNamed(Layout *, const char *, int);
extern void func_088B952C(Icon *, int);
extern void func_0890F160(Menu *, int);

Menu *func_088A33F0(Menu *menu)
{
    List_Init(menu, 0);
    menu->type = D_08A2CA58;
    Layout *layout = &menu->layout;
    Layout_Init(layout);
    __vec_new(menu->icons, 3, sizeof(Icon), func_088B9400);
    if (!LayoutRes_Load(D_089B9EFC, 33, 1)) return menu;
    func_088B67B0(layout, 33, 0, 16, 1, 1);
    Layout_ShowPartNamed(layout, D_08A28F2C, 0);
    Layout_SetFlags(layout, D_08A29338);
    unsigned i;
    for (i = 0; i < 3; ++i) {
        Icon *icon = &menu->icons[i];
        Point origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        icon->pos = origin;
        icon->layer = 7;
        icon->flags |= D_089BB8A4;
        func_088B952C(icon, 0x100014);
        icon->enabled = 1;
    }
    List_PushBack(D_08A29A48, menu);
    func_0890F160(menu, 7);
    return menu;
}
