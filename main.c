#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define MALZEME_SAYISI 8
#define C_SU 4186.0

/* --- Yardimci Fonksiyonlar --- */

/* Negatif girilen pozitif olmasi gereken degerleri ternary operator (ergün hocamın favorisi) ile mutlak degere cevirir */
double mutlakDeger(double x) {
    printf("%s", (x < 0) ? "Uyari: Negatif deger girildi, mutlak degere cevrildi.\n" : "");
    return (x < 0) ? -x : x;
}

/* Satirin kalanini tuketir ve yalnizca bosluk olup olmadigini denetler. */
static int satirSonuGecerli(void) {
    int karakter;
    int gecerli = 1;
    while ((karakter = getchar()) != '\n' && karakter != EOF) {
        if (!isspace(karakter)) {
            gecerli = 0;
        }
    }
    return gecerli;
}

/* Kullanicidan ondalikli sayi okur */
double sayiOku(const char *mesaj) {
    while (1) {
        double deger;
        printf("%s", mesaj);
        int durum = scanf("%lf", &deger);
        if (durum == EOF) {
            exit(EXIT_SUCCESS);
        }
        if (satirSonuGecerli() && durum == 1 && isfinite(deger)) {
            return deger;
        }
        puts("Uyari: Lutfen gecerli bir sayi giriniz!");
    }
}

/* Menuden 0-9 arasi tam sayi secimi okur */
int menuSecimiOku(void) {
    while (1) {
        int karakter;
        printf("Seciminiz (0-9): ");
        do {
            karakter = getchar();
        } while (karakter != EOF && karakter != '\n' && isspace(karakter));
        if (karakter == EOF) {
            return 0;
        }
        if (karakter != '\n' && satirSonuGecerli() && karakter >= '0' && karakter <= '9') {
            return karakter - '0';
        }
        puts("Uyari: Menu disi secim! Lutfen 0 ile 9 arasinda tek rakam giriniz.");
    }
}

/* Her deneyin basinda tutanak basligini yazdirir */
void tutanakBaslikYazdir(const char *muhendisAd, const char *sicilNo) {
    printf("\n========== DENEY TUTANAGI ==========\n");
    printf("Muhendis : %s", muhendisAd);
    printf("Sicil No : %s", sicilNo);
}

/* Sonuc dizisinde en buyuk ve en kucuk degerin indislerini bulur */
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis) {
    *maxIndis = 0;
    *minIndis = 0;
    for (int i = 1; i < n; i++) {
        if (*(sonuclar + i) > *(sonuclar + *maxIndis)) {
            *maxIndis = i;
        }
        if (*(sonuclar + i) < *(sonuclar + *minIndis)) {
            *minIndis = i;
        }
    }
}

/* En yuksek ve en dusuk sonucu ekrana yazdirir */
void enBuyukEnKucukYazdir(const char **malzemeler, const double *sonuclar, const char *birim) {
    int maxIndis, minIndis;
    enBuyukEnKucuk(sonuclar, MALZEME_SAYISI, &maxIndis, &minIndis);

    printf("------------------------------------\n");
    printf("En yuksek : %s (%.2f %s)\n", *(malzemeler + maxIndis), *(sonuclar + maxIndis), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(malzemeler + minIndis), *(sonuclar + minIndis), birim);
}

/* --- Deney Fonksiyonlari --- */

/* 1. Isi Miktari Deneyi: Q = m * c * deltaT */
void deney1_IsiMiktari(const char *muhendisAd, const char *sicilNo,
                       const char **malzemeler, const double *c,
                       const double *m, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*m) * (*(c + i)) * (*deltaT);
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 1  : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *deltaT);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: Q = %.2f J\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "J");

    if (*deltaT < 0) {
        printf("Yorum     : Cisim isi verdi.\n");
    } else if (*deltaT > 0) {
        printf("Yorum     : Cisim isi aldi.\n");
    } else {
        printf("Yorum     : Sicaklik degisimi olmadigindan isi alisverisi olmadi.\n");
    }

    free(sonuclar);
}

