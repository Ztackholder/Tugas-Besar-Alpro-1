#ifndef DIAGNOSIS_H
#define DIAGNOSIS_H

#include <string.h>
#include <stdio.h>
#include <stdbool.h>

#define MAX_NAMA_PENYAKIT 50

typedef struct{
    int id;                                 //menyimpan id penyakit
    char nama_penyakit[MAX_NAMA_PENYAKIT];  //menyimpan nama penyakit 
    float suhu_tubuh_min;                   //batas minimum suhu tubuh
    float suhu_tubuh_max;                   //batas maksimum suhu tubuh
    int tekanan_darah_sistolik_min;         //batas minimum tekanan darah sistolik
    int tekanan_darah_sistolik_max;         //batas maksimum tekanan darah sistolik
    int tekanan_darah_diastolik_min;        //batas minimum tekanan darah diastolik
    int tekanan_darah_diastolik_max;        //batas maksimum tekanan darah diastolik
    int detak_jantung_min;                  //batas minimum detak jantung
    int detak_jantung_max;                  //batas maksimum detak jantung
    float saturasi_oksigen_min;             //batas minimum saturasi oksigen
    float saturasi_oksigen_max;              //batas maksimum saturasi oksigen
    double kadar_gula_darah_min;            //batas minimum kadar gula darah
    double kadar_gula_darah_max;            //batas maksimum kadar gula dara
    float berat_badan_min;                  //batas minimum berat badan 
    float berat_badan_max;                  //batas maksimum berat badan
    int tinggi_badan_min;                   //batas minimum tinggi badan
    int tinggi_badan_max;                   //batas maksimum tinggi badan
    int kadar_kolesterol_min;               //batas minimum kadar kolesterol total
    int kadar_kolesterol_max;               //batas maksimum kadar kolesterol total
    int trombosit_min;                      //batas minimum jumlah trombosit
    int trombosit_max;                      //batas maksimum jumlah trombosit
} Penyakit;

void Login_Dokter(UserSet *userSet, Session *session, Ruangan *ruang);
//Akses hanya diberikan kepada user dengan role dokter

bool Cek_Penyakit (Penyakit p, float suhu, int sistolik, int diastolik, int detak_jantung, 
    float saturasi_oksigen, double kadar_gula_darah, float berat_badan, int tinggi_badan, 
    int kadar_kolesterol, int trombosit);
// Mengecek penyakit pasien yang sesuai dengan kriteria

bool Diagnosis_Penyakit();

#endif
