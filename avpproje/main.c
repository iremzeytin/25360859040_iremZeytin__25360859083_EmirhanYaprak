#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_SU 4186.0
#define N 8

void tamponuTemizle(void){
    int ch;
    while((ch = getchar()) != '\n' && ch != EOF);
}


double sayiOku(const char *mesaj){
    double x;
    int sonuc;
    while(1){
        printf("%s", mesaj);
        sonuc = scanf("%lf", &x);
        if(sonuc == EOF) exit(1);
        tamponuTemizle();
        if(sonuc == 1) return x;
        printf("  UYARI: Gecersiz giris, lutfen bir sayi girin.\n");
    }
}


double pozitifOku(const char *mesaj){
    double x = sayiOku(mesaj);
    x = (x < 0) ? -x : x;
    return x;
}


double sifirOlmayanOku(const char *mesaj, const char *uyari){
    double x;
    do{
        x = pozitifOku(mesaj);
        if(x == 0) printf("  UYARI: %s\n", uyari);
    }while(x == 0);
    return x;
}
void enBuyukEnKucuk(const double *sonuclar, int n, int *maxIndis, int *minIndis){
    int i;
    *maxIndis = 0;
    *minIndis = 0;
    for(i = 1; i < n; i++){
        if(*(sonuclar + i) > *(sonuclar + *maxIndis)) *maxIndis = i;
        if(*(sonuclar + i) < *(sonuclar + *minIndis)) *minIndis = i;
    }
}
void baslikYaz(const char *ad, const char *sicil){
    printf("\n\t\t DENEY TUTANAGI \t\t\n");
    printf("Muhendis : %s\n", ad);
    printf("Sicil No : %s\n", sicil);
}

void sonuclariYaz(const char **adlar, const double *s, const char *etiket, const char *birim){
    int i, maks, min;
    printf("------------------------------------\n");
    for(i = 0; i < N; i++){
        printf("%-12s: %s = %.2f %s\n", *(adlar + i), etiket, *(s + i), birim);
    }
    printf("------------------------------------\n");
    enBuyukEnKucuk(s, N, &maks, &min);
    printf("En yuksek : %s (%.2f %s)\n", *(adlar + maks), *(s + maks), birim);
    printf("En dusuk  : %s (%.2f %s)\n", *(adlar + min), *(s + min), birim);
}

// Deney 1: Q = m * c * dT
void deney1(const char **adlar, const double *c, const double *m, const double *dT,
            const char *ad, const char *sicil){
    double *s = (double *)malloc(N * sizeof(double));
    int i;
    if(s == NULL){ printf("UYARI: Bellek ayrilamadi!\n"); return; }

    for(i = 0; i < N; i++)
        *(s + i) = *m * *(c + i) * *dT;

    baslikYaz(ad, sicil);
    printf("Deney 1 : Isi Miktari (m = %.2f kg, dT = %.2f C)\n", *m, *dT);
    sonuclariYaz(adlar, s, "Q", "J");
    if(*dT < 0)      printf("Yorum     : dT negatif, cisimler isi verdi.\n");
    else if(*dT > 0) printf("Yorum     : dT pozitif, cisimler isi aldi.\n");
    else             printf("Yorum     : dT = 0, isi alisverisi yok.\n");

    free(s);
}



int main(){
    const char *malzemeler[8] = {"Aluminyum","Bakir","Demir","Gumus","Altin","Kursun","Titanyum","Cam",};
    double ozgulIsi[8] = {900,385,450,235,129,128,523,840};
    double ozkutle[8] = {2700,8960,7870,10490,19300,11340,4510,2500};
    double alfa[8] = {23e-6,17e-6,12e-6,19e-6,14e-6,29e-6,8.6e-6,9e-6};
    double iletkenlik[8] = {237,401,80,429,318,35,22,1.0};

    char Adi_Soyadi[60], sicil[30];
    printf("Muhendisin adi soyadi: ");
    fgets(Adi_Soyadi,sizeof(Adi_Soyadi),stdin);
    *(Adi_Soyadi+strcspn(Adi_Soyadi,"\n")) = '\0';

    printf("Laboratuvar sicil no: ");
    fgets(sicil,sizeof(sicil),stdin);
    *(sicil+strcspn(sicil,"\n")) = '\0';

    int secme,sonuc,deneySayaci = 0;
    double m, dT, Q, V;

    while(1){
        printf("\n\t\tDENEY MENUSU\t\t\n");
        printf("1. Isi Miktari Deneyi\n");
        printf("2. Sicaklik Degisimi Deneyi\n");
        printf("3. Kutle Olcum Deneyi\n");
        printf("4. Isi Sigasi Deneyi\n");
        printf("5. Boyca Uzama Deneyi\n");
        printf("6. Hacimce Genlesme Deneyi\n");
        printf("7. Isi Iletimi Deneyi\n");
        printf("8. Isitici Suresi Deneyi\n");
        printf("9. Isil Denge(Kalorimetre) Deneyi\n");
        printf("0. cikis\n");
        printf("Seciminiz: ");

        sonuc = scanf("%d", &secme);
        if(sonuc == EOF) break;
        tamponuTemizle();

        if(sonuc!=1 || secme<0 || secme>9){
            printf("UYARI:Menu disi secim!\n");
            continue;
            }
        if(secme==0)
            break;
        switch(secme){
        case 1:
            m  = pozitifOku("Kutle m (kg): ");
            dT = sayiOku("Sicaklik degisimi dT (C): ");
            deney1(malzemeler, ozgulIsi, &m, &dT, Adi_Soyadi, sicil);
            break;
        default:
            printf("%d. deney henuz yazilmadi.\n", secme);
            continue;
        }
        deneySayaci++;
        }
        printf("Bu calistirmada %d deney yapildi.\n",deneySayaci);


    return 0;
}
