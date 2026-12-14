/*
 * startup.c — Mikrodenetleyici açıldığında main()'den ÖNCE ne olur?
 *
 * Cortex-M çekirdeği reset'ten çıkınca:
 *   1. Flash'ın başındaki (0x08000000) ilk 32-bit değeri yığın işaretçisine (SP) yükler.
 *   2. İkinci 32-bit değeri Reset_Handler'ın adresi olarak alır ve oraya atlar.
 * Bu iki değer ve diğer kesme adresleri "vektör tablosu"dur.
 *
 * Reset_Handler'ın görevi C dilinin varsaydığı ortamı kurmaktır:
 *   - .data: İlk değeri olan global değişkenler. Değerleri flash'ta durur,
 *     RAM'e KOPYALANMALIDIR.
 *   - .bss:  İlk değeri olmayan (veya 0 olan) globaller. RAM'de SIFIRLANMALIDIR.
 * Bunlar yapılmazsa `int sayac = 5;` gibi bir global, main'de 5 olmaz!
 */
#include <stdint.h>

/* Linker script'te (linker.ld) tanımlanan semboller. Değerleri yok,
 * sadece ADRESLERİ anlamlı — bu yüzden &_sdata şeklinde kullanılıyor. */
extern uint32_t _estack;
extern uint32_t _sidata;  /* .data'nın flash'taki kaynağı */
extern uint32_t _sdata, _edata;
extern uint32_t _sbss, _ebss;

int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Bilinmeyen bir kesme veya hata olursa buraya düşeriz. Debugger ile
 * durdurduğunda burada takılıysan bir şeyler ters gitmiştir. */
void Default_Handler(void)
{
    for (;;) { }
}

/* "weak alias": Kullanıcı aynı isimde bir fonksiyon yazarsa onunki kullanılır,
 * yazmazsa Default_Handler. Hafta 3'te USART2_IRQHandler'ı böyle yazacaksın. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void) __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Vektör tablosu. section(".isr_vector") sayesinde linker bunu flash'ın
 * EN BAŞINA koyar. Sadece çekirdek (sistem) kesmelerini listeliyoruz;
 * çevre birimi kesmeleri (USART2 = IRQ 38 vb.) Hafta 3'te eklenecek. */
__attribute__((section(".isr_vector"), used))
const void *const vector_table[16] = {
    &_estack,            /* 0: Başlangıç yığın işaretçisi */
    Reset_Handler,       /* 1: Reset */
    NMI_Handler,         /* 2 */
    HardFault_Handler,   /* 3 */
    MemManage_Handler,   /* 4 */
    BusFault_Handler,    /* 5 */
    UsageFault_Handler,  /* 6 */
    0, 0, 0, 0,          /* 7-10: ayrılmış */
    SVC_Handler,         /* 11 */
    DebugMon_Handler,    /* 12 */
    0,                   /* 13: ayrılmış */
    PendSV_Handler,      /* 14 */
    SysTick_Handler,     /* 15 */
};

/* Coprocessor Access Control Register (Cortex-M4, System Control Block) */
#define SCB_CPACR (*(volatile uint32_t *)0xE000ED88UL)

void Reset_Handler(void)
{
    /* FPU'yu aç (CP10 ve CP11'e tam erişim). Makefile'da -mfloat-abi=hard kullandığımız
     * için derleyici float işlemlerinde FPU komutları üretir. FPU kapalıyken bu komutlar
     * çalışırsa UsageFault (-> HardFault) oluşur. */
    SCB_CPACR |= (0xFUL << 20);
    __asm volatile ("dsb\n isb" ::: "memory");

    /* .data'yı flash'tan RAM'e kopyala */
    uint32_t *src = &_sidata;
    for (uint32_t *dst = &_sdata; dst < &_edata; ) {
        *dst++ = *src++;
    }

    /* .bss'i sıfırla */
    for (uint32_t *dst = &_sbss; dst < &_ebss; ) {
        *dst++ = 0;
    }

    main();

    /* main asla dönmemeli; dönerse burada dur. */
    for (;;) { }
}
