/* ------------------------------------------------------------------
 * linker.ld — STM32F103C8T6 (Blue Pill)
 *
 * Describes memory layout and section placement for the linker.
 * ------------------------------------------------------------------ */

ENTRY(Reset_Handler)

MEMORY
{
  /* STM32F103C8 Flash: starts at 0x08000000, 64 KB */
  FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 64K

  /* STM32F103C8 RAM: starts at 0x20000000, 20 KB */
  RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 20K
}

/* Stack grows down from the top of RAM. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
  /* Vector table must be the very first thing in Flash. */
  .isr_vector :
  {
    . = ALIGN(4);
    KEEP(*(.isr_vector))
    . = ALIGN(4);
  } > FLASH

  /* Code and read-only constants. */
  .text :
  {
    . = ALIGN(4);
    *(.text)
    *(.text*)
    *(.rodata)
    *(.rodata*)
    . = ALIGN(4);
  } > FLASH

  /* Initialized globals: stored in Flash, copied to RAM at boot. */
  _sidata = LOADADDR(.data);
  .data :
  {
    . = ALIGN(4);
    _sdata = .;
    *(.data)
    *(.data*)
    . = ALIGN(4);
    _edata = .;
  } > RAM AT> FLASH

  /* Uninitialized globals: zeroed at boot. */
  .bss :
  {
    . = ALIGN(4);
    _sbss = .;
    *(.bss)
    *(.bss*)
    *(COMMON)
    . = ALIGN(4);
    _ebss = .;
  } > RAM

  /DISCARD/ : { *(.ARM.exidx*) }
}
