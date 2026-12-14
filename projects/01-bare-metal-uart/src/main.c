/*
 * main.c — Proje 01: Register seviyesinde UART ve basit bir komut satırı
 *
 * Kart: Nucleo-L476RG
 *   - USART2: PA2 (TX), PA3 (RX) -> ST-LINK sanal COM portu, 115200 8N1
 *   - LD2 (yeşil LED): PA5
 *
 * Bilgisayarda seri terminal aç (Linux: `picocom -b 115200 /dev/ttyACM0`,
 * Windows: PuTTY / Tera Term) ve şu komutları dene:
 *   help, led on, led off, led toggle, info
 */
#include <stdint.h>
#include "stm32l476_regs.h"

#define BAUDRATE    115200UL
#define LED_PIN     5U
#define LINE_MAX    32U

/* ------------------------------------------------------------------ */
/* GPIO                                                                */
/* ------------------------------------------------------------------ */

static void gpio_init(void)
{
    /* 1) Saat vermeden bir çevre birimine yazarsan yazdığın HİÇBİR ŞEY etkili olmaz.
     *    STM32'de en sık yapılan hata budur. */
    RCC_AHB2ENR |= RCC_AHB2ENR_GPIOAEN;
    (void)RCC_AHB2ENR; /* Saat açıldıktan sonra kısa bir gecikme için okuma (errata önerisi) */

    /* 2) PA5 = genel amaçlı çıkış (MODER = 01).
     *    Önce ilgili 2 biti temizle, sonra yaz. "Read-modify-write" deseni. */
    GPIOA_MODER &= ~(3UL << (LED_PIN * 2));
    GPIOA_MODER |=  (1UL << (LED_PIN * 2));

    /* 3) PA2 ve PA3 = alternatif fonksiyon (MODER = 10), AF7 = USART2 */
    GPIOA_MODER &= ~((3UL << (2 * 2)) | (3UL << (3 * 2)));
    GPIOA_MODER |=  ((2UL << (2 * 2)) | (2UL << (3 * 2)));

    GPIOA_AFRL &= ~((0xFUL << (2 * 4)) | (0xFUL << (3 * 4)));
    GPIOA_AFRL |=  ((7UL   << (2 * 4)) | (7UL   << (3 * 4)));
}

static void led_set(int on)
{
    /* BSRR ile atomik yazma: ODR'yi oku-değiştir-yaz yapmaktan daha güvenli,
     * çünkü arada bir kesme aynı porta yazarsa çakışma olmaz. */
    if (on) {
        GPIOA_BSRR = (1UL << LED_PIN);
    } else {
        GPIOA_BSRR = (1UL << (LED_PIN + 16));
    }
}

static int led_get(void)
{
    return (GPIOA_ODR >> LED_PIN) & 1U;
}

/* ------------------------------------------------------------------ */
/* UART                                                                */
/* ------------------------------------------------------------------ */

static void uart_init(void)
{
    RCC_APB1ENR1 |= RCC_APB1ENR1_USART2EN;
    (void)RCC_APB1ENR1;

    USART2_CR1 = 0; /* Ayar yaparken USART kapalı olmalı (UE=0) */

    /* Baud hesabı (16x oversampling): BRR = f_ck / baud
     * 4 000 000 / 115 200 = 34.72 -> yuvarla 35.
     * Gerçek baud = 4e6/35 = 114 286 -> hata %0.8. UART genelde %2'ye kadar tolere eder.
     * ALIŞTIRMA: Yuvarlamayı neden (x + b/2) / b ile yapıyoruz? */
    USART2_BRR = (SYSCLK_HZ + BAUDRATE / 2U) / BAUDRATE;

    /* CR2/CR3 varsayılan: 1 stop bit, akış kontrolü yok -> 8N1 */
    USART2_CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
}

static void uart_putc(char c)
{
    /* "Polling": TDR boşalana kadar bekle. Basit ama CPU'yu boşa harcar.
     * Hafta 3'te bunu kesme (interrupt) + halka tampon ile değiştireceksin. */
    while (!(USART2_ISR & USART_ISR_TXE)) { }
    USART2_TDR = (uint32_t)(uint8_t)c;
}

static void uart_puts(const char *s)
{
    while (*s) {
        if (*s == '\n') {
            uart_putc('\r'); /* Terminaller satır başı için \r\n bekler */
        }
        uart_putc(*s++);
    }
}

static char uart_getc(void)
{
    for (;;) {
        uint32_t isr = USART2_ISR;
        if (isr & USART_ISR_ORE) {
            /* Overrun bayrağı temizlenmezse alıcı kilitlenmiş gibi davranır. */
            USART2_ICR = USART_ICR_ORECF;
        }
        if (isr & USART_ISR_RXNE) {
            return (char)(USART2_RDR & 0xFFU);
        }
    }
}

static void uart_put_hex32(uint32_t v)
{
    static const char hex[] = "0123456789ABCDEF";
    uart_puts("0x");
    for (int i = 7; i >= 0; i--) {
        uart_putc(hex[(v >> (i * 4)) & 0xFU]);
    }
}

/* ------------------------------------------------------------------ */
/* Komut satırı                                                        */
/* ------------------------------------------------------------------ */

static int str_eq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* Satır okuma. GÜVENLİK NOTU: Tampon taşmasına karşı sınır kontrolü var.
 * Gömülü cihazlarda UART üzerinden gelen veri "güvenilmez girdi"dir.
 * Firmware güvenlik denetimlerinde ilk bakılan yerlerden biri budur. */
static void read_line(char *buf, uint32_t max)
{
    uint32_t n = 0;
    for (;;) {
        char c = uart_getc();
        if (c == '\r' || c == '\n') {
            uart_puts("\n");
            break;
        }
        if ((c == '\b' || c == 0x7F) && n > 0) { /* Backspace */
            n--;
            uart_puts("\b \b");
            continue;
        }
        if (c >= ' ' && c <= '~' && n < max - 1U) {
            buf[n++] = c;
            uart_putc(c); /* echo */
        }
    }
    buf[n] = '\0';
}

static void handle_command(const char *cmd)
{
    if (str_eq(cmd, "help")) {
        uart_puts("Komutlar: help, led on, led off, led toggle, info\n");
    } else if (str_eq(cmd, "led on")) {
        led_set(1);
        uart_puts("LED acik\n");
    } else if (str_eq(cmd, "led off")) {
        led_set(0);
        uart_puts("LED kapali\n");
    } else if (str_eq(cmd, "led toggle")) {
        led_set(!led_get());
        uart_puts(led_get() ? "LED acik\n" : "LED kapali\n");
    } else if (str_eq(cmd, "info")) {
        uart_puts("GPIOA_MODER = ");
        uart_put_hex32(GPIOA_MODER);
        uart_puts("\nUSART2_BRR  = ");
        uart_put_hex32(USART2_BRR);
        uart_puts("\n");
    } else if (cmd[0] != '\0') {
        uart_puts("Bilinmeyen komut. 'help' yaz.\n");
    }
}

int main(void)
{
    char line[LINE_MAX];

    gpio_init();
    uart_init();

    uart_puts("\n=== Proje 01: bare-metal UART (STM32L476) ===\n");
    uart_puts("'help' yazip Enter'a bas.\n");

    for (;;) {
        uart_puts("> ");
        read_line(line, sizeof line);
        handle_command(line);
    }
}
