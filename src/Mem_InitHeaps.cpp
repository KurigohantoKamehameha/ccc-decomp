extern "C" {
typedef struct Cfg { int v[7]; } Cfg;
typedef struct Save { char p[0x40]; Cfg cfg; char p5C[0xAC - 0x5C]; int lang; } Save;
extern void func_0890E804(void);
extern void Heap_InitAll(int, int, int, int, int, int, int, int);
extern void *Mem_NewFromHeap(int, unsigned int, int);
extern void *D_08A27470;

void Mem_InitHeaps(void)
{
    func_0890E804();
    Heap_InitAll(0x400, 0x1067800, 0x80000, 0xE6666, 0x119999, 0x82000, 0xAF000, 0x500000);
    D_08A27470 = Mem_NewFromHeap(1, 0x80000, 0x10);
}

}
