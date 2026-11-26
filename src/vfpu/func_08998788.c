/* 0x08998788 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void* func_08998788(void* a0, float f12, float f13, float f14){
 __asm__ volatile(
  "swc1 $f12, 0x0($4)\n"
  "swc1 $f13, 0x4($4)\n"
  "swc1 $f14, 0x8($4)\n"
  : : : "memory");
 return a0; }
