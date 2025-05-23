#include <stdio.h>
#include <string.h>
#include "diagnosis.h"
#include "user.h"
#include "antrian.h"
#include "lihat-antrian.h"
#include "login.h"

void Login_Dokter(UserSet *userSet, Session *session, Ruangan *ruang){
    F01_login(userSet, session);
    if (strcmp(session->currentUser.role, "Dokter")==0){
        printf("Halo Dokter %s\n", session->currentUser.username);
            //KASUS 2: Antrian pasien sudah kosong dan tidak ada pasien yang perlu diperiksa
            if (ruang->jumlahAntrian == 0){
                printf("Tidak ada pasien untuk diperiksa!\n");
            }
            //KASUS 1: Dokter memiliki pasien yang perlu diperiksa
            else{
                Diagnosis_Penyakit();
            }
        }
}

bool Cek_Penyakit (Penyakit p, float suhu, int sistolik, int diastolik, int detak_jantung, 
    float saturasi_oksigen, double kadar_gula_darah, float berat_badan, int tinggi_badan, 
    int kadar_kolesterol, int trombosit){
        if (suhu >= p.suhu_tubuh_min && suhu <= p.suhu_tubuh_max && 
            sistolik >= p.tekanan_darah_sistolik_min && sistolik <= p.tekanan_darah_sistolik_max &&
            diastolik >= p.tekanan_darah_diastolik_min && diastolik <= p.tekanan_darah_diastolik_max &&
            detak_jantung >= p.detak_jantung_min && detak_jantung <= p.detak_jantung_max &&
            saturasi_oksigen >= p.saturasi_oksigen_min && saturasi_oksigen <= p.saturasi_oksigen_max &&
            kadar_gula_darah >= p.kadar_gula_darah_min && kadar_gula_darah <= p.kadar_gula_darah_max &&
            berat_badan >= p.berat_badan_min && berat_badan <= p.berat_badan_max &&
            tinggi_badan >= p.tinggi_badan_min && tinggi_badan <= p.tinggi_badan_min &&
            kadar_kolesterol >= p.kadar_kolesterol_min && kadar_kolesterol <= p.kadar_kolesterol_max &&
            trombosit >= p.trombosit_min && trombosit <= p.trombosit_max){
                return true;
            }
        return false;
    }

bool Diagnosis_Penyakit(){
    AntrianPasien pasien;
    Ruangan ruang;
    float suhu; 
    int sistolik; 
    int diastolik; 
    int detak_jantung; 
    float saturasi_oksigen;
    double kadar_gula_darah;
    float berat_badan; 
    int tinggi_badan; 
    int kadar_kolesterol; 
    int trombosit;
    Penyakit daftar_penyakit [] = {
    {1, "Influenza", 36.0, 38.5, 90, 120, 60, 80, 60, 100, 95.0, 100.0, 70.0, 140.0, 45.0, 90.0, 150, 185, 150, 240, 150, 450},
    {2, "COVID-19", 36.0, 39.0, 90, 130, 60, 85, 60, 120, 90.0, 100.0, 70.0, 180.0, 45.0, 90.0, 150, 185, 150, 240, 150, 450},
    {3, "Hipertensi", 36.0, 37.5, 140, 180, 90, 120, 60, 100, 90.0, 100.0, 70.0, 140.0, 45.0, 90.0, 150, 185, 150, 240, 150, 450},
    {4, "Diabetes Mellitus", 36.0, 37.5, 90, 140, 60, 90, 60, 100, 90.0, 100.0, 126.0, 200.0, 45.0, 90.0, 150, 185, 150, 240, 150, 450},
    {5, "Anemia", 36.0, 37.0, 90, 120, 60, 80, 60, 100, 95.0, 100.0, 70.0, 140.0, 45.0, 90.0, 150, 185, 150, 240, 150, 450},
    };
    int jumlah_penyakit = sizeof(daftar_penyakit)/sizeof(daftar_penyakit[0]);
    printf("Nama pasien: ");
    scanf("%s", &pasien.namaPasien);
    printf("Masukkan kondisi pasien!\n");
    printf("Suhu tubuh pasien: ");
    scanf("%f\n", &suhu);
    printf("Tekanan darah sistolik pasien: ");
    scanf("%d\n", &sistolik);
    printf("Tekanan darah diastolik pasien: ");
    scanf("%d\n", &diastolik);
    printf("Detak jantung pasien: ");
    scanf("%d\n", &detak_jantung);
    printf("Saturasi oksigen pasien: ");
    scanf("%f\n", &saturasi_oksigen);
    printf("Kadar gula darah pasien: ");
    scanf("%lf\n", &kadar_gula_darah);
    printf("Berat badan pasien: ");
    scanf("%f\n", &berat_badan);
    printf("Tinggi badan pasien: ");
    scanf("%d\n", &tinggi_badan);
    printf("Kadar kolesterol pasien: ");
    scanf("%d\n", &kadar_kolesterol);
    printf("Trombosit pasien: ");
    scanf("%d\n", &trombosit);
    printf("=========== HASIL DIAGNOSIS ===========\n");
    bool found = false;
    for (int i=0; i<ruang.jumlahAntrian; i++){
        if (Cek_Penyakit(daftar_penyakit[i], suhu, sistolik, diastolik, detak_jantung,
        saturasi_oksigen, kadar_gula_darah, berat_badan, tinggi_badan, kadar_kolesterol, trombosit)){
            printf("%s terdiagnosa penyakit %s!\n", pasien.namaPasien, daftar_penyakit[i].nama_penyakit);
            found = true;
            break;
        }
    }
    //KASUS 3: Pasien tidak terjangkit penyakit apapun setelah diperiksa. 
    //Jika terdapat kasus ini maka pasien diperbolehkan pulang.
    if (!found){
        printf("%s tidak terdiagnosis penyakit apapun!\n", pasien.namaPasien);
    }
    return false;
}



