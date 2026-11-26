/* 0x08999980 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08999980(void* a0, void* a1){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C000, 0x0($5)\n"
  "vneg.t     C000, C000\n"
  "sv.q       C000, 0x0($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
