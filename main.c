#include <stdio.h>
#include <stdlib.h>   //abs() fonksiyonunu okur.
#include <string.h>
#include <ctype.h>    //Karakterleri kontrol etmek icin kullanilir.

    //STRUCT:Ogrenci bilgilerini tutuyoruz.
struct Ogrenci {
    char numara[100];
    int durum;
};

    //POINTER kullanarak numaranin dogrulugunu kontrol ediyoruz.
int numaraKontrol(const char *numara)
{
    int a1, b1, a2, b2, a3, b3, x;
    int c1, c2, c3, toplam, kalan;
    int i;

    //Numaranin uzunlugunu kontrol ediyoruz.
    if (strlen(numara) != 8 || *(numara + 6) != '-')
        return 0;

    //Tire disindaki karakterlerin rakam olup olmadigini kontrol ediyoruz.
    for (i = 0; i < 8; i++) {
        if (i == 6)
            continue;
        //İsdigit fonksiyou bir karakterin rakam olup olmadigini kontrol ediyoruz.
        if (!isdigit((unsigned char)*(numara + i)))
            return 0;
    }

    //Kontrol hesaplamalari.
    a1 = *(numara + 0) - '0';
    b1 = *(numara + 1) - '0';
    a2 = *(numara + 2) - '0';
    b2 = *(numara + 3) - '0';
    a3 = *(numara + 4) - '0';
    b3 = *(numara + 5) - '0';
    x  = *(numara + 7) - '0';

    c1 = a1 + b1;
    c2 = abs(a2 - b2);
    c3 = a3 * b3;

    toplam = c1 + c2 + c3;
    kalan = toplam % 10;

    //Numara dogruysa 1,yanlissa 0 donduruyoruz.
    return (kalan == x) ? 1 : 0;
}

int main()
{
    FILE *giris, *gecersiz;
    struct Ogrenci ogr;
    struct Ogrenci *ptr = &ogr;

    int sayi = 0;
    int gecersizSayisi = 0;

    //dosyalari aciyoruz.
    giris = fopen("girisler.txt", "r");
    if (giris == NULL) {
        printf("Giris dosyasi acilamadi!\n");
        //Bir hata nedeniyle programdan cikiyoruz.
        return 1;
    }

    gecersiz = fopen("gecersiz.txt", "w");
    if (gecersiz == NULL) {
        printf("Gecersiz dosyasi acilamadi!\n");
        fclose(giris);
        return 1;
    }

    //Gecersiz numaralari ekranda ve dosyada gosteriyoruz.
    printf("\n========== GECERSIZ NUMARALAR ==========\n");

    // N adet numara icin sinir olmadan satir satir okur
    while (fscanf(giris, "%99s", ptr->numara) == 1) {
        ptr->durum = numaraKontrol(ptr->numara);
        sayi++;

        if (ptr->durum == 0) {
            printf("%s\n", ptr->numara);
            fprintf(gecersiz, "%s\n", ptr->numara);
            gecersizSayisi++;
        }
    }

    if (gecersizSayisi == 0) {
        printf("Gecersiz numara bulunamadi.\n");
    }

    fclose(giris);
    fclose(gecersiz);

    printf("\n========================================\n");
    printf("Toplam okunan numara: %d\n", sayi);
    printf("Gecersiz numara sayisi: %d\n", gecersizSayisi);
    printf("Islem tamamlandi.\n");

    return 0;
}