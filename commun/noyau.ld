ENTRY(debut)
SECTIONS {
    . = 1M;
    .text : { KEEP(*(.multiboot)) *(.text*) }
    .rodata : { *(.rodata*) }
    .data : { *(.data*) }
    .bss : { *(.bss*) *(COMMON) }
    /DISCARD/ : { *(.note*) *(.eh_frame) }
}
