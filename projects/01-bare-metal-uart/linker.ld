/*
 * linker.ld — Kodun ve verinin bellekte NEREYE yerleşeceğini tanımlar.
 * STM32L476RG: 1 MB Flash @ 0x08000000, SRAM1 96 KB @ 0x20000000
 * (SRAM2 32 KB @ 0x10000000 şimdilik kullanılmıyor.)
 */
ENTRY(Reset_Handler)

MEMORY
{
    FLASH (rx)  : ORIGIN = 0x08000000, LENGTH = 1024K
    RAM   (rwx) : ORIGIN = 0x20000000, LENGTH = 96K
}

/* Yığın RAM'in en sonundan başlar ve aşağı doğru büyür. */
_estack = ORIGIN(RAM) + LENGTH(RAM);

SECTIONS
{
    /* Vektör tablosu flash'ın en başında OLMALI. */
    .isr_vector :
    {
        . = ALIGN(4);
        KEEP(*(.isr_vector))
        . = ALIGN(4);
    } > FLASH

    /* Kod ve sabit veriler */
    .text :
    {
        . = ALIGN(4);
        *(.text*)
        *(.rodata*)
        . = ALIGN(4);
    } > FLASH

    /* .data: RAM'de çalışır (VMA) ama ilk değerleri flash'ta saklanır (LMA). */
    _sidata = LOADADDR(.data);
    .data :
    {
        . = ALIGN(4);
        _sdata = .;
        *(.data*)
        . = ALIGN(4);
        _edata = .;
    } > RAM AT > FLASH

    /* .bss: Sadece RAM'de yer kaplar, flash'ta yer kaplamaz. */
    .bss (NOLOAD) :
    {
        . = ALIGN(4);
        _sbss = .;
        *(.bss*)
        *(COMMON)
        . = ALIGN(4);
        _ebss = .;
    } > RAM

    /DISCARD/ : { *(.ARM.exidx*) *(.ARM.attributes) }
}
