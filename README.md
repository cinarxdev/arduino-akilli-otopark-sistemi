# 🚗 Arduino Akıllı Otopark Sistemi

<p align="center">
  <img src="https://i.imgur.com/NFAIiG4.png" alt="Otopark Sistemi - Görsel 1" width="45%" />
  &nbsp;&nbsp;
  <img src="https://i.imgur.com/c4Su6fs.png" alt="Otopark Sistemi - Görsel 2" width="45%" />
</p>

> Fritzing çizimleri yukarıdaki gibidir. 

---

Arduino tabanlı **akıllı otopark bariyer sistemi**. Ultrasonik sensörler araç giriş-çıkışını algılar, servo motor bariyeri kontrol eder ve I2C Lehimli LCD ekranda doluluk oranını gösterir.

---

## 🧰 Malzemeler

| Bileşen | Adet |
|---------|:----:|
| Arduino Uno R3 | 1 |
| HC-SR04 Ultrasonik Sensör | 3 |
| SG90 Servo Motor | 1 |
| 16x2 I2C Lehimli LCD Ekran | 1 |
| Breadboard | 1 |
| Jumper Kablolar | Çok sayıda :) |

---

## 🔌 Devre Bağlantıları

### 🔋 Güç Dağıtımı

```id="guc"
Arduino 5V  → Breadboard +
Arduino GND → Breadboard -
```

### 📡 Ultrasonik Sensörler

> Her sensöre karışmaması için ID verdim.

<details open>
<summary><strong>Sensör 1</strong> — Bariyerden önce konumlandırılmalı</summary>

```id="s1"
VCC  → +
GND  → -
TRIG → D2
ECHO → D3
```
</details>

<details open>
<summary><strong>Sensör 2</strong> — Bariyer ile aynı hizadada olmalı. </summary>

```id="s2"
VCC  → +
GND  → -
TRIG → D4
ECHO → D5
```
</details>

<details open>
<summary><strong>Sensör 3</strong> — 2. sensörden sonra (araç çıkışı için)</summary>

```id="s3"
VCC  → +
GND  → -
TRIG → D6
ECHO → D7
```
</details>

### ⚙️ Servo Motor

> Bariyeri kartondan veya plastik bir malzemeden kendiniz yapabilirsiniz.

```id="servo"
Sinyal (Sarı)    → D9
VCC (Kırmızı)    → +
GND (Kahverengi) → -
```

### 🖥️ I2C LCD Ekran

```id="lcd"
VCC → +
GND → -
SDA → A4
SCL → A5
```

---

## ⚙️ Sistem Mantığı

<table>
<tr>
<td width="50%" valign="top">

### 🟢 Giriş

1. Sensör 1 aracı algılar
2. Bariyer açılır
3. Sensör 2 aracı algılar
4. Araç sayısı **+1** artar
5. Bariyer kapanır

</td>
<td width="50%" valign="top">

### 🔴 Çıkış

1. Sensör 3 aracı algılar
2. Bariyer açılır
3. Araç çıkış yapar
4. Araç sayısı **−1** azalır
5. Bariyer kapanır

</td>
</tr>
</table>

---

## 📊 LCD Ekran

> ⚠️ **20 / 20** fullendiğinde bariyer açılmayacaktır.

```id="lcdg"
X / 20
```

**Örnek:**

```id="lcdg2"
12 / 20
```

---

## 🛠️ Kurulum

**1.** Tüm bağlantıları yukarıdaki şemaya göre yapın. *(breadboard kullanmanız işinizi kolaylaştıracaktır.)*

**2.** Aşağıdaki kütüphaneleri Arduino IDE'nin **Library** kısmından yükleyin:

- `LiquidCrystal_I2C`
- `Servo`

**3.** Arduino kodunu **Arduino IDE** üzerinden yükleyin.

**4.** Sistemi çalıştırın.

**5.** Elinizi önce **1. sensöre** götürerek test edin, bariyer açılmalı. Ardından **2. sensöre** götürün, LCD ekranda sayı **+1** artmalı ve bariyer kapanmalı. Çalışmıyorsa bağlantı şemasını tekrar kontrol edin.