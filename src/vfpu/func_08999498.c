/* 0x08999498 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
float func_08999498(float f12){ float r;
 __asm__ volatile(
  "lv.s       S000, %1\n"
  "vsqrt.s    S000, S000\n"
  "sv.s       S000, %0\n"
  : "=m"(r) : "m"(f12) : "memory");
 return r; }
