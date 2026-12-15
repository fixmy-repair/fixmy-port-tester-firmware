SECTIONS
{
  . = 0x17000;
  .text : { *(.text*) *(.rodata*) }
  /DISCARD/ : { *(.data*) *(.bss*) *(.ARM.exidx*) *(.ARM.extab*) }
}
