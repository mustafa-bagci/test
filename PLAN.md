# Yol Haritası: Gömülü Sistem Güvenliği ve AB Siber Güvenlik Uyum Mühendisliği

> Hedef: 18–24 ay içinde, Türkiye'den AB'ye bağlı (internete, Wi‑Fi'a veya Bluetooth'a bağlanan) ürün ihraç eden üreticilere
> **cihaz yazılımı (firmware) güvenliği ve CRA / EN 18031 uyumu** hizmeti veren, kendi işini kurmuş bir mühendis olmak.

---

## 1. Neden bu alan? Kriterlerine göre kontrol

| Senin kriterin | Bu alanda durum |
|---|---|
| Sadece bir mühendisin yapabileceği iş | C, işlemci mimarisi (ARM), işletim sistemi, kriptografi, donanım ve regülasyonun kesiştiği bir alan. Bilgisayar mühendisliği müfredatının tam karşılığı. |
| Vasıfsız biri yapay zekayla hızlıca yapamamalı | İş fiziksel bir cihaz üzerinde yapılıyor: kart, debugger, osiloskop, UART/JTAG. Ayrıca **sorumluluk** gerektiriyor: Üretici, AB pazarına girerken "bu ürün güvenli" diye beyan veriyor. Yapay zekâ uzmanı hızlandırır ama uzmanın yerini almaz. Bir hata ürünün AB'den toplatılması ve para cezası demek. |
| Rekabet az olmalı | Türkiye'de gömülü sistem bilen çok, AB siber güvenlik regülasyonunu bilen az, ikisini birden bilen ve bunu KOBİ'lere anlatabilen neredeyse yok. Türkçe kaynak da çok kısıtlı; bu alanda ilk hareket eden avantajlı olacak. |
| Kendi işim, kimseye bağlı olmamak | Müşteriler fabrikalar ve elektronik üreticileri. Proje bazlı danışmanlık önce işe dönüşür, sonra şirket kurulur, en sonunda ürüne/araca dönüşür. |
| Para kazandırmalı | Müşteri bunu "isteğe bağlı" bir şey olarak almıyor. **Yasal zorunluluk ve son tarih var**, uyumsuz ürün AB'de satılamıyor. Gelir Euro bazlı ihracatçılardan geliyor. |

### Talebi doğuran yasal takvim (AB)
- **Telsiz Ekipmanları Direktifi (RED) siber güvenlik ek düzenlemesi ve EN 18031-1/2/3 standartları:** 1 Ağustos 2025'ten beri **zorunlu**. Wi‑Fi veya Bluetooth içeren her cihazı (akıllı beyaz eşya, kamera, sensör, giyilebilir cihaz vb.) kapsıyor.
- **Cyber Resilience Act (CRA):** 11 Eylül 2026'dan beri zafiyet raporlama yükümlülüğü **yürürlükte**. **11 Aralık 2027'den itibaren** "dijital unsurlu" ürünlerin tamamı için tüm gereklilikler geçerli olacak: güvenli tasarım, yazılım bileşen listesi (SBOM), güncelleme desteği, zafiyet yönetimi ve teknik dosya. Cezalar 15 milyon €'ya veya cironun %2,5'ine kadar çıkabiliyor.
- **Makine Yönetmeliği (EU) 2023/1230:** 20 Ocak 2027'de yürürlüğe giriyor ve makinelerin kontrol sistemlerinde siber güvenlik şartı getiriyor.
- Türkiye'nin en büyük ihracat pazarı AB. Beyaz eşya, elektronik, otomotiv yan sanayi ve makine sektörlerindeki binlerce KOBİ, bu gerekliliklerle **bir sonraki 1–2 yıl içinde** muhatap olacak.

**Konumlanma:** "Test laboratuvarı değilim. Ürününüzü teste ve AB pazarına **hazırlayan**, gerekli düzeltmeleri firmware'de **bizzat yapan** mühendisim."
Laboratuvarlar sadece "geçti/kaldı" der. Ürünü düzelten mühendis ise çoğu zaman yoktur. Senin boşluğun bu. Laboratuvarlar rakibin değil, ileride sana müşteri yönlendirecek ortağın olur.

---

## 2. Gerçekçi beklenti

- Hızlı zengin olma planı değil. Tam zamanlı işin varken **ilk ücretli iş 6–9. ay civarında** gelir. **Maaşın yerini tutacak gelir** ise gerçekçi olarak 18–24. ayda oluşur.
- Haftalık hedef: **10–12 saat.** Hafta içi her gün 1 saat, hafta sonu toplam 5–7 saat. Bundan azı yavaş ama yine de ilerler. Süreklilik, yoğunluktan daha önemli.
- Başlangıç bütçesi yaklaşık **3–8 bin TL.** Kartlar, debugger, mantık analizörü ve USB‑UART dönüştürücü için. Liste aşağıda.
- İşten ayrılma kuralı: Serbest çalışma gelirin **art arda 3–6 ay boyunca maaşına eşit** olmadan istifa etme.

---

## 3. Aşamalar

