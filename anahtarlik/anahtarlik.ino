#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "driver/gpio.h"

Adafruit_SSD1306 ekran(128, 64, &Wire, -1);

#define BUTON 4
#define BEYAZ SSD1306_WHITE
#define SIYAH SSD1306_BLACK

// ekran numaralari
#define KALP 0
#define KARAKTER 1
#define ARABA 2
#define ZIPLAMA 3
#define YARIS 4
#define REFLEKS 5
#define EKRAN_SAYISI 6

int ekranNo = KALP;
unsigned long sonKare = 0;

// oyun rekorlari
int zipRekor = 0;
int yarisRekor = 0;
int refleksRekor = 9999;

// dugme
bool basili = false;
unsigned long basmaZamani = 0;


// ================= YARDIMCI FONKSIYONLAR =================

// iki daire + bir ucgen = kalp
void kalp(int x, int y, int r) {
  ekran.fillCircle(x - r, y, r, BEYAZ);
  ekran.fillCircle(x + r, y, r, BEYAZ);
  ekran.fillTriangle(x - 2 * r, y + r / 3,
                     x + 2 * r, y + r / 3,
                     x, y + 2 * r + r / 2, BEYAZ);
}

// yaziyi yatayda ortalar (her harf 6 piksel)
void ortala(String yazi, int boyut, int y) {
  ekran.setTextSize(boyut);
  int x = (128 - (int)yazi.length() * 6 * boyut) / 2;
  if (x < 0) x = 0;
  ekran.setCursor(x, y);
  ekran.print(yazi);
}

// oyunlardaki yazi kutusu
void kutu() {
  ekran.fillRect(8, 14, 112, 36, SIYAH);
  ekran.drawRect(8, 14, 112, 36, BEYAZ);
}

// beklerken dugmeye basilirsa true doner
bool bekle(int ms) {
  unsigned long b = millis();
  while (millis() - b < (unsigned long)ms) {
    if (digitalRead(BUTON) == LOW) return true;
    delay(5);
  }
  return false;
}

void birakBekle() {
  while (digitalRead(BUTON) == LOW) delay(10);
  delay(30);
}


// ================= ACILIS =================

void acilis() {
  // kalp buyuyerek gelsin
  for (int r = 1; r <= 12; r++) {
    ekran.clearDisplay();
    kalp(64, 22, r);
    ekran.display();
    if (bekle(25)) { birakBekle(); return; }
  }
  if (bekle(500)) { birakBekle(); return; }

  // yazilar harf harf yazilsin
  String y1 = "Selam!";
  String y2 = "Ne haber?";
  ekran.setTextSize(2);

  for (int i = 1; i <= (int)y1.length(); i++) {
    ekran.clearDisplay();
    ekran.setCursor(28, 14);
    ekran.print(y1.substring(0, i));
    ekran.display();
    if (bekle(90)) { birakBekle(); return; }
  }

  for (int i = 1; i <= (int)y2.length(); i++) {
    ekran.clearDisplay();
    ekran.setCursor(28, 14);
    ekran.print(y1);
    ekran.setCursor(10, 38);
    ekran.print(y2.substring(0, i));
    ekran.display();
    if (bekle(90)) { birakBekle(); return; }
  }

  if (bekle(1500)) birakBekle();
}


// ================= 1. EKRAN: KALP =================

int kalpBoyut[] = {13, 10, 13, 10};
int kalpSure[] = {120, 150, 120, 700};
int kalpAdim = 0;
unsigned long kalpZaman = 0;

void kalpEkrani() {
  if (millis() - kalpZaman > (unsigned long)kalpSure[kalpAdim]) {
    kalpAdim = (kalpAdim + 1) % 4;
    kalpZaman = millis();
  }
  ekran.clearDisplay();
  kalp(64, 24, kalpBoyut[kalpAdim]);
  ekran.display();
}


// ================= 2. EKRAN: KARAKTER =================

int kDurum = 0; // 0 bakiniyor, 1 opucuk, 2 uyuyor
unsigned long kDurumZaman = 0;
unsigned long uyanikZaman = 0;
float gozX = 0, gozY = 0;
int hedefX = 0, hedefY = 0;
unsigned long bakisZaman = 0;
unsigned long kirpZaman = 0;
int kirpAralik = 3000;
bool kirpiyor = false;
unsigned long kalpCikis = 0;

// opucuk kalpleri
float kx[4], ky[4];
bool kVar[4];

void karakterSifirla() {
  kDurum = 0;
  kDurumZaman = millis();
  uyanikZaman = millis();
  gozX = 0; gozY = 0;
  hedefX = 0; hedefY = 0;
  for (int i = 0; i < 4; i++) kVar[i] = false;
}

