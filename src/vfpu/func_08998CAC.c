/* 0x08998CAC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998CAC(void* a0, void* a1, void* a2){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.q       C000, 0x0($5)\n"
  "lv.q       C010, 0x10($5)\n"
  "lv.q       C020, 0x20($5)\n"
  "lv.q       C030, 0x30($5)\n"
  "lv.q       C100, 0x0($6)\n"
  "vadd.t     C100, C100, C030\n"
  "sv.q       C000, 0x0($4)\n"
  "sv.q       C010, 0x10($4)\n"
  "sv.q       C020, 0x20($4)\n"
  "sv.q       C100, 0x30($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
