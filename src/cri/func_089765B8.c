#include "game/ref.h"
#include "game/addr.h"

struct Work { char pad00[0x28]; char header[0x17C]; int status; REF(void) loader; };
extern const char D_08A229B0[], D_08A229E0[];
extern void func_0897C300(void *, int *);
extern int func_0897577C(struct Work *);
extern int func_08984910(int, const char *, int);
extern int func_08974904(struct Work *, int);
extern int func_089839F8(void *, int, Addr);
extern void func_089748D0(struct Work *, int);

int func_089765B8(struct Work *work, int id)
{
    int state;
    func_0897C300(work->loader, &state);
    if (state == 3) {
        if (func_0897577C(work) == -12)
            work->status = 2;
        else
            work->status = 1;
        func_08984910(1, D_08A229E0, id);
    } else if (state != 2) {
        return state;
    }
    if (state == 2) {
        if (func_089839F8(work->header, id, func_08974904(work, 0)) != 0) {
            work->status = 2;
            func_08984910(1, D_08A229B0, id);
        }
    }
    func_089748D0(work, 0);
    return state;
}
