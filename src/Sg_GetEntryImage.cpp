struct Sg;
extern "C" {
int Sg_IsUnlocked(int, int, int, int);
int Sg_GetServantImage(int);

int Sg_GetEntryImage(Sg *sg, int k, int c, int d)
{
    if (!Sg_IsUnlocked((int)sg, k, c, d))
        return 0x2580001;
    switch (k) {
    case 8:
        return 0x258000C;
    case 7:
        return 0x258000E;
    case 6:
        return Sg_GetServantImage((int)sg);
    case 5:
        return 0x2580010;
    case 4:
        return 0x2580006;
    case 3:
        return 0x258001C;
    case 2:
        return 0x2580014;
    case 1:
        return 0x2580016;
    case 0:
        return 0x2580018;
    }
    return 0x2580001;
}
}
