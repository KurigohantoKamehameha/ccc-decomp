#include "game/save.h"
#include "game/my_room.h"
extern "C" {
int MyRoom_HasFlag4A(MyRoom *);
int MyRoom_HasFlag4B(MyRoom *);
int MyRoom_HasFlag7D(MyRoom *);
int MyRoom_CountCostumes(int);
int MyRoom_CountOwnedCostumes(int);
int MyRoom_CountExtraItems(int);
}

static inline int GetCase2(void)
{
    int r = 0;
    switch (g_Save.playerId) {
    case 0:
        r = MyRoom_CountCostumes(0);
        if (MyRoom_CountOwnedCostumes(0) | MyRoom_CountExtraItems(0)) {
            r++;
        }
        break;
    case 1:
        r = MyRoom_CountCostumes(1);
        if (MyRoom_CountOwnedCostumes(1) | MyRoom_CountExtraItems(1)) {
            r++;
        }
        break;
    default:
        break;
    }
    return r;
}

static inline int GetCase3(void)
{
    int r = 0;
    switch (g_Save.servantId) {
    case 0x11:
        r = MyRoom_CountCostumes(0x11);
        break;
    case 0x12:
        r = MyRoom_CountCostumes(0x12);
        break;
    case 0x13:
        r = MyRoom_CountCostumes(0x13);
        break;
    case 0x14:
        r = MyRoom_CountCostumes(0x14);
        break;
    default:
        break;
    }
    return r;
}

extern "C" int MyRoom_GetItemCount(MyRoom *myRoom)
{
    int r = 0;
    switch (myRoom->mode) {
    case 0:
        r = 1;
        if (MyRoom_HasFlag4A(myRoom)) {
            r++;
        }
        if (MyRoom_HasFlag4B(myRoom)) {
            r++;
        }
        if (MyRoom_HasFlag7D(myRoom)) {
            r++;
        }
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = GetCase2();
        break;
    case 3:
        r = GetCase3();
        break;
    case 4:
        r = 0;
        switch (g_Save.playerId) {
        case 0:
            if (MyRoom_CountOwnedCostumes(0)) {
                r++;
            }
            if (MyRoom_CountExtraItems(0)) {
                r++;
            }
            break;
        case 1:
            if (MyRoom_CountOwnedCostumes(1)) {
                r++;
            }
            if (MyRoom_CountExtraItems(1)) {
                r++;
            }
            break;
        }
        r--;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 11;
        break;
    case 7:
        r = myRoom->maleItemCount - 1;
        break;
    case 8:
        r = 11;
        break;
    case 9:
        r = myRoom->femaleItemCount - 1;
        break;
    case 10:
        r = 11;
        break;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}