### Aşama 0 – Kurulum (Hafta 1–2)
- [ ] Donanımı al: **STM32 Nucleo** (ör. Nucleo‑L476 / U5) + **ESP32‑S3 DevKit** + ucuz bir mantık analizörü (8 kanal) + USB‑UART adaptörü. İkinci aşamadan sonra **Raspberry Pi** eklenebilir.
- [ ] Araçlar: VS Code, GCC ARM, ESP‑IDF, Zephyr SDK, Git ve GitHub, Ghidra, binwalk.
- [ ] Bu repoda Claude Code subagent'ları hazır (`.claude/agents/`): `embedded-systems`, `iot-engineer`, `cpp-pro`, `rust-engineer`, `security-engineer`, `penetration-tester`, `compliance-auditor`. Hepsi senin kişisel öğretmenin ve kod inceleyicin olarak kullanılacak.

### Aşama 1 – Gömülü temeller (Ay 1–3)
Amaç: Bir mikrodenetleyiciyi sıfırdan, register seviyesinde anlamak.
- [ ] C'yi gerçekten derin öğren: pointer'lar, bellek düzeni, `volatile`, linker script, startup kodu.
- [ ] Bare‑metal STM32 projeleri: GPIO, UART, Timer, interrupt ve DMA. Önce HAL kullanmadan, sonra HAL ile.
- [ ] RTOS: **Zephyr**. AB tarafında yükselen RTOS bu ve güvenlik özellikleri güçlü. Ayrıca FreeRTOS temelleri.
- [ ] Hata ayıklama: GDB, OpenOCD, mantık analizörüyle UART/SPI/I2C trafiğini okumak.
- **Çıktı:** GitHub'da 3 temiz proje. Bunlardan biri, sensörden veri okuyup ESP32 üzerinden MQTT/TLS ile buluta gönderen bir mini cihaz olsun (aşağıda "Demo Cihaz" olarak geçiyor).
- Kaynak: *Making Embedded Systems* (Elecia White) ve Zephyr resmi dokümantasyonu.

