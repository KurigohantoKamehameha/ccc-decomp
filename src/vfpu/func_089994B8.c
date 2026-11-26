/* 0x089994B8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
float func_089994B8(float f12){ float r;
 __asm__ volatile(
  "lv.s       S000, %1\n"
  "vcst.s     S001, VFPU_2_PI\n"
  "vmul.s     S000, S000, S001\n"
  "vrot.p     C002, S000, [C,S]\n"
  "vdiv.s     S000, S003, S002\n"
  "sv.s       S000, %0\n"
  : "=m"(r) : "m"(f12) : "memory");
 return r; }