void yeniKalp() {
  for (int i = 0; i < 4; i++) {
    if (!kVar[i]) {
      kVar[i] = true;
      kx[i] = 98 + random(0, 10);
      ky[i] = 46;
      return;
    }
  }
}

// uyurken yukari suzulen z harfleri
void zCiz(unsigned long gecen) {
  for (int i = 0; i < 3; i++) {
    int t = (gecen / 60 + i * 15) % 45;
    ekran.setTextSize(t > 30 ? 2 : 1);
    ekran.setCursor(98 + t / 2, 34 - t * 2 / 3);
    ekran.print("z");
  }
}

void karakterEkrani() {
  unsigned long simdi = millis();

  if (kDurum == 0) {
    // ara sira baska yere bak
    if (simdi - bakisZaman > 1200) {
      int yerler[5][2] = {{0, 0}, {-8, 0}, {8, 0}, {-6, -4}, {6, 3}};
      int s = random(5);
      hedefX = yerler[s][0];
      hedefY = yerler[s][1];
      bakisZaman = simdi;
    }
    // 8 saniyede bir opucuk at
    if (simdi - kDurumZaman > 8000) {
      kDurum = 1;
      kDurumZaman = simdi;
      hedefX = 6;
      hedefY = 0;
    }
    // 1 dakika olunca uyu
    if (simdi - uyanikZaman > 60000) {
      kDurum = 2;
      kDurumZaman = simdi;
    }
  } else if (kDurum == 1) {
    if (simdi - kalpCikis > 400) {
      yeniKalp();
      kalpCikis = simdi;
    }
    if (simdi - kDurumZaman > 2500) {
      kDurum = 0;
      kDurumZaman = simdi;
    }
  } else {
    // 10 saniye uyuduktan sonra uyan
    if (simdi - kDurumZaman > 10000) {
      kDurum = 0;
      kDurumZaman = simdi;
      uyanikZaman = simdi;
    }
  }

  // gozler hedefe yavasca kaysin
  gozX += (hedefX - gozX) * 0.3;
  gozY += (hedefY - gozY) * 0.3;

  // goz kirpma
  if (!kirpiyor && simdi - kirpZaman > (unsigned long)kirpAralik) {
    kirpiyor = true;
    kirpZaman = simdi;
  }
  if (kirpiyor && simdi - kirpZaman > 150) {
    kirpiyor = false;
    kirpZaman = simdi;
    kirpAralik = random(2000, 5000);
  }

  // kalpler yukari suzulsun
  for (int i = 0; i < 4; i++) {
    if (kVar[i]) {
      ky[i] -= 1.2;
      kx[i] += 0.4;
      if (ky[i] < -6) kVar[i] = false;
    }
  }

  ekran.clearDisplay();
  int ex = (int)gozX;
  int ey = (int)gozY;

  if (kDurum == 2) {
    // kapali gozler ve uyuyan agiz
    ekran.fillRect(34, 26, 18, 3, BEYAZ);
    ekran.fillRect(76, 26, 18, 3, BEYAZ);
    ekran.drawFastHLine(60, 48, 8, BEYAZ);
    zCiz(simdi - kDurumZaman);
  } else {
    int h = kirpiyor ? 3 : 22;
    int r = kirpiyor ? 1 : 5;
    int y = 14 + ey + (22 - h) / 2;
    ekran.fillRoundRect(34 + ex, y, 18, h, r, BEYAZ);

    if (kDurum == 1) {
      // opucukte sag goz kirpik, agiz buzuk
      ekran.fillRect(76 + ex, 24 + ey, 18, 3, BEYAZ);
      ekran.drawCircle(64 + ex / 2, 48, 3, BEYAZ);
    } else {
      ekran.fillRoundRect(76 + ex, y, 18, h, r, BEYAZ);
      ekran.drawCircleHelper(64 + ex / 2, 44, 7, 4 | 8, BEYAZ); // gulumseme
    }
  }

  for (int i = 0; i < 4; i++) {
    if (kVar[i]) kalp((int)kx[i], (int)ky[i], 2);
  }
  ekran.display();
}


// ================= 3. EKRAN: ARABA =================

float tekerAci = 0;
int yolKayma = 0;
int bulutKayma = 0;
int kareSay = 0;

void bulut(int x, int y) {
  ekran.fillCircle(x, y, 4, BEYAZ);
  ekran.fillCircle(x + 6, y - 2, 5, BEYAZ);
  ekran.fillCircle(x + 12, y, 4, BEYAZ);
}

