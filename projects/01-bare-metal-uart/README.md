# Proje 01 — Register Seviyesinde UART (STM32L476, HAL yok)

**Amaç:** Bir mikrodenetleyicinin açılıştan ilk "merhaba" mesajına kadar ne yaptığını hiçbir kütüphane kullanmadan, satır satır anlamak.
Bu bilgi ileride **secure boot, firmware analizi ve güvenlik denetimi** yaparken temel olacak. Bir firmware'i Ghidra'da açtığında
ilk göreceğin şey tam olarak buradaki vektör tablosu ve Reset_Handler olacak.

## Donanım
- **Nucleo-L476RG.** Başka bir STM32 kartı alırsan adresleri o kartın Reference Manual'ından değiştirmen gerekir. Bu da iyi bir alıştırma.
- Ekstra kablo yok. USART2, ST-LINK üzerinden USB'de sanal seri port olarak görünür.

## Dosyalar
| Dosya | Ne öğretir |
|---|---|
| `src/stm32l476_regs.h` | Bellek eşlemeli (memory-mapped) register'lar, `volatile`, bit maskeleri |
| `src/startup.c` | Vektör tablosu, Reset_Handler, `.data`/`.bss` başlatma, FPU açma, weak alias |
| `linker.ld` | Flash/RAM yerleşimi, VMA ve LMA farkı, yığının yeri |
| `src/main.c` | Saat açma, GPIO modları, alternatif fonksiyon, baud hesabı, polling UART, güvenli satır okuma |
| `Makefile` | Çapraz derleme bayrakları, `-nostdlib`, map dosyası, OpenOCD ile yükleme |

## Kurulum
**Linux / WSL:**
```bash
sudo apt install gcc-arm-none-eabi openocd picocom make
```
**Windows:** WSL kullan (önerilen) veya *Arm GNU Toolchain* + *OpenOCD* + *Make for Windows* kur.

## Derle, yükle, çalıştır
```bash
make            # build/firmware.elf ve .bin
make flash      # kart USB'ye takılıyken
picocom -b 115200 /dev/ttyACM0   # çıkış: Ctrl-A Ctrl-X
```
Kart yoksa: `make` ve `make disasm` yine çalışır. Donanım gelene kadar ELF, map ve disassembly üzerinde çalışabilirsin.

Beklenen çıktı:
```
=== Proje 01: bare-metal UART (STM32L476) ===
'help' yazip Enter'a bas.
> led on
LED acik
```

> Not: Kod derleniyor ve vektör tablosu doğrulandı. Ancak gerçek bir kartta henüz denenmedi.
> İlk yüklemede sorun çıkarsa çözmek, bu projenin en öğretici kısmı olacak. Hatayı `PROGRESS.md`'ye yaz, birlikte bakalım.

## Kendini test et (cevapları kendi cümlelerinle `NOTLAR.md`'ye yaz)
1. Çekirdek reset'ten çıkınca Reset_Handler'ın adresini nereden biliyor? `make` sonrası
   `arm-none-eabi-objdump -s -j .isr_vector build/firmware.elf` çıktısındaki ilk iki kelimeyi açıkla.
   İkinci değer neden `...44` değil de `...45`? (İpucu: Thumb)
2. `startup.c`'deki `.bss` sıfırlama döngüsünü silersen hangi tür hata oluşur? Bu hata neden her zaman ortaya çıkmaz?
3. `volatile`'ı `REG32`'den kaldır, `make disasm` yap ve `uart_putc` fonksiyonunun assembly'sini karşılaştır. Ne değişti?
4. `RCC_APB1ENR1 |= ...` satırını yorum satırı yaparsan ne olur? Neden?
5. `build/firmware.map` dosyasında `main` hangi adreste? `.text` toplam kaç byte?
6. **Güvenlik:** `read_line`'daki `n < max - 1U` kontrolünü kaldırırsan ne olur? Bir saldırgan UART'tan bunu nasıl istismar edebilir?
   (Bu tür hata gerçek IoT cihazlarında sık bulunur ve EN 18031 / CRA denetimlerinde aranır.)

## Geliştirme görevleri (sırayla)
- [ ] **G1:** `uptime` komutu ekle. Bunun için SysTick ile 1 ms'lik sayaç yaz (`SysTick_Handler`'ı kendin tanımla).
- [ ] **G2:** Sistem saatini PLL ile 80 MHz'e çıkar ve BRR'yi yeniden hesapla. (Flash wait state'i unutma: RM0351 Bölüm 3.3.3)
- [ ] **G3:** Alıcıyı kesme (USART2 IRQ 38) + halka tampon (ring buffer) yapısına çevir. Vektör tablosunu genişletmen gerekecek.
- [ ] **G4:** Mavi kullanıcı butonunu (B1, PC13) okuyup her basışta UART'a mesaj yazdır.
- [ ] **G5 (güvenlik):** `info` komutu register değerlerini sızdırıyor. Bunu, sadece `debug` modunda çalışacak bir komuta çevir.
  "Üretim firmware'inde debug arayüzü bırakmamak" EN 18031 ve ETSI EN 303 645'te de geçen bir gereklilik.

## Claude Code ile çalışma
Bu repoda `embedded-systems` ve `cpp-pro` ajanları hazır. Örnek istekler:
- *"embedded-systems ajanıyla G1 için çözümümü incele, kodu yazma, sadece hatalarımı ve eksiklerimi söyle."*
- *"Bana startup.c hakkında 5 soruluk bir sınav yap."*

Öneri: Önce **kendin yaz**, sonra Claude'a inceletme. Kodu baştan Claude'a yazdırırsan öğrenemezsin. Bu alanda seni
değerli yapacak şey, yapay zekânın yazdığı kodun **doğru olup olmadığını anlayabilmen**.
