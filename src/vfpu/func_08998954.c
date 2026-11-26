/* 0x08998954 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
float func_08998954(void* a0, void* a1){ float r;
 __asm__ volatile(
  "lv.s       S000, 0x0($4)\n"
  "lv.s       S001, 0x4($4)\n"
  "lv.s       S002, 0x8($4)\n"
  "lv.s       S010, 0x0($5)\n"
  "lv.s       S011, 0x4($5)\n"
  "lv.s       S012, 0x8($5)\n"
  "vdot.t     S000, C000, C010\n"
  "sv.s       S000, %0\n"
  : "=m"(r) :  : "memory");
 return r; }
