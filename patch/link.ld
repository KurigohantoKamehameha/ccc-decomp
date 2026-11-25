OUTPUT_ARCH(mips)
ENTRY(ccc43_draw_tramp)
SECTIONS
{
  . = 0x08B6F510;
  .text : { *(.text.tramp) *(.text*) }
  .rodata : { *(.rodata*) }
  .data : { *(.data*) *(.sdata*) }
  .bss : { *(.bss*) *(.sbss*) *(COMMON) }
  /DISCARD/ : { *(.MIPS.abiflags) *(.reginfo) *(.pdr) *(.comment) *(.gnu.attributes) *(.note*) *(.mdebug*) }
}
