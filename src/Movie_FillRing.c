typedef struct Ring {
    int total;
    int f04;
    void *ring;
} Ring;

typedef struct Packet {
    char data[0x800];
} Packet;

void func_08918114(Ring *);
int func_08918014(Ring *);
int sceMpegRingbufferAvailableSize(void *);
int sceMpegRingbufferPut(void *, int, int);
void func_0891801C(Ring *, int);
void func_089180CC(Ring *);
void func_089180F0(Ring *);
void sceKernelDelayThread(int);
void sceKernelExitThread(int);

int Movie_FillRing(int argc, Ring **argp) {
    int size = 0;
    Ring *p = *argp;
    int pos = 0;
    while (1) {
        func_08918114(p);
        if (func_08918014(p) == 3) break;
        size = sceMpegRingbufferAvailableSize(p->ring);
        if (func_08918014(p) == 1) {
            size = sceMpegRingbufferPut(p->ring, 0x20, size);
            if (size < 0) {
                func_0891801C(p, 2);
                func_089180CC(p);
                size = 0;
            }
            pos += (int)((Packet *)0 + size);
            size = p->total;
        } else {
            size = p->total;
        }
        if (pos == size && func_08918014(p) == 1) {
            func_0891801C(p, 3);
            func_089180F0(p);
            break;
        }
        sceKernelDelayThread(100);
    }
    sceKernelExitThread(0);
    return 0;
}