/* 2. Sicaklik Degisimi Deneyi: deltaT = Q / (m * c) */
void deney2_SicaklikDegisimi(const char *muhendisAd, const char *sicilNo,
                             const char **malzemeler, const double *c,
                             const double *Q, const double *m) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*Q) / ((*m) * (*(c + i)));
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 2  : Sicaklik Degisimi (Q = %.2f J, m = %.2f kg)\n", *Q, *m);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: dT = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "C");

    if (*Q > 0) {
        printf("Yorum     : Cisim isi aldigi icin sicakligi artti. Ozgul isisi kucuk olan daha cok isindi.\n");
    } else if (*Q < 0) {
        printf("Yorum     : Cisim isi verdigi icin sicakligi azaldi.\n");
    } else {
        printf("Yorum     : Isi alisverisi olmadigindan sicaklik degismedi.\n");
    }

    free(sonuclar);
}

/* 3. Kutle Olcum Deneyi: m = rho * V */
void deney3_KutleOlcum(const char *muhendisAd, const char *sicilNo,
                       const char **malzemeler, const double *rho,
                       const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = (*(rho + i)) * (*V);
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 3  : Kutle Olcumu (V = %.2f m^3)\n", *V);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: m = %.2f kg\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "kg");
    printf("Yorum     : Ayni hacimde ozkutlesi buyuk olan malzeme daha agirdir.\n");

    free(sonuclar);
}

/* 4. Isi Sigasi Deneyi: m = rho * V, C = m * c */
void deney4_IsiSigasi(const char *muhendisAd, const char *sicilNo,
                      const char **malzemeler, const double *rho, const double *c,
                      const double *V) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double kutle = (*(rho + i)) * (*V);
        *(sonuclar + i) = kutle * (*(c + i));
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 4  : Isi Sigasi (V = %.2f m^3)\n", *V);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: C = %.2f J/K\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "J/K");
    printf("Yorum     : Isi sigasi yuksek olan malzemenin sicakligini 1 K artirmak icin daha fazla isi gerekir.\n");

    free(sonuclar);
}

/* 5. Boyca Uzama Deneyi: deltaL = L0 * alfa * deltaT, L = L0 + deltaL */
void deney5_BoycaUzama(const char *muhendisAd, const char *sicilNo,
                       const char **malzemeler, const double *alfa,
                       const double *L0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaL_m = (*L0) * (*(alfa + i)) * (*deltaT);
        *(sonuclar + i) = deltaL_m * 1000.0; /* mm cinsinden sonuc dizisine yazilir */
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 5  : Boyca Uzama (L0 = %.2f m, dT = %.2f C)\n", *L0, *deltaT);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sonBoy = (*L0) + (*(sonuclar + i) / 1000.0);
        printf("%-10s: dL = %.2f mm | L = %.6f m\n", *(malzemeler + i), *(sonuclar + i), sonBoy);
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "mm");

    if (*deltaT > 0) {
        printf("Yorum     : Sicaklik arttigi icin cubuklar boyca uzadi.\n");
    } else if (*deltaT < 0) {
        printf("Yorum     : Sicaklik azaldigi icin cubuklar boyca kisaldi (buzustu).\n");
    } else {
        printf("Yorum     : Sicaklik degismedigi icin boy degisimi olmadi.\n");
    }

    free(sonuclar);
}

