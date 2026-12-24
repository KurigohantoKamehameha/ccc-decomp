#include "game/my_room_funcs.h"

struct T {
    int a;
    int b;
    int c;
    int d;
    int e;
    int f;
    unsigned char g;

    bool operator==(const T &o) const
    {
        return a == o.a && b == o.b && c == o.c && d == o.d && e == o.e && f == o.f && g == o.g;
    }

    bool operator!=(const T &o) const { return !(*this == o); }
};

struct O {
    char p[0x14];
    T cur;
};

void MyRoom_SetParam(void *o, const MyRoomParam *myRoomParam)
{
    if (*((const T *)myRoomParam) != ((O *)o)->cur) {
        T *c = &((O *)o)->cur;
        *c = *((const T *)myRoomParam);
    }
}
