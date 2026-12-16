# Malzeme Isıl Deney Simülasyonu (C)

Bursa Teknik Üniversitesi Bilgisayar Mühendisliği **Algoritmalar ve Programlama** dersi 2026-2027 Güz Dönemi proje ödevidir.

Bu proje, bir malzeme mühendisinin laboratuvarda sekiz farklı malzeme üzerinde dokuz farklı ısıl deneyi konsol üzerinden yürütmesini simüle eden, yalnızca standart C dili ile geliştirilmiş metin tabanlı bir uygulamadır.

---

## Öğrenci Bilgileri

| Bilgi | Detay |
|---|---|
| **Ad Soyad** | Battal Üstündağ |
| **Öğrenci Numarası** | 25360859003 |
| **Üniversite / Bölüm** | Bursa Teknik Üniversitesi — Bilgisayar Mühendisliği |
| **Ders** | Algoritmalar ve Programlama |

---

## Simülasyondaki Deneyler

Program açıldığında mühendisin adı soyadı ve laboratuvar sicil numarası alınır; tüm deney çıktıları bu bilgilerle düzenli bir **Deney Tutanağı** biçiminde sunulur. Her deneyde 8 malzemenin sonuçları alt alta yazdırılır, en yüksek ve en düşük sonucu veren malzeme belirtilir ve fiziksel yorum eklenir.

| No | Deney | Girdiler | Formül | Çıktı Birimi | Özel Kural |
|---|---|---|---|---|---|
| 1 | Isı Miktarı | `m`, `dT` | $Q = m \cdot c \cdot \Delta T$ | `J` | $\Delta T < 0$: *"Cisim isi verdi."* |
| 2 | Sıcaklık Değişimi | `Q`, `m` | $\Delta T = \frac{Q}{m \cdot c}$ | `C` | `m = 0` ise yeniden istenir |
| 3 | Kütle Ölçümü | `V` | $m = \rho \cdot V$ | `kg` | — |
| 4 | Isı Sığası | `V` | $m = \rho \cdot V,\; C = m \cdot c$ | `J/K` | `rho` ve `c` dizileri birlikte kullanılır |
| 5 | Boyca Uzama | `L0`, `dT` | $\Delta L = L_0 \cdot \alpha \cdot \Delta T,\; L = L_0 + \Delta L$ | `mm`, `m` | `dL` 2 basamak (diziye yazılır), `L` 6 basamak |
| 6 | Hacimce Genleşme | `V0`, `dT` | $\Delta V = V_0 \cdot (3\alpha) \cdot \Delta T$ | `cm^3` | Hacimce katsayı $3\alpha$, $1\text{ m}^3 = 10^6\text{ cm}^3$ |
| 7 | Isı İletimi | `A`, `d`, `T1`, `T2` | $P = \frac{k \cdot A \cdot (T_1 - T_2)}{d}$ | `W` | `d = 0` ise yeniden istenir |
| 8 | Isıtıcı Süresi | `m`, `dT`, `P` | $t = \frac{m \cdot c \cdot \Delta T}{P}$ | `s`, `dk : sn` | `P = 0` veya `dT < 0` ise yeniden istenir; taşma kontrolü yapılır |
| 9 | Isıl Denge (Kalorimetre) | `m1`, `T1`, `m2`, `T2` | $T_{\text{son}} = \frac{m_1 c T_1 + m_2 c_{\text{su}} T_2}{m_1 c + m_2 c_{\text{su}}}$ | `C` | `m1 = m2 = 0` ise yeniden istenir; ısı alışverişi yönü yorumlanır |

---

## Malzeme Verileri

Tüm dizilerde 0. indis `Aluminyum`, 7. indis `Cam` olacak şekilde paralel diziler kullanılır (`struct` kullanılmamıştır). Suyun özgül ısısı `#define C_SU 4186.0` sabiti ile tanımlıdır.

| İndis | Malzeme | Özgül Isı `c` (J/kg·K) | Özkütle `rho` (kg/m³) | Boyca Uzama `alfa` (1/K) | Isı İletkenliği `k` (W/m·K) |
|---|---|---|---|---|---|
| 0 | Aluminyum | 900 | 2700 | $23 \times 10^{-6}$ | 237 |
| 1 | Bakir | 385 | 8960 | $17 \times 10^{-6}$ | 401 |
| 2 | Demir | 450 | 7870 | $12 \times 10^{-6}$ | 80 |
| 3 | Gumus | 235 | 10490 | $19 \times 10^{-6}$ | 429 |
| 4 | Altin | 129 | 19300 | $14 \times 10^{-6}$ | 318 |
| 5 | Kursun | 128 | 11340 | $29 \times 10^{-6}$ | 35 |
| 6 | Titanyum | 523 | 4510 | $8.6 \times 10^{-6}$ | 22 |
| 7 | Cam | 840 | 2500 | $9 \times 10^{-6}$ | 1.0 |

---

## Teknik Özellikler

- **Yalnızca Standart C:** Sadece `<stdio.h>`, `<stdlib.h>`, `<math.h>` ve `<ctype.h>` kütüphaneleri kullanılır; hiçbir grafik veya işletim sistemine özgü kütüphane içermez.
- **Paralel Diziler ve Pointer Kullanımı:** `struct` kullanılmadan paralel diziler tutulur. Malzeme dizileri ve kullanıcı girdileri deney fonksiyonlarına pointer olarak gönderilir; tüm dizi erişimleri köşeli parantez (`c[i]`) yerine pointer aritmetiği (`*(c + i)`) ile yapılır.
- **Dinamik Bellek Yönetimi:** Her deney fonksiyonunda 8 elemanlı sonuç dizisi `malloc` ile ayrılır, `NULL` kontrolü yapılır ve işlem sonunda `free` ile serbest bırakılır.
- **Ortak En Büyük / En Küçük Fonksiyonu:** Tüm deneyler işaretli karşılaştırma yapan ve eşitlikte küçük indisi koruyan ortak `enBuyukEnKucuk` fonksiyonunu kullanır.
- **Girdi Doğrulama ve Hata Yönetimi:**
  - Kütle, uzunluk, alan, hacim, kalınlık ve güç için negatif değerler `if` veya `abs`/`fabs` kullanılmadan yalnızca ternary operatör (`?:`) ile mutlak değere çevrilir.
  - Sıfıra bölme, menü dışı seçim, hatalı karakter girişi (örn. `1.5`, `1abc`), giriş akışının kapanması (`EOF`) ve Deney 8'de süre taşması (`isfinite`) durumları güvenli biçimde yönetilir.
  - Menüde `0` seçildiğinde oturum boyunca yapılan deney sayısını gösteren **Oturum Özeti** yazdırılarak program sonlandırılır.

---

## Derleme ve Çalıştırma

### Windows (MinGW / MSYS2 GCC)
```bash
gcc -Wall -Wextra main.c -lm -o main.exe
.\main.exe
```

### Linux / macOS
```bash
gcc -Wall -Wextra main.c -lm -o main
./main
```

---

## Örnek Çıktı

```text
========== DENEY TUTANAGI ==========
Muhendis : Battal Ustundag
Sicil No : 25360859003
Deney 1  : Isi Miktari (m = 1.00 kg, dT = 10.00 C)
------------------------------------
Aluminyum : Q = 9000.00 J
Bakir     : Q = 3850.00 J
Demir     : Q = 4500.00 J
Gumus     : Q = 2350.00 J
Altin     : Q = 1290.00 J
Kursun    : Q = 1280.00 J
Titanyum  : Q = 5230.00 J
Cam       : Q = 8400.00 J
------------------------------------
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
Yorum     : Cisim isi aldi.
```

---

## Dosya Yapısı

```text
.
├── main.c       # Programın tüm kaynak kodu
└── README.md    # Proje tanıtım ve kullanım kılavuzu
```
