ENTRY(hdmi_key1_event)
SECTIONS
{
  . = 0x15400;
  .text : {
    KEEP(*(.text.store_page_state))
    KEEP(*(.text.draw_type_c_or_hdmi))
    *(.text*)
    *(.rodata*)
  }
  /DISCARD/ : {
    *(.data*)
    *(.bss*)
    *(.ARM.exidx*)
    *(.ARM.extab*)
    *(.comment*)
    *(.note*)
  }
}
