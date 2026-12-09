extern void __vec_delete(void *, int, int, void (*)(void), int, int);
extern void func_0889C980(void), func_088B94F8(void), func_088B6764(void);
extern void Layout_Delete(void *, int);
extern void Mem_Free(void *);
extern int func_0880559C();
extern int func_08857F78();
extern int func_08873DCC();
extern int func_0888CD84();
extern int func_0889C9E0();
extern int func_088BA88C();

void func_08856A0C(char *screen, unsigned int flags)
{
    if (screen != (void *)0x0) {
        func_08857F78(screen);
        __vec_delete(screen + 0xa10, 3, 0x40, func_0889C980, 0, 0);
        func_0889C9E0((void *)(screen + 0x980), 2);
        func_0888CD84(screen + 0x920, 2);
        func_0880559C(screen + 0x710, 2);
        func_08873DCC(screen + 0x5e0, 2);
        func_088BA88C((void *)(screen + 0x5b0), 2);
        func_088BA88C((void *)(screen + 0x580), 2);
        __vec_delete(screen + 0x4e0, 2, 0x50, func_088B94F8, 0, 0);
        Layout_Delete(screen + 0x480, 2);
        Layout_Delete(screen + 0x420, 2);
        Layout_Delete(screen + 0x3c0, 2);
        Layout_Delete(screen + 0x360, 2);
        Layout_Delete(screen + 0x300, 2);
        __vec_delete(screen + 0x240, 2, 0x60, func_088B6764, 0, 0);
        Layout_Delete(screen + 0x1e0, 2);
        Layout_Delete(screen + 0x180, 2);
        __vec_delete(screen + 0xc0, 2, 0x60, func_088B6764, 0, 0);
        Layout_Delete(screen + 0x60, 2);
        Layout_Delete(screen, 2);
        if ((flags & 1) != 0) {
            Mem_Free(screen);
        }
    }
}
