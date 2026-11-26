/* 0x089989B8 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_089989B8(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.s       S000, 0x0($5)\n"
  "lv.s       S001, 0x4($5)\n"
  "lv.s       S002, 0x8($5)\n"
  "vdot.t     S010, C000, C000\n"
  "vzero.s    S011\n"
  "vcmp.s     ez, S010, S010\n"
  "vrsq.s     S010, S010\n"
  "vcmovt.s   S010, S011, 0\n"
  "vpfxd      1, 1, 1, M\n"
  "vscl.t     C000, C000, S010\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  "sv.s       S002, 0x8($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