### Aşama 2 – Gömülü güvenlik (Ay 4–6)
Amaç: Bir cihaza hem saldırmayı hem de onu korumayı öğrenmek.
- [ ] **Savunma tarafı:** Secure boot (MCUboot ve ESP32 Secure Boot v2), flash şifreleme, imzalı OTA güncelleme, anahtar saklama (TrustZone‑M, eFuse), TLS/mTLS, güvenli debug kilidi (RDP/JTAG kapatma).
- [ ] **Saldırı tarafı (kendi cihazlarında):** UART/JTAG'dan firmware çekmek, binwalk ve Ghidra ile analiz, gömülü parola/anahtar bulmak, ucuz IoT cihazlar üzerinde pratik.
- [ ] **Yazılım tedarik zinciri:** SBOM oluşturmak (CycloneDX/SPDX), bağımlılıklardaki CVE'leri taramak, zafiyet bildirim süreci (CVD) yazmak.
- **Çıktı:** Demo Cihaz'ın önce "güvensiz", sonra "sertleştirilmiş" sürümü. Önce/sonra karşılaştırmalı bir teknik yazı.
- Kaynak: *The Hardware Hacking Handbook* (Colin O'Flynn ve Jasper van Woudenberg).

### Aşama 3 – Standartlar ve uzmanlaşma (Ay 6–9)
Amaç: Teknik bilgiyi "müşterinin satın aldığı dile" çevirmek.
- [ ] **ETSI EN 303 645** oku. Tüketici IoT güvenliği için temel standart, kısa ve anlaşılır.
- [ ] **EN 18031‑1/2/3** (RED): gereklilikleri tek tek Demo Cihaz'a uygula.
- [ ] **CRA, Ek I** (temel siber güvenlik gereklilikleri) ve **Ek VII** (teknik dosya): Demo Cihaz için eksiksiz bir örnek teknik dosya hazırla.
- [ ] **IEC 62443‑4‑1 / 4‑2:** Endüstriyel ürünler için. Sonraki genişleme alanın olacak.
- **Çıktı:** "Demo Cihaz CRA Teknik Dosyası". Bu dosya senin **portföyün ve satış aracın** olacak.

### Aşama 4 – Görünürlük ve ilk müşteriler (Ay 7–12, Aşama 3'le paralel)
- [ ] **Türkçe içerik üret.** Bu alandaki asıl boşluk bu. LinkedIn'de haftada 1 kısa yazı, ayda 1 uzun blog yazısı. Örnek konular:
  "CRA nedir, Türk üreticiyi nasıl etkiler?", "EN 18031: Wi‑Fi'lı ürününüz AB'de satılabilir mi?",
  "SBOM nedir, neden 2027'de zorunlu?", "Bir IoT cihazının firmware'ini 20 dakikada nasıl çektim?"
- [ ] **Açık kaynak araç:** ESP‑IDF ve Zephyr projeleri için otomatik SBOM ve CRA ön kontrol aracı (CLI). Hem güven kazandırır hem ileride ürüne dönüşebilir.
- [ ] **İlk 3 müşteri:** Organize Sanayi Bölgelerindeki elektronik/IoT KOBİ'lerine, OSD'lere, İSO/İTO/ASO etkinliklerine ve ihracatçı birliklerine (özellikle elektrik‑elektronik) ulaş. Ücretsiz veya düşük ücretli **"Ön Uyum Değerlendirmesi"** teklif et. Karşılığında referans ve vaka çalışması iste.
- [ ] Laboratuvar ve belgelendirme kuruluşlarıyla tanış. Onlar test eder, sen düzeltirsin; birbirinize müşteri yönlendirirsiniz.

### Aşama 5 – Ücretli hizmet ve şirket (Ay 9–18)
Paket hizmetler (fiyatlar yaklaşık ve başlangıç seviyesi, piyasaya göre ayarlanacak):
1. **Uyum Açığı Analizi (Gap Analysis):** 1–2 hafta. Ürün EN 18031 veya CRA'ya göre incelenir ve eksiklik raporu verilir.
2. **Firmware Güvenlik Denetimi:** Firmware analizi, debug portu kontrolü, anahtar yönetimi ve güncelleme mekanizması incelemesi.
3. **Düzeltme / Uygulama (Remediation):** Secure boot, imzalı OTA, SBOM hattı ve zafiyet süreci kurulumu. En çok kazandıran kalem bu, çünkü bunu yapabilen kişi az.
4. **Teknik Dosya Hazırlama:** CRA Ek VII'ye uygun dokümantasyon.
5. **Aylık Abonelik:** SBOM takibi, yeni CVE izleme ve raporlama. CRA ürün ömrü boyunca destek istediği için düzenli gelir sağlar.

- [ ] İlk ücretli işten önce **şahıs şirketi** kur. Genç girişimci vergi istisnası koşullarına bak (29 yaş altı, ilk şirket; güncel şartları bir mali müşavirle teyit et).
- [ ] Destekler: **KOSGEB** girişimci desteği ve **TÜBİTAK 1512 BiGG.** Açık kaynak CRA aracı, BiGG başvurusu için iyi bir aday.
- [ ] Yurt dışına aç: Almanya, Hollanda ve Polonya'daki küçük üreticiler için uzaktan hizmet. İngilizce LinkedIn içeriği ve Upwork/Malt. Euro geliri.

### Aşama 6 – Bağımsızlık ve ölçek (Ay 18+)
- Maaş seviyesinde ve düzenli gelire ulaşınca işten ayrıl.
- 2027 Aralık son tarihi yaklaştıkça talep zirve yapacak. Bu dönemde fiyat artır ve 1–2 junior mühendis al.
- Uzun vadeli seçenekler: **IEC 62443 / OT güvenliği** (fabrikalar), **otomotiv siber güvenliği** (UN R155 / ISO 21434), aboneliği SaaS'a çevirmek.
- Sertifika (isteğe bağlı, gelir geldikten sonra): ISA/IEC 62443 Cybersecurity Fundamentals Specialist, ardından ilgili uzmanlık sertifikaları.

---

## 4. Haftalık ritim (tam zamanlı çalışırken)

| Gün | Süre | İş |
|---|---|---|
| Pzt–Cum | 45–60 dk | Okuma + küçük kodlama görevi (tek bir konu) |
| Cumartesi | 3–4 saat | Donanım üzerinde derin çalışma (proje) |
| Pazar | 2–3 saat | Haftanın özeti: GitHub'a yükle + kısa yazı/not |

Her pazar şunu yap: Bu repodaki `PROGRESS.md` dosyasına haftanın notlarını yaz. Claude ile birlikte bir sonraki haftanın görevlerini belirleyelim.

---

## 5. Riskler ve önlemler

| Risk | Önlem |
|---|---|
| Vakit yetmiyor, motivasyon düşüyor | Küçük ama hiç kopmayan haftalık hedefler koy. Her ay elle tutulur bir çıktı üret: proje ya da yazı. |
| Regülasyon takvimi değişir veya ertelenir | Temel beceri (gömülü güvenlik) regülasyondan bağımsız olarak değerli. Gerekirse savunma, otomotiv ve beyaz eşya şirketlerinde yüksek maaşlı iş seçeneği her zaman açık kalır. |
| Büyük danışmanlık firmaları girer | Onlar doküman üretir, sen firmware'i düzeltirsin. KOBİ'ler için fiyat ve hız avantajın var. |
| Müşteri bulamamak | İçerik + açık kaynak araç + laboratuvar ortaklıkları. İlk referansları ücretsiz veya düşük ücretli işlerle edin. |

---

## 6. Bu repo nasıl kullanılacak

```
PLAN.md            ← bu dosya
PROGRESS.md        ← haftalık ilerleme günlüğü
.claude/agents/    ← awesome-claude-code-subagents'tan seçilmiş uzman ajanlar
curriculum/        ← aylık ders planları (ay-01.md hazır)
projects/          ← gömülü projeler (01-bare-metal-uart hazır; Demo Cihaz eklenecek)
content/           ← Türkçe blog/LinkedIn yazı taslakları (eklenecek)
tools/             ← açık kaynak SBOM / CRA ön kontrol aracı (eklenecek)
```
