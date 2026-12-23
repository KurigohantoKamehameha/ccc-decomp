typedef struct { char p[0x90]; short flags; } M;
typedef struct { char p[0x92C]; M *model; } A;
extern void Osioki_DeleteEffect(A *);
extern M *EffectSystem_Create(int, int);
void Osioki_CreateEffect(A *a, int kind)
{
    int id = -1;
    M *m;
    switch (kind) {
    case 0:
        id = 0x2032172;
        break;
    case 1:
        id = 0x20322B2;
        break;
    case 2:
        id = 0x2032173;
        break;
    case 3:
        id = 0x20322B3;
        break;
    case 4:
        id = 0x2032177;
        break;
    case 5:
        break;
    }
    if (id != -1) {
        Osioki_DeleteEffect(a);
        m = EffectSystem_Create(id, 1);
        if (m) {
            m->flags |= 0x4000;
            if (id == 4)
                a->model = m;
        }
    }
}
