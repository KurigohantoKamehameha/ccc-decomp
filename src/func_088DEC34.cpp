/* 0x088DEC34 — matches SNC 1.2.7503.0 -O2 CPP. */
struct O { char pad[0x140]; char name[0x20]; };
extern "C" const char *D_08A29658; extern "C" unsigned strlen(const char *); extern "C" int strncmp(const char *, const char *, unsigned);
extern "C" int func_088DEC34(O *o){ if (o) { const char *k = D_08A29658; if (strncmp(o->name, k, strlen(k)) == 0) return 1; } return 0; }

