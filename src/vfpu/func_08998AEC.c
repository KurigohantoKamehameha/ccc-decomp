/* 0x08998AEC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998AEC(void* a0, void* a1, void* a2){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.s       S100, 0x0($5)\n"
  "lv.s       S101, 0x4($5)\n"
  "lv.s       S110, 0x8($5)\n"
  "lv.s       S111, 0xC($5)\n"
  "lv.s       S200, 0x0($6)\n"
  "lv.s       S201, 0x4($6)\n"
  "vtfm2.p    C000, E100, C200\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