/* 6. Hacimce Genlesme Deneyi: deltaV = V0 * (3 * alfa) * deltaT (cm^3) */
void deney6_HacimceGenlesme(const char *muhendisAd, const char *sicilNo,
                            const char **malzemeler, const double *alfa,
                            const double *V0, const double *deltaT) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double deltaV_m3 = (*V0) * (3.0 * (*(alfa + i))) * (*deltaT);
        *(sonuclar + i) = deltaV_m3 * 1000000.0; /* 1 m^3 = 10^6 cm^3 */
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 6  : Hacimce Genlesme (V0 = %.2f m^3, dT = %.2f C)\n", *V0, *deltaT);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: dV = %.2f cm^3\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "cm^3");

    if (*deltaT > 0) {
        printf("Yorum     : Sicaklik arttigi icin cisimler hacimce genlesti.\n");
    } else if (*deltaT < 0) {
        printf("Yorum     : Sicaklik azaldigi icin cisimler hacimce buzustu.\n");
    } else {
        printf("Yorum     : Sicaklik degismedigi icin hacim degisimi olmadi.\n");
    }

    free(sonuclar);
}

/* 7. Isi Iletimi Deneyi: P = k * A * (T1 - T2) / d */
void deney7_IsiIletimi(const char *muhendisAd, const char *sicilNo,
                       const char **malzemeler, const double *k,
                       const double *A, const double *d,
                       const double *T1, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        *(sonuclar + i) = ((*(k + i)) * (*A) * ((*T1) - (*T2))) / (*d);
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 7  : Isi Iletimi (A = %.2f m^2, d = %.2f m, T1 = %.2f C, T2 = %.2f C)\n",
           *A, *d, *T1, *T2);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: P = %.2f W\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "W");

    if (*T1 > *T2) {
        printf("Yorum     : Isi sicak taraftan (T1) soguk tarafa (T2) dogru iletildi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : T2 > T1 oldugundan isi ters yonde (T2'den T1'e) iletildi.\n");
    } else {
        printf("Yorum     : Sicaklik farki olmadigindan isi iletimi gerceklesmedi.\n");
    }

    free(sonuclar);
}

/* 8. Isitici Suresi Deneyi: t = (m * c * deltaT) / P */
int deney8_IsiticiSuresi(const char *muhendisAd, const char *sicilNo,
                          const char **malzemeler, const double *c,
                          const double *m, const double *deltaT, const double *P) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return 0;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sure = ((*m) * (*(c + i)) * (*deltaT)) / (*P);
        if (!isfinite(sure)) {
            puts("Uyari: Isitma suresi hesaplama araligini asti.");
            free(sonuclar);
            return 0;
        }
        *(sonuclar + i) = sure + 0.0;
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 8  : Isitici Suresi (m = %.2f kg, dT = %.2f C, P = %.2f W)\n",
           *m, *deltaT, *P);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double sure = *(sonuclar + i);
        double kalan = fmod(sure, 60.0);
        double dakika = (sure - kalan) / 60.0;
        double saniye = round(kalan * 100.0) / 100.0;
        double toplamSaniye = sure - kalan + saniye;
        if (saniye >= 60.0) {
            dakika += 1.0;
            saniye = 0.0;
        }
        printf("%-10s: t = %.2f s (%.0f dk : %05.2f sn)\n",
               *(malzemeler + i), toplamSaniye, dakika, saniye);
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "s");
    printf("Yorum     : Ayni isitici gucuyle ozgul isisi buyuk olan malzeme daha uzun surede isinir.\n");

    free(sonuclar);
    return 1;
}

/* 9. Isil Denge Deneyi */
void deney9_IsilDenge(const char *muhendisAd, const char *sicilNo,
                      const char **malzemeler, const double *c,
                      const double *m1, const double *T1,
                      const double *m2, const double *T2) {
    double *sonuclar = (double *)malloc(MALZEME_SAYISI * sizeof(double));
    if (sonuclar == NULL) {
        printf("Hata: Bellek ayrilamadi!\n");
        return;
    }

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        double pay = ((*m1) * (*(c + i)) * (*T1)) + ((*m2) * C_SU * (*T2));
        double payda = ((*m1) * (*(c + i))) + ((*m2) * C_SU);
        *(sonuclar + i) = pay / payda;
    }

    tutanakBaslikYazdir(muhendisAd, sicilNo);
    printf("Deney 9  : Isil Denge (m1 = %.2f kg, T1 = %.2f C, m2 = %.2f kg, T2 = %.2f C)\n",
           *m1, *T1, *m2, *T2);
    printf("------------------------------------\n");

    for (int i = 0; i < MALZEME_SAYISI; i++) {
        printf("%-10s: T_son = %.2f C\n", *(malzemeler + i), *(sonuclar + i));
    }

    enBuyukEnKucukYazdir(malzemeler, sonuclar, "C");

    if (*T1 > *T2) {
        printf("Yorum     : Malzeme isi verdi, su isi aldi.\n");
    } else if (*T1 < *T2) {
        printf("Yorum     : Su isi verdi, malzeme isi aldi.\n");
    } else {
        printf("Yorum     : Isi alisverisi olmadi.\n");
    }

    free(sonuclar);
}

