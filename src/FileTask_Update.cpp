struct Task { char name[0x40]; int flags; unsigned state; long long size; void *data; int heap; int f58; int f5C; int node[2]; };
struct ListNode { struct Task *task; struct ListNode *next; };
struct SaveState { char p0[0x58]; int f58; };
extern "C" {
void func_0890B980(void);
int func_0890B2F0(void);
int func_0890B4D8(void);
void func_0890B774(void);
char *strcpy(char *, const char *);
int func_0890B368(char *, long long *);
void *Heap_Get(int);
void *Heap_NewOrFail(void *, int, int, int, const char *, int);
void *Heap_NewTaggedOrFail(void *, int, int, int, const char *, int);
int func_0890B3C0(int, char *, long long, long long, void *, long long);
int func_0897C300(int, int *);
int func_0890B490(void);
void ObjFile_CreateEntry(struct Task *, void *, int, int, int);
void func_0890CE9C(struct Task *, void *, int, int, int);
void ObjFile_CreatePackEntry(struct Task *, void *, int, int, int, int, int);
void DList_Remove(void *);
void func_088E416C(int, void *);
void func_0897C1E8(int);
void func_0890DA58(struct Task *);
void func_0896E640(void);
extern struct ListNode D_08B6C460;
extern struct SaveState g_Save;
extern int D_08B6C46C, D_08B6C470;
extern const long long D_089BE708;
extern const char D_089BE720[1];
void FileTask_Update(void) {
    func_0890B980();
    if (func_0890B2F0()) return;
    if (func_0890B4D8()) {
        func_0890B774();
        g_Save.f58 = 0;
        return;
    }
    struct ListNode *n = D_08B6C460.next;
    if (n != &D_08B6C460) {
        struct Task *t = n->task;
        char path[0x100];
        int st, st2;
        strcpy(path, t->name);
        switch ((int)t->state) {
        case 0:
            func_0890B368(path, &t->size);
            if (t->flags & 0x10) t->data = Heap_NewTaggedOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0xF7);
            else if (t->flags & 4) t->data = Heap_NewTaggedOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0xFE);
            else t->data = Heap_NewOrFail(Heap_Get(t->heap), (int)t->size, 3, 0x10, D_089BE720, 0x104);
            if (!t->data) break;
            t->state = 0xA;
        case 0xA:
            if (func_0890B3C0(D_08B6C470, path, D_089BE708, t->size, t->data, t->size)) break;
            t->state = 0x14;
        case 0x14:
            func_0897C300(D_08B6C470, &st);
            if (st == 2) t->state = 0x1E;
            else if (st == 3) t->state = 0xA;
            if ((int)t->state != 0x1E) break;
        case 0x1E:
            if (!func_0890B490()) break;
            t->state = 0x28;
        case 0x28: {
            if (t->flags & 0x40) ObjFile_CreateEntry(t, t->data, t->flags, (int)t->size, t->heap);
            else if (t->flags & 0x10) func_0890CE9C(t, t->data, t->flags, (int)t->size, t->heap);
            else ObjFile_CreatePackEntry(t, t->data, t->flags, (int)t->size, t->heap, t->f58, t->f5C);
            DList_Remove(&t->node);
            func_088E416C(D_08B6C46C, t);
            break;
        }
        case 0x32:
            func_0897C1E8(D_08B6C470);
            t->state = 0x33;
        case 0x33:
            func_0897C300(D_08B6C470, &st2);
            if (st2) break;
            func_0890DA58(t);
            break;
        }
    }
    func_0896E640();
}
}
