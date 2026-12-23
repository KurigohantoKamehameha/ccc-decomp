#include "game/funcs.h"
#include "game/protos.h"
typedef struct { char pad[0x50]; char layout[0x78]; unsigned int flags; } State;
extern int Ui_AreAllDone(void);
extern int func_0880772C(void);
extern int func_08807748(void);
extern void func_088B81F8(void *, int);
void func_0888E8B8(State *s)
{
    int update = 0;
    if (s->flags & 7)
        update = 1;
    if (!Ui_AreAllDone())
        update = 0;
    if (update) {
        int first = func_0880772C();
        int second = func_08807748();
        void *layout = s->layout;
        if ((first & second) < 0) {
            func_088B81F8(layout, 0);
        } else {
            if (second >= first)
                first = second;
            func_088B81F8(layout, first);
        }
        Layout_Draw(layout);
    }
    s->flags &= 8;
}
