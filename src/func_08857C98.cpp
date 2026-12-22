struct Unit { char p[0x14]; int kind; char q[0x38]; int id; char r[0x11FC]; int value; };
template<class T> inline T Clamp(const T &v, const T &lo, const T &hi) { return v < lo ? lo : hi < v ? hi : v; }
extern "C" {
extern unsigned char D_08A2868C;
extern int D_08A28690, D_08A28694, D_08A28698, D_08A2869C;
int func_0884C644(int);
}
inline int Lim(int v) { return Clamp<int>(v, 0, 99999); }
extern "C" void func_08857C98(void *self, Unit *unit)
{
    int kind, value;
    D_08A2868C = 1; int *a = &D_08A28690; *a = 8; kind = unit->kind; D_08A28694 = 0;
    if (kind >= 2) { D_08A28694 = 0x1F40095; value = unit->value; }
    else {
        int b = func_0884C644(0x84);
        kind = unit->kind; value = unit->value;
        if (b) D_08A28694 = 0x1F40098;
        else {
            int id = unit->id;
            if (id == 0x1F || id == 0x20) D_08A28694 = 0x1F40097;
            else switch (id) {
            case 0xC: case 0xD: case 0xE: D_08A28694 = 0x1F40093; break;
            case 8: case 9: case 0xA: case 0xB: D_08A28694 = 0x1F40099; break;
            case 0xF: case 0x10: case 0x11: D_08A28694 = 0x1F40094; break;
            case 0x12: case 0x13: D_08A28694 = 0x1F40098; break;
            default: D_08A28694 = 0x1F400A5; break;
            }
        }
    }
    D_08A28698 = Lim(value);
    int on = 0; if (kind != 0 && kind != 2) on = 1; D_08A2869C = on;
}