/* --- Ana Program --- */

void menuYazdir(void) {
    printf("\n=========== DENEY MENUSU ===========\n");
    printf("1. Isi Miktari Deneyi\n");
    printf("2. Sicaklik Degisimi Deneyi\n");
    printf("3. Kutle Olcum Deneyi\n");
    printf("4. Isi Sigasi Deneyi\n");
    printf("5. Boyca Uzama Deneyi\n");
    printf("6. Hacimce Genlesme Deneyi\n");
    printf("7. Isi Iletimi Deneyi\n");
    printf("8. Isitici Suresi Deneyi\n");
    printf("9. Isil Denge (Kalorimetre) Deneyi\n");
    printf("0. Cikis\n");
    printf("====================================\n");
}

int main(void) {
    /* Bolum 2.0 Malzeme Verileri (struct kullanilmadan paralel diziler) */
    const char *malzemeler[MALZEME_SAYISI] = {
        "Aluminyum", "Bakir", "Demir", "Gumus",
        "Altin", "Kursun", "Titanyum", "Cam"
    };
    double c[MALZEME_SAYISI]    = {900.0, 385.0, 450.0, 235.0, 129.0, 128.0, 523.0, 840.0};
    double rho[MALZEME_SAYISI]  = {2700.0, 8960.0, 7870.0, 10490.0, 19300.0, 11340.0, 4510.0, 2500.0};
    double alfa[MALZEME_SAYISI] = {23e-6, 17e-6, 12e-6, 19e-6, 14e-6, 29e-6, 8.6e-6, 9e-6};
    double k[MALZEME_SAYISI]    = {237.0, 401.0, 80.0, 429.0, 318.0, 35.0, 22.0, 1.0};

    char muhendisAd[100];
    char sicilNo[50];
    int secim;
    int deneySayisi = 0;

    printf("========================================\n");
    printf("   MALZEME ISIL DENEY SIMULASYONU\n");
    printf("========================================\n");

    printf("Muhendisin Adi Soyadi      : ");
    if (fgets(muhendisAd, sizeof(muhendisAd), stdin) == NULL) {
        return 0;
    }

    printf("Laboratuvar Sicil Numarasi : ");
    if (fgets(sicilNo, sizeof(sicilNo), stdin) == NULL) {
        return 0;
    }

    while (1) {
        menuYazdir();
        secim = menuSecimiOku();

        if (secim == 0) {
            printf("\n========== OTURUM OZETI ==========\n");
            printf("Muhendis              : %s", muhendisAd);
            printf("Sicil No              : %s", sicilNo);
            printf("Yapilan Deney Sayisi  : %d\n", deneySayisi);
            printf("Simulasyon sonlandirildi. Iyi calismalar!\n");
            break;
        }

        if (secim == 1) {
            double m = mutlakDeger(sayiOku("Cismin kutlesi (m, kg): "));
            double deltaT = sayiOku("Sicaklik degisimi (dT, C): ");
            deney1_IsiMiktari(muhendisAd, sicilNo, malzemeler, c, &m, &deltaT);
        } else if (secim == 2) {
            double Q = sayiOku("Cisme verilen isi (Q, J): ");
            double m;
            do {
                m = mutlakDeger(sayiOku("Cismin kutlesi (m, kg): "));
                if (m == 0.0) {
                    printf("Uyari: Kutle sifir olamaz! Lutfen yeniden giriniz.\n");
                }
            } while (m == 0.0);
            deney2_SicaklikDegisimi(muhendisAd, sicilNo, malzemeler, c, &Q, &m);
        } else if (secim == 3) {
            double V = mutlakDeger(sayiOku("Numunenin hacmi (V, m^3): "));
            deney3_KutleOlcum(muhendisAd, sicilNo, malzemeler, rho, &V);
        } else if (secim == 4) {
            double V = mutlakDeger(sayiOku("Numunenin hacmi (V, m^3): "));
            deney4_IsiSigasi(muhendisAd, sicilNo, malzemeler, rho, c, &V);
        } else if (secim == 5) {
            double L0 = mutlakDeger(sayiOku("Cubugun ilk boyu (L0, m): "));
            double deltaT = sayiOku("Sicaklik degisimi (dT, C): ");
            deney5_BoycaUzama(muhendisAd, sicilNo, malzemeler, alfa, &L0, &deltaT);
        } else if (secim == 6) {
            double V0 = mutlakDeger(sayiOku("Cismin ilk hacmi (V0, m^3): "));
            double deltaT = sayiOku("Sicaklik degisimi (dT, C): ");
            deney6_HacimceGenlesme(muhendisAd, sicilNo, malzemeler, alfa, &V0, &deltaT);
        } else if (secim == 7) {
            double A = mutlakDeger(sayiOku("Levhanin alani (A, m^2): "));
            double d;
            do {
                d = mutlakDeger(sayiOku("Levhanin kalinligi (d, m): "));
                if (d == 0.0) {
                    printf("Uyari: Kalinlik sifir olamaz! Lutfen yeniden giriniz.\n");
                }
            } while (d == 0.0);
            double T1 = sayiOku("Sicak tarafin sicakligi (T1, C): ");
            double T2 = sayiOku("Soguk tarafin sicakligi (T2, C): ");
            deney7_IsiIletimi(muhendisAd, sicilNo, malzemeler, k, &A, &d, &T1, &T2);
        } else if (secim == 8) {
            double m = mutlakDeger(sayiOku("Cismin kutlesi (m, kg): "));
            double deltaT;
            do {
                deltaT = sayiOku("Istenen sicaklik artisi (dT, C): ");
                if (deltaT < 0.0) {
                    printf("Uyari: Isitici sogutma yapamaz, dT negatif olamaz! Lutfen yeniden giriniz.\n");
                }
            } while (deltaT < 0.0);
            double P;
            do {
                P = mutlakDeger(sayiOku("Isiticinin gucu (P, W): "));
                if (P == 0.0) {
                    printf("Uyari: Guc sifir olamaz! Lutfen yeniden giriniz.\n");
                }
            } while (P == 0.0);
            if (!deney8_IsiticiSuresi(muhendisAd, sicilNo, malzemeler, c, &m, &deltaT, &P)) {
                continue;
            }
        } else if (secim == 9) {
            double m1, T1, m2, T2;
            do {
                m1 = mutlakDeger(sayiOku("Malzemenin kutlesi (m1, kg): "));
                m2 = mutlakDeger(sayiOku("Suyun kutlesi (m2, kg): "));
                if (m1 == 0.0 && m2 == 0.0) {
                    printf("Uyari: m1 ve m2 ayni anda sifir olamaz! Lutfen iki degeri yeniden giriniz.\n");
                }
            } while (m1 == 0.0 && m2 == 0.0);
            T1 = sayiOku("Malzemenin ilk sicakligi (T1, C): ");
            T2 = sayiOku("Suyun ilk sicakligi (T2, C): ");
            deney9_IsilDenge(muhendisAd, sicilNo, malzemeler, c, &m1, &T1, &m2, &T2);
        }

        deneySayisi++;
    }

    return 0;
}