void teker(int x, int y) {
  ekran.fillCircle(x, y, 6, SIYAH);
  ekran.drawCircle(x, y, 5, BEYAZ);
  int dx = cos(tekerAci) * 4;
  int dy = sin(tekerAci) * 4;
  ekran.drawLine(x - dx, y - dy, x + dx, y + dy, BEYAZ);
  ekran.drawLine(x + dy, y - dx, x - dy, y + dx, BEYAZ);
}

void arabaEkrani() {
  kareSay++;
  tekerAci += 0.4;
  yolKayma = (yolKayma + 4) % 16;
  if (kareSay % 2 == 0) bulutKayma++;
  int b = (kareSay / 3) % 2; // hafif sallanma

  ekran.clearDisplay();

  // bulutlar
  for (int i = 0; i < 2; i++) {
    int x = 140 - ((bulutKayma + i * 80) % 170);
    bulut(x, 10 + i * 6);
  }

  // yol
  ekran.drawFastHLine(0, 55, 128, BEYAZ);
  for (int x = -yolKayma; x < 128; x += 16) {
    ekran.drawFastHLine(x, 61, 8, BEYAZ);
  }

  // arkadaki hiz cizgileri
  for (int i = 0; i < 3; i++) {
    int x = 26 - ((kareSay * 4 + i * 7) % 20);
    ekran.drawFastHLine(x, 38 + i * 5, 6, BEYAZ);
  }

  // govde, tavan, camlar, far
  ekran.fillRoundRect(34, 38 + b, 60, 12, 3, BEYAZ);
  ekran.fillRoundRect(46, 28 + b, 32, 12, 4, BEYAZ);
  ekran.fillRect(50, 31 + b, 11, 7, SIYAH);
  ekran.fillRect(64, 31 + b, 11, 7, SIYAH);
  ekran.fillRect(94, 41 + b, 2, 4, BEYAZ);

  teker(48, 50);
  teker(80, 50);

  ekran.display();
}


// ================= 4. EKRAN: ZIPLAYAN KARAKTER =================

int zDurum = 0; // 0 hazir, 1 oynuyor, 2 bitti
float py = 44, vy = 0;
float ox[2];
int oh[2];
float zHiz = 2.5;
int zSkor = 0;
unsigned long zBitis = 0;

void zipSifirla() {
  zDurum = 0;
  py = 44; vy = 0;
  ox[0] = 140; ox[1] = 220;
  oh[0] = random(8, 15);
  oh[1] = random(8, 15);
  zHiz = 2.5;
  zSkor = 0;
}

void zipDugme() {
  if (zDurum == 0) {
    zDurum = 1;
    vy = -6.5;
  } else if (zDurum == 1) {
    if (py >= 44) vy = -6.5; // sadece yerdeyken zipla
  } else if (millis() - zBitis > 600) {
    zipSifirla();
    zDurum = 1;
  }
}

void zipEkrani() {
  if (zDurum == 1) {
    // yercekimi
    vy += 0.6;
    py += vy;
    if (py > 44) { py = 44; vy = 0; }

    for (int i = 0; i < 2; i++) {
      ox[i] -= zHiz;

      // engel gecildi, yenisini sagdan getir
      if (ox[i] < -6) {
        float yeni = ox[1 - i] + random(55, 100);
        if (yeni < 128) yeni = 128;
        ox[i] = yeni;
        oh[i] = random(8, 15);
        zSkor++;
        if (zHiz < 6) zHiz += 0.15;
      }

      // carpisma
      if (ox[i] < 23 && ox[i] + 6 > 15 && py + 9 > 54 - oh[i]) {
        zDurum = 2;
        zBitis = millis();
        if (zSkor > zipRekor) zipRekor = zSkor;
      }
    }
  }

  ekran.clearDisplay();
  ekran.drawFastHLine(0, 54, 128, BEYAZ);

  // minik karakter
  int y = (int)py;
  ekran.fillRoundRect(14, y, 10, 10, 3, BEYAZ);
  ekran.fillRect(16, y + 3, 2, 2, SIYAH);
  ekran.fillRect(20, y + 3, 2, 2, SIYAH);

  // engeller
  for (int i = 0; i < 2; i++) {
    ekran.fillRect((int)ox[i], 54 - oh[i], 6, oh[i], BEYAZ);
  }

  ekran.setTextSize(1);
  ekran.setCursor(104, 0);
  ekran.print(zSkor);

  if (zDurum == 0) {
    kutu();
    ortala("Ziplayan karakter", 1, 18);
    ortala("Basla: bas", 1, 29);
    ortala(String("Rekor: ") + zipRekor, 1, 40);
  } else if (zDurum == 2) {
    kutu();
    ortala("Oyun bitti!", 1, 18);
    ortala(String("Skor: ") + zSkor, 1, 29);
    ortala(String("Rekor: ") + zipRekor, 1, 40);
  }
  ekran.display();
}


