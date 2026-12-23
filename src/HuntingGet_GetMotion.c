typedef struct { char pad[0x50]; int f50; } O;
int HuntingGet_GetMotion(O *o, int k)
{
    switch (o->f50) {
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
