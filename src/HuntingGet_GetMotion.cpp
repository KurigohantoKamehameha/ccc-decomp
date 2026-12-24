#include "game/hunting_get.h"
#include "game/hunting_get_funcs.h"

extern "C" {
int HuntingGet_GetMotion(HuntingGet *huntingGet, int k)
{
    switch (huntingGet->state) {
    case 0:
        switch (k) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 1:
        switch (k) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    case 2:
        switch (k) {
        case 0:
            return 0;
        case 1:
            return 2;
        }
        break;
    case 3:
        switch (k) {
        case 0:
            return 1;
        case 1:
            return 3;
        }
        break;
    }
    return 0;
}
}
