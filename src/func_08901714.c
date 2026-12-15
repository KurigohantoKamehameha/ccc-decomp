typedef struct Part { void *list; int pad[3]; } Part;
typedef struct Mdl { char pad[0x18]; int n; } Mdl;
typedef struct O { unsigned int flags; Mdl *mdl; char pad[0x38]; float mtx[16]; char pad2[0x204 - 0x80]; Part *part; void *list; } O;
int func_08906B5C(O *);
void func_089020EC(O *);
void func_08996744(int);
void sceGuSetMatrix(int, const float *);
void sceGuCallList(const void *);
void func_08901714(O *o)
{
    int i;
    if (o->flags & 0x8000) {
        if (func_08906B5C(o)) return;
    }
    if (!(o->flags & 0x100)) func_089020EC(o);
    func_08996744(0);
    if (!(o->flags & 0x18)) {
        for (i = 0; i < o->mdl->n; i++) {
            sceGuCallList(o->part[i].list);
        }
    } else {
        sceGuSetMatrix(2, o->mtx);
        sceGuCallList(o->list);
    }
}
