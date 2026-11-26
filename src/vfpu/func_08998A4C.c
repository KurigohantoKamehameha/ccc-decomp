/* 0x08998A4C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998A4C(void* a0, void* a1, void* a2){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C010, 0x0($5)\n"
  "lv.q       C020, 0x0($6)\n"
  "vzero.s    S003\n"
  "vcrsp.t    C000, C010, C020\n"
  "sv.q       C000, 0x0($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
