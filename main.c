#include <stdio.h>

typedef struct
{
    int sicilId;
    char isim[25];
    int satisMiktari;
} Personel;

int main(void)
{
    Personel Personeller[10] = {
        {200,"Ali",7},
        {201,"Veli",13},
        {202,"Muhammet",15},
        {203,"Cevdet",6},
        {204,"Mert",11},
        {205,"Fatma",10},
        {206,"Elif",14},
        {207,"Kemal",3},
        {208,"Belma",7},
        {209,"Semih",8}
    };
    Personel *PListe = Personeller; // *p = &Personeller[0];
    int enFazlaSatisSayisi = 0;
    FILE *f = fopen("yillik.dat","wb"); // Personel bilgileri dosyaya yazılsın
    if (f == NULL) { perror("yillik.dat açılamadı."); return 1; }

    size_t y = fwrite(PListe,sizeof(Personel),10,f); // Kaç değeri yazdı?
    if (y != 10){  perror("yillik.dat yazılamadı."); return 1; }
    fclose(f);

    for (int i = 0; i<10;i++)
    {  // Satış miktarı en fazla kimdeyse satış sayısını değişkene ata.
        if ((PListe + i)->satisMiktari > enFazlaSatisSayisi ) enFazlaSatisSayisi = (PListe+i)->satisMiktari;

    }

    Personel GuncelListe[10];
    Personel *PGuncelListe = GuncelListe; // Veriyi bu sefer yillik.dat dosyasından çekiyoruz. (Kanıt için)


    f = fopen("yillik.dat","rb"); // yillik.dat dosyasını oku, ekrana bastır.
    if (f == NULL) { perror("dosya okunamadı."); return 1; }

    if (fread(PGuncelListe,sizeof(Personel),10,f) == 10) // Eksiksiz okunmuşsa devam et.
    {
        printf("Personellerin yaptıkları satış sayısı:\n");
        for (int i = 0; i < 10;i++)
        {
            printf("%d %s %d\n",(PGuncelListe+i)->sicilId, (PGuncelListe+i)->isim, (PGuncelListe+i)->satisMiktari);
            (PGuncelListe+i)->satisMiktari = enFazlaSatisSayisi - (PGuncelListe+i)->satisMiktari;
/* En fazla satış yapana yetişmek için diğerlerinin ne kadar daha satış yapması gerektiğini yazmak üzere GuncelListe
 güncelle. */
        }
    }else { perror("Eksik veri bulunmaktadır."); return 1; }
    fclose(f);

    f = fopen("satislar.dat","wb"); // Güncellenen listeyi satislar.dat'a yaz.
    if (f == NULL) {perror("dosya açılamadı."); return 1;}
    size_t y_yeni = fwrite(PGuncelListe,sizeof(Personel),10,f);
    if (y_yeni != 10) { perror("Dosya yazılamadı."); return 1; }
    fclose(f);

    f = fopen("satislar.dat","rb"); // Ardından satislar.dat'ı ekrana bastır.
    if (f == NULL) {perror("dosya açılamadı."); return 1;}
    if (fread(PGuncelListe,sizeof(Personel),10,f) == 10) // Öge sayısı eksiksiz okunmuşsa devam et.
    {
        printf("En çok satış yapana yetişmek için gereken satış sayıları:\n");
        for (int i = 0; i < 10;i++)
        {
            printf("%d %s %d\n",(PGuncelListe+i)->sicilId, (PGuncelListe+i)->isim, (PGuncelListe+i)->satisMiktari);
            //Artık dizi güncel haliyle gelecek.
        }
    }else{ perror("Dosya okunamadı."); return 1;}

    return 0;
}