// ================= 5. EKRAN: ARABA YARISI =================

int yDurum = 0; // 0 hazir, 1 oynuyor, 2 bitti
int serit = 1;
int seritY[3] = {11, 32, 53};
float dX[3];
int dSerit[3];
bool dVar[3];
float yHiz = 2;
float bosluk = 20;
float cizgiKayma = 0;
int ySkor = 0;
unsigned long yBitis = 0;

void yarisSifirla() {
  yDurum = 0;
  serit = 1;
  for (int i = 0; i < 3; i++) dVar[i] = false;
  yHiz = 2;
  bosluk = 20;
  ySkor = 0;
}

void yarisDugme() {
  if (yDurum == 0) {
    yDurum = 1;
  } else if (yDurum == 1) {
    serit = (serit + 1) % 3; // alt seride gec
  } else if (millis() - yBitis > 600) {
    yarisSifirla();
    yDurum = 1;
  }
}

void yarisEkrani() {
  if (yDurum == 1) {
    cizgiKayma += yHiz;
    if (cizgiKayma >= 12) cizgiKayma -= 12;

    // yeni araba gelsin
    bosluk -= yHiz;
    if (bosluk <= 0) {
      for (int i = 0; i < 3; i++) {
        if (!dVar[i]) {
          dVar[i] = true;
          dX[i] = 128;
          dSerit[i] = random(3);
          break;
        }
      }
      bosluk = random(35, 70);
    }

    for (int i = 0; i < 3; i++) {
      if (!dVar[i]) continue;
      dX[i] -= yHiz;

      if (dX[i] < -14) {
        dVar[i] = false;
        ySkor++;
        if (yHiz < 5) yHiz += 0.1;
        continue;
      }

      // carpisma
      if (dSerit[i] == serit && dX[i] < 24 && dX[i] + 14 > 8) {
        yDurum = 2;
        yBitis = millis();
        if (ySkor > yarisRekor) yarisRekor = ySkor;
      }
    }
  }

  ekran.clearDisplay();

  // serit cizgileri
  for (int x = -(int)cizgiKayma; x < 128; x += 12) {
    ekran.drawFastHLine(x, 21, 6, BEYAZ);
    ekran.drawFastHLine(x, 42, 6, BEYAZ);
  }

  // bizim araba
  int ay = seritY[serit] - 5;
  ekran.fillRoundRect(8, ay, 16, 10, 2, BEYAZ);
  ekran.fillRect(17, ay + 2, 4, 6, SIYAH);

  // diger arabalar
  for (int i = 0; i < 3; i++) {
    if (!dVar[i]) continue;
    int dy = seritY[dSerit[i]] - 5;
    ekran.drawRoundRect((int)dX[i], dy, 14, 10, 2, BEYAZ);
    ekran.drawFastVLine((int)dX[i] + 4, dy + 2, 6, BEYAZ);
  }

  if (yDurum == 0) {
    kutu();
    ortala("Araba yarisi", 1, 18);
    ortala("Basla: bas", 1, 29);
    ortala(String("Rekor: ") + yarisRekor, 1, 40);
  } else if (yDurum == 2) {
    kutu();
    ortala("Kaza yaptin!", 1, 18);
    ortala(String("Skor: ") + ySkor, 1, 29);
    ortala(String("Rekor: ") + yarisRekor, 1, 40);
  }
  ekran.display();
}


// ================= 6. EKRAN: REFLEKS =================

int rDurum = 0; // 0 giris, 1 bekle, 2 kalp cikti, 3 sonuc, 4 erken
unsigned long rHedef = 0, rGorunme = 0, rZaman = 0;
int rSonuc = 0;

void refleksSifirla() {
  rDurum = 0;
}

void refleksDugme() {
  if (rDurum == 0) {
    rDurum = 1;
    rHedef = millis() + random(1500, 4000);
  } else if (rDurum == 1) {
    rDurum = 4; // erken basti
    rZaman = millis();
  } else if (rDurum == 2) {
    rSonuc = basmaZamani - rGorunme;
    if (rSonuc < refleksRekor) refleksRekor = rSonuc;
    rDurum = 3;
    rZaman = millis();
  } else if (millis() - rZaman > 500) {
    rDurum = 1;
    rHedef = millis() + random(1500, 4000);
  }
}

