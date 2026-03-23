#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <dirent.h>

void report_results(int total_count, int line_numbers[], int found_lines) {
    printf("\n[SONUC] Toplam bulunan kelime sayisi: %d\n", total_count);
    printf("[SONUC] Kelimenin gectigi satir sayisi: %d\n", found_lines);

    printf("[SONUC] Satir Numaralari: ");
    for (int i = 0; i < found_lines; i++) {
        printf("%d ", line_numbers[i]);
    }

    printf("\n----------------------------------------------------------\n");
}


int count_occurrences(char* line, char* word)
{
    int sayac = 0;
    char satir_kopya[1024];
    char kelime_kopya[100];

    strcpy(satir_kopya, line);
    strcpy(kelime_kopya, word);

    for (int i = 0; satir_kopya[i] != '\0'; i++)
    {
        satir_kopya[i] = tolower(satir_kopya[i]);
    }

    for (int i = 0; kelime_kopya[i] != '\0'; i++)
    {
        kelime_kopya[i] = tolower(kelime_kopya[i]);
    }

    char* nerede = strstr(satir_kopya, kelime_kopya);

    while (nerede != NULL)
    {
        sayac++;
        nerede = strstr(nerede + 1, kelime_kopya);
    }

    return sayac;
}


FILE* open_file(char* filename) {
    FILE* dosya = fopen(filename, "r");
    if (dosya == NULL) {
        printf("Hata: %s acilamadi!\n", filename);
    }
    return dosya;
}


void process_file(FILE* fp, char* word, char* filename) {
    char satir[1024];
    int satir_no = 0;
    int toplam_adet = 0;

    int bulunan_satirlar[1000];
    int dizi_sayaci = 0;


    while (fgets(satir, 1024, fp)) {
        satir_no++;


        int adet = count_occurrences(satir, word);


        if (adet > 0) {
            toplam_adet += adet;
            bulunan_satirlar[dizi_sayaci] = satir_no;
            dizi_sayaci++;
        }
    }


    if (toplam_adet > 0) {
        printf("\n>>> INCELENEN DOSYA: %s", filename);
        report_results(toplam_adet, bulunan_satirlar, dizi_sayaci);
    }
}


void scan_directory(char* folder_path, char* search_word) {
    DIR *klasor = opendir(folder_path);
    struct dirent *dosya_bilgisi;

    if (klasor == NULL) {
        printf("Klasor bulunamadi!\n");
        return;
    }


    while ((dosya_bilgisi = readdir(klasor)) != NULL) {


        if (strstr(dosya_bilgisi->d_name, ".txt")) {


            char tam_yol[500];
            sprintf(tam_yol, "%s/%s", folder_path, dosya_bilgisi->d_name);


            FILE* acilan_dosya = open_file(tam_yol);
            if (acilan_dosya != NULL) {
                process_file(acilan_dosya, search_word, dosya_bilgisi->d_name);
                fclose(acilan_dosya);
            }
        }
    }
    closedir(klasor);
}


int main() {
    char folder_path[260];
    char search_word[50];
    int case_sensitive;

    printf("\n==========================================================\n");
    printf("          BAKIRCAY UNI. METIN ARAMA MOTORU \n");

    printf("==========================================================\n\n");

    printf("[+] Klasor Yolunu Girin: ");
    fflush(stdout);
    scanf("%s", folder_path);

    printf("[+] Aranacak Kelimeyi Girin: ");
    fflush(stdout);
    scanf("%s", search_word);

    printf("[+] Buyuk/Kucuk Harf Duyarli Olsun mu? (1: Evet, 0: Hayir): ");
    fflush(stdout);
    scanf("%d", &case_sensitive);

    printf("\n[!] Arama baslatiliyor, sonuclar raporlanacak...\n");


    scan_directory(folder_path, search_word);

    return 0;
}
