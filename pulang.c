#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "pulang.h"
#include "diagnosis.h"

void Pulang(){
    Pasien p;
    if (p.sudah_diagnosis == false){
        printf("Kamu belum menerima diagnosis apapun dari dokter, jangan buru-buru pulang!\n");
        return;
    }
    printf("Dokter sedang memeriksa keadaanmu...\n");
    if (p.obat_habis == false){
        printf("Masih ada obat yang belum kamu habiskan, minum semuanya dulu yuk!\n");
        return;
    }
    bool urutan_obat = true;
    for (int i = 0; i<p.jumlah_obat; i++){
        if (strcmp(p.obat_diberikan[i].nama, p.obat_dikonsumsi[i].nama)!=0 || p.obat_diberikan[i].urutan_minum != p.obat_dikonsumsi[i].urutan_minum){
            urutan_obat = false;
            break;
        }
    }
    if (urutan_obat == false){
        printf("Maaf, tapi kamu masih belum bisa pulang!\n");
        printf("Urutan peminuman obat yang diharapkan: \n");
        for (int j=0; j<p.jumlah_obat; j++){
            printf("%s", p.obat_diberikan[j].nama);
            if (j<p.jumlah_obat-1){
                printf(" - ");
            }
        }
        printf("\n");
        printf("Urutan obat yang kamu minum: \n");
        for (int j=0; j<p.jumlah_obat; j++){
            printf("%s", p.obat_dikonsumsi[j].nama);
            if (j<p.jumlah_obat-1){
                printf(" - ");
            }
        }
        printf("\n");
        printf("Silahkan kunjungi dokter untuk meminta penawar yang sesuai!\n");
        }
    else {
        printf("Selamat! Kamu sudah dinyatakan sembuh oleh dokter. Silahkan pulang dan semoga sehat selalu!\n");
    }
}