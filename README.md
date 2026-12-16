# Malzeme Isıl Deney Simülasyonu

> **8 malzeme · 9 deney · C ile konsol simülasyonu**

**Battal Üstündağ** · `25360859003`  
Bursa Teknik Üniversitesi · Bilgisayar Mühendisliği  
Algoritmalar ve Programlama · 2026–2027 Güz Dönemi

Menüden bir deney seç, ölçüm değerlerini gir ve malzemeleri aynı koşullarda karşılaştır. Program her deneyin sonuçlarını, en yüksek ve en düşük değeri ve kısa bir fiziksel yorumu ekrana yazdırır.

## Deneyler

1. Isı miktarı
2. Sıcaklık değişimi
3. Kütle ölçümü
4. Isı sığası
5. Boyca uzama
6. Hacimce genleşme
7. Isı iletimi
8. Isıtıcı süresi
9. Isıl denge

## Derleme ve çalıştırma

**Windows · PowerShell ve GCC**

```powershell
gcc -Wall -Wextra main.c -lm -o main.exe
.\main.exe
```

**Linux ve macOS**

```bash
gcc -Wall -Wextra main.c -lm -o main
./main
```

Program açıldığında mühendis adını ve laboratuvar sicil numarasını gir. Menüden bir deney seç veya çıkmak için `0` yaz.

## Konsoldan bir örnek

Isı miktarı deneyinde `m = 1 kg` ve `ΔT = 10 °C` için tutanağın sonu şöyle görünür.

```text
En yuksek : Aluminyum (9000.00 J)
En dusuk  : Kursun (1280.00 J)
Yorum     : Cisim isi aldi.
```
