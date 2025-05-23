#include <stdio.h>
#include <stdbool.h>
#include "ngobatin.h"
#include "user.h"
#include "login.h"
#include "diagnosis.h"

void Login_Dokter(UserSet *userSet, Session *session, Ruangan *ruang){
    Penyakit *daftar_penyakit;
    Penyakit p;
    F01_login(userSet, session);
    if (strcmp(session->currentUser.role, "Dokter")==0){
        printf("Halo Dokter %s\n", session->currentUser.username);
    }
    printf("Dokter sedang mengobati pasien!\n");
    Diagnosis_Penyakit();
    //KASUS 1: Pasien memiliki penyakit
    for (int i=0; i<ruang->jumlahAntrian; i++){
        if (daftar_penyakit[i].nama_penyakit == true){
        printf("Pasien memiliki penyakit %s\n", daftar_penyakit[i].nama_penyakit);
        printf("Obat yang harus diberikan:\n");
        Ngobatin(ruang);
        }
        //KASUS 2: Pasien tidak memiliki penyakit
        else if (daftar_penyakit[i].nama_penyakit == false){
            printf("Pasien tidak memiliki penyakit!\n");
        }
        //KASUS 3: Pasien belum didiagnosis
        else{
            printf("Pasien belum didiagnosis!\n");
        }
    }
    return;
}

void Ngobatin (Penyakit *p){
    Obat data_obat[] = {
        {1, "Oseltamivir"}, {2, "Vitamin C"}, {3, "Remdesivir"},
        {4, "Lisinopril"}, {5, "Metformin"}
    };
    int jumlah_obat = sizeof(data_obat)/sizeof(data_obat[0]);
    Obat_Penyakit data_obat_penyakit[] = {
    {1,1,1}, {2,1,2}, {3,2,1}, {4,3,1}, {5,4,1}, 
    {3,5,1}, {4,5,3}, {5,5,2}
    };
    int jumlah_obat_penyakit = sizeof(data_obat_penyakit)/sizeof(data_obat_penyakit[0]);
    for (int i=0; i<jumlah_obat_penyakit; i++){
        if (p[i].id == data_obat_penyakit[i].penyakit_id){
            for (int j=1; j<data_obat_penyakit[j].urutan_minum; j++){
                printf("%d. %s", data_obat_penyakit[j].urutan_minum, data_obat_penyakit[j].obat_id);
            }
            break;
        }
    }
}