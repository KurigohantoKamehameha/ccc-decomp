struct Color { unsigned int v; };
int func_08908D18(int);
unsigned short func_089099B0(unsigned short);
unsigned short func_08909ABC(unsigned short);
unsigned short func_08909BB0(unsigned short);
struct Color func_08909CC0(struct Color);
void func_0890A520(int a0, int a1, void *a2, int a3) {
    int n = func_08908D18(a0);
    switch (a0) {
    case 0:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0: v = func_089099B0(v); break;
            case 1: v = func_08909ABC(v); break;
            case 2: v = func_08909BB0(v); break;
            }
            p[a3] = v;
        }
        break;
    case 1:
        if (a3 >= 0 && a3 < n) {
            struct Color *p = (struct Color *)a2;
            struct Color c = p[a3];
            c = func_08909CC0(c);
            p[a3] = c;
        }
        break;
    case 2:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0: v = func_089099B0(v); break;
            case 1: v = func_08909ABC(v); break;
            case 2: v = func_08909BB0(v); break;
            }
            p[a3] = v;
        }
        break;
    case 3:
        if (a3 >= 0 && a3 < n) {
            struct Color *p = (struct Color *)a2;
            struct Color c = p[a3];
            c = func_08909CC0(c);
            p[a3] = c;
        }
        break;
    }
}
