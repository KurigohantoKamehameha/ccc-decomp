#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Config { int path; REF(char) name; int f08, f0C, f10, f14; REF_FUNCTION(void, start, (void)); int f1C; REF_FUNCTION(void, stop, (void)); int f24; };
extern const char D_08A24034[UNSIZED], D_08A24060[UNSIZED], D_08A2406C[UNSIZED], D_08A24074[UNSIZED], D_08A240B4[UNSIZED], D_08A240B8[UNSIZED], D_08A24088[UNSIZED], D_08A240D4[UNSIZED];
extern int func_0897DDDC(int);
extern int func_0897DBF8(void);
extern void func_08984A78(int, const char *, int);
extern void func_089848EC(int, const char *);
extern void func_08984910(int, const char *, int);
extern void func_08984930(int, const char *, int, int);
extern void func_089845E4(char *, int, const char *, const char *, ...);
extern void crifsioutil_RegisterCallbacks(void);
extern void crifsioutil_UnregisterCallbacks(void);
extern void *func_08976CD8(struct Config *, Addr, int);
extern void func_08977268(void *, int);

void *func_0897DC00(int kind, int path, int work, int size)
{
    struct Config config;
    char name[0x20];
    int needed;
    void *thread;
    if (kind >= 8) {
        func_08984930(0, D_08A240D4, kind, 7);
        return 0;
    }
    if (func_0897DDDC(kind) != 0) {
        func_08984910(0, D_08A24034, kind);
        return 0;
    }
    needed = func_0897DBF8();
    if (work == 0 || size < needed) {
        func_08984A78(0, D_08A24060, -3);
        return 0;
    }
    if (kind != 7)
        func_089845E4(name, 0x20, D_08A2406C, D_08A24074, kind);
    else
        func_089845E4(name, 0x20, D_08A240B4, D_08A240B8);
    config.path = path;
    config.name = name;
    config.f08 = 0;
    config.f0C = 0;
    config.f10 = 0;
    config.f14 = 0;
    config.start = 0;
    config.f1C = 0;
    config.stop = 0;
    config.f24 = 0;
    if (kind == 0) {
        config.start = crifsioutil_RegisterCallbacks;
        config.stop = crifsioutil_UnregisterCallbacks;
    }
    config.f10 = 0x1000;
    config.f14 = kind == 7 ? 0x32 : 0x18;
    thread = func_08976CD8(&config, work, needed);
    if (thread == 0) {
        func_089848EC(0, D_08A24088);
        return 0;
    }
    if (kind == 7)
        func_08977268(thread, 0x32);
    else
        func_08977268(thread, 0x18);
    return thread;
}
