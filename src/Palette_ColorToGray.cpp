extern "C" {
struct Color {
    unsigned int v;
};

int Palette_GetColorCount(int);
unsigned short Color5551_ToGray(unsigned short);
unsigned short Color565_ToGray(unsigned short);
unsigned short Color4444_ToGray(unsigned short);
struct Color Color8888_ToGray(struct Color);

void Palette_ColorToGray(int a0, int a1, void *a2, int a3)
{
    int n = Palette_GetColorCount(a0);
    switch (a0) {
    case 0:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToGray(v);
                break;
            case 1:
                v = Color565_ToGray(v);
                break;
            case 2:
                v = Color4444_ToGray(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 1:
        if (a3 >= 0 && a3 < n) {
            struct Color *p = (struct Color *)a2;
            struct Color c = p[a3];
            c = Color8888_ToGray(c);
            p[a3] = c;
        }
        break;
    case 2:
        if (a3 >= 0 && a3 < n) {
            unsigned short *p = (unsigned short *)a2;
            unsigned short v = *p;
            switch (a1) {
            case 0:
                v = Color5551_ToGray(v);
                break;
            case 1:
                v = Color565_ToGray(v);
                break;
            case 2:
                v = Color4444_ToGray(v);
                break;
            }
            p[a3] = v;
        }
        break;
    case 3:
        if (a3 >= 0 && a3 < n) {
            struct Color *p = (struct Color *)a2;
            struct Color c = p[a3];
            c = Color8888_ToGray(c);
            p[a3] = c;
        }
        break;
    }
}
}
