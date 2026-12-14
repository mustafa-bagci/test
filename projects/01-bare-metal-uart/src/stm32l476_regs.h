/*
 * stm32l476_regs.h — Bu projede kullandığımız register'ların elle yazılmış tanımları.
 *
 * Amaç: HAL veya CMSIS kullanmadan, adreslerin nereden geldiğini görmek.
 * Kaynak: RM0351 (STM32L4x5/L4x6 Reference Manual)
 *   - Bellek haritası:  Bölüm 2.2.2 "Memory map and register boundary addresses"
 *   - RCC:              Bölüm 6.4
 *   - GPIO:             Bölüm 8.5
 *   - USART:            Bölüm 40.8
 *
 * ALIŞTIRMA: Her adresi ve bit numarasını RM0351'de bulup doğrula.
 * Gerçek işte datasheet'e güvenmek ama doğrulamak gerekir.
 */
#ifndef STM32L476_REGS_H
#define STM32L476_REGS_H

#include <stdint.h>

/* volatile: Derleyiciye "bu adresteki değer senin bilgin dışında değişebilir,
 * her erişimde gerçekten belleğe git, optimize etme" der. Donanım register'ları
 * için ZORUNLUDUR. Kaldırıp -O2 ile derleyip disassembly'ye bakmak iyi bir deneydir. */
#define REG32(addr) (*(volatile uint32_t *)(addr))

/* ---------------- RCC (Reset and Clock Control) ---------------- */
#define RCC_BASE        0x40021000UL
#define RCC_AHB2ENR     REG32(RCC_BASE + 0x4C)   /* GPIO saatleri burada  */
#define RCC_APB1ENR1    REG32(RCC_BASE + 0x58)   /* USART2 saati burada   */

#define RCC_AHB2ENR_GPIOAEN     (1UL << 0)
#define RCC_APB1ENR1_USART2EN   (1UL << 17)

/* ---------------- GPIOA ---------------- */
#define GPIOA_BASE      0x48000000UL
#define GPIOA_MODER     REG32(GPIOA_BASE + 0x00)  /* 2 bit/pin: 00 giriş, 01 çıkış, 10 alternatif fonk., 11 analog */
#define GPIOA_OTYPER    REG32(GPIOA_BASE + 0x04)
#define GPIOA_OSPEEDR   REG32(GPIOA_BASE + 0x08)
#define GPIOA_PUPDR     REG32(GPIOA_BASE + 0x0C)
#define GPIOA_IDR       REG32(GPIOA_BASE + 0x10)
#define GPIOA_ODR       REG32(GPIOA_BASE + 0x14)
#define GPIOA_BSRR      REG32(GPIOA_BASE + 0x18)  /* Atomik set/reset: alt 16 bit set, üst 16 bit reset */
#define GPIOA_AFRL      REG32(GPIOA_BASE + 0x20)  /* Pin 0..7 için alternatif fonksiyon seçimi, 4 bit/pin */

/* ---------------- USART2 ----------------
 * Nucleo-L476RG'de PA2 (TX) ve PA3 (RX), ST-LINK'in sanal COM portuna bağlıdır.
 * Yani ekstra kablo gerekmez: USB'yi tak, bilgisayarda seri port olarak görünür. */
#define USART2_BASE     0x40004400UL
#define USART2_CR1      REG32(USART2_BASE + 0x00)
#define USART2_CR2      REG32(USART2_BASE + 0x04)
#define USART2_CR3      REG32(USART2_BASE + 0x08)
#define USART2_BRR      REG32(USART2_BASE + 0x0C)
#define USART2_ISR      REG32(USART2_BASE + 0x1C)
#define USART2_ICR      REG32(USART2_BASE + 0x20)
#define USART2_RDR      REG32(USART2_BASE + 0x24)
#define USART2_TDR      REG32(USART2_BASE + 0x28)

#define USART_CR1_UE    (1UL << 0)   /* USART Enable   */
#define USART_CR1_RE    (1UL << 2)   /* Receiver Enable */
#define USART_CR1_TE    (1UL << 3)   /* Transmitter Enable */

#define USART_ISR_ORE   (1UL << 3)   /* Overrun: yeni byte geldi ama eskisini okumadık */
#define USART_ISR_RXNE  (1UL << 5)   /* Okunacak byte var */
#define USART_ISR_TC    (1UL << 6)   /* Gönderim tamamen bitti */
#define USART_ISR_TXE   (1UL << 7)   /* TDR boş, yeni byte yazılabilir */

#define USART_ICR_ORECF (1UL << 3)

/* Reset sonrası sistem saati: MSI osilatörü, 4 MHz (RM0351 Bölüm 6.2.3).
 * Henüz saat ağacını (PLL) değiştirmiyoruz — bu 2. haftanın konusu. */
#define SYSCLK_HZ       4000000UL

#endif /* STM32L476_REGS_H */
