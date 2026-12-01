# ESP32 OLED Anahtarlık

ESP32-C3 SuperMini ve 0.96" OLED ekranla yaptığım, pille çalışan küçük bir anahtarlık. İçinde animasyonlar ve tek düğmeyle oynanan mini oyunlar var. Sevgilime hediye olarak yaptım, ilk lehim projem.

## Neler yapıyor?

Açılınca "Selam! Ne haber?" yazan kısa bir açılış animasyonu oynuyor. Sonra düğmeyle şu ekranlar arasında geziliyor:

1. **Kalp** - atan bir kalp
2. **Minik karakter** - etrafa bakıyor, göz kırpıyor, öpücük atıyor, bir dakika sonra uyuyor (z z z)
3. **Araba** - yolda giden bir araba animasyonu
4. **Zıplayan karakter** - engellerden zıplayarak kaçılan oyun
5. **Araba yarışı** - şerit değiştirerek diğer arabalardan kaçılan oyun
6. **Refleks oyunu** - kalp çıkınca hemen basılıyor, tepki süresi ms olarak gösteriliyor

Oyunlarda rekorlar tutuluyor.

## Düğme

Tek bir düğme var:

| Basış | Ne yapar |
|---|---|
| Kısa basış | Sonraki ekran (oyunlarda zıplama, şerit değiştirme vs.) |
| 1 sn basılı tutma | Oyundan çıkıp sonraki ekrana geçer |
| 3 sn basılı tutma | Uyku modu, tekrar basınca uyanır |

## Malzemeler

- ESP32-C3 SuperMini
- 0.96" SSD1306 OLED ekran (I2C, 128x64)
- TP4056 Type-C şarj modülü (korumalı)
- 3.7V 400mAh LiPo pil
- Basmalı düğme (tact switch)
- Pertinaks, kablo, lehim

## Bağlantılar

| Parça | ESP32-C3 |
|---|---|
| OLED VCC | 3.3V |
| OLED GND | GND |
| OLED SCL | GPIO 9 |
| OLED SDA | GPIO 8 |
| Düğme (bir bacak) | GPIO 4 |
| Düğme (çapraz bacak) | GND |
| TP4056 OUT+ | 5V |
| TP4056 OUT- | GND |

Pil TP4056'nın B+ ve B- pedlerine bağlı.

## Kurulum

1. Arduino IDE'ye ESP32 kart paketini kur.
2. Library Manager'dan **Adafruit SSD1306** ve **Adafruit GFX** kütüphanelerini kur.
3. Kart olarak **ESP32C3 Dev Module** seç, **USB CDC On Boot** ayarını **Enabled** yap.
4. `anahtarlik/anahtarlik.ino` dosyasını aç ve yükle.

**Dikkat:** Pil bağlıyken ESP32'nin USB girişine kablo takmayın. Kod yüklerken pilin + kablosunu ayırın. Şarj için sadece TP4056'nın girişi kullanılmalı.

## Fotoğraflar
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/982b24e9-da1e-41b3-8893-7662baaf2237" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/29fcf13a-5402-4004-b13d-1a46f6ab3703" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/879a81b3-01c6-4779-8c3b-db75d4b525dd" />
<img width="1536" height="2048" alt="image" src="https://github.com/user-attachments/assets/6d88a47f-40ca-495e-80f1-f1a2037ff0f8" />
<img width="2048" height="1536" alt="image" src="https://github.com/user-attachments/assets/e7d0bc9f-4fbf-4ab4-92bd-28246c00c176" />


