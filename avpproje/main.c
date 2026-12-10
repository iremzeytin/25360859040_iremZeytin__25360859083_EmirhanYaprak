#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define C_SU 4186.0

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
        while(getchar()!= '\n');

        if(sonuc!=1 || secme<0 || secme>9){
            printf("UYARI:Menu disi secim!\n");
            continue;
            }
        if(secme==0)
            break;

        printf("%d. Deney Secildi\n",secme);
        deneySayaci++;

    }
    printf("Bu calistirmada %d deney yapildi.\n",deneySayaci);


    return 0;
}
