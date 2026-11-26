/* 0x089987BC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_089987BC(void* a0, void* a1, void* a2){
 __asm__ volatile(
  ".set push\n.set noreorder\n"
  "lv.s       S000, 0x0($5)\n"
  "lv.s       S001, 0x4($5)\n"
  "lv.s       S002, 0x8($5)\n"
  "lv.s       S010, 0x0($6)\n"
  "lv.s       S011, 0x4($6)\n"
  "lv.s       S012, 0x8($6)\n"
  "vadd.t     C000, C000, C010\n"
  "sv.s       S000, 0x0($4)\n"
  "sv.s       S001, 0x4($4)\n"
  "sv.s       S002, 0x8($4)\n"
  ".set pop\n"
  : : : "memory");
 return a0; }