void refleksEkrani() {
  ekran.clearDisplay();

  if (rDurum == 0) {
    ortala("Refleks oyunu", 1, 6);
    ortala("Kalp cikinca", 1, 22);
    ortala("hemen bas!", 1, 32);
    if (refleksRekor < 9999) {
      ortala(String("Rekor: ") + refleksRekor + " ms", 1, 50);
    }
  } else if (rDurum == 1) {
    ortala("Hazir ol...", 1, 28);
    if (millis() >= rHedef) {
      rDurum = 2;
      ekran.clearDisplay();
      kalp(64, 20, 12);
      ekran.display();
      rGorunme = millis(); // sure kalp gorununce baslar
      return;
    }
  } else if (rDurum == 2) {
    kalp(64, 20, 12);
  } else if (rDurum == 3) {
    ortala(String(rSonuc) + " ms", 2, 14);
    ortala(String("Rekor: ") + refleksRekor + " ms", 1, 40);
    ortala("Tekrar: bas", 1, 54);
  } else {
    ortala("Erken bastin!", 1, 22);
    ortala("Tekrar: bas", 1, 40);
  }
  ekran.display();
}


// ================= DUGME VE EKRAN GECISI =================

bool oyunMu() {
  return ekranNo == ZIPLAMA || ekranNo == YARIS || ekranNo == REFLEKS;
}

void oyunDugme() {
  if (ekranNo == ZIPLAMA) zipDugme();
  else if (ekranNo == YARIS) yarisDugme();
  else if (ekranNo == REFLEKS) refleksDugme();
}

void sonrakiEkran() {
  ekranNo = (ekranNo + 1) % EKRAN_SAYISI;
  karakterSifirla();
  zipSifirla();
  yarisSifirla();
  refleksSifirla();
}

void uyu() {
  ekran.clearDisplay();
  ortala("Gorusuruz", 2, 24);
  ekran.display();
  delay(1000);

  // ekrani kapat
  ekran.clearDisplay();
  ekran.display();
  ekran.ssd1306_command(SSD1306_DISPLAYOFF);

  // dugme birakilmadan uyursa hemen uyanir
  birakBekle();

  // dugmeye basilinca (LOW olunca) uyan
  gpio_wakeup_enable(GPIO_NUM_4, GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_light_sleep_start();

  // ---- buradan sonrasi uyaninca calisir ----
  gpio_wakeup_disable(GPIO_NUM_4);
  ekran.ssd1306_command(SSD1306_DISPLAYON);
  birakBekle();
  acilis();

  // her sey bastan baslasin
  ekranNo = KALP;
  karakterSifirla();
  zipSifirla();
  yarisSifirla();
  refleksSifirla();
  basili = false;
}

void dugmeKontrol() {
  bool simdi = (digitalRead(BUTON) == LOW);

  // yeni basildi
  if (simdi && !basili) {
    unsigned long t = millis();
    delay(20); // titresimi gec
    if (digitalRead(BUTON) != LOW) return;
    basili = true;
    basmaZamani = t;
    if (oyunMu()) oyunDugme();
  }

  // 3 saniye basili tutulursa uyu
  if (basili && simdi && millis() - basmaZamani > 3000) {
    uyu();
    return;
  }

  // birakildi
  if (basili && !simdi) {
    delay(20);
    basili = false;
    unsigned long sure = millis() - basmaZamani;
    // uzun basis her yerde, kisa basis oyun disinda ekran degistirir
    if (sure >= 1000 || !oyunMu()) {
      sonrakiEkran();
    }
  }
}


// ================= SETUP VE LOOP =================

void setup() {
  pinMode(BUTON, INPUT_PULLUP);
  Wire.begin(8, 9); // SDA, SCL
  ekran.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  ekran.setTextColor(BEYAZ);
  randomSeed(esp_random());

  // dugme birakilsin
  birakBekle();

  acilis();

  karakterSifirla();
  zipSifirla();
  yarisSifirla();
  refleksSifirla();
}

void loop() {
  dugmeKontrol();

  // ekrani her 30 ms de bir ciz
  if (millis() - sonKare < 30) return;
  sonKare = millis();

  if (ekranNo == KALP) kalpEkrani();
  else if (ekranNo == KARAKTER) karakterEkrani();
  else if (ekranNo == ARABA) arabaEkrani();
  else if (ekranNo == ZIPLAMA) zipEkrani();
  else if (ekranNo == YARIS) yarisEkrani();
  else if (ekranNo == REFLEKS) refleksEkrani();
}
