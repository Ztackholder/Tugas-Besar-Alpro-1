#include <stdio.h>
#include <string.h>
#include "hospital.h"

void F05_help(Session *session, UserSet *userSet, RuanganList *ruanganList){
    char input[100];

    printf("=========== HELP ===========\n\n");
    //Kasus 1: Belum login
    if (!session->isLoggedIn){
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n\n");
        printf(" 1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf(" 2. REGISTER: Membuat akun baru\n");

        printf("\nMasukkan command: ");
        scanf("%s", input);

        if (strcmp(input, "LOGIN") ==0){
            F01_login(userSet, session);
        }else if(strcmp(input, "REGISTER") ==0){
            F02_registerPasien(userSet);
        }else{
            printf("Command tidak dikenali atau tidak tersedia.\n");
        }

    }else{
        const char* role = session->currentUser.role;
        //Kasus 2: Login sebagai Dokter
        if (strcmp(role, "Dokter") == 0){
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", session->currentUser.username);
            printf(" 1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf(" 2. DIAGNOSIS: Melakukan diagnosis penyakit pasien berdasarkan kondisi tubuh pasien\n");
        //Kasus 3: Login sebagai Pasien
        } else if (strcmp(role, "Pasien") == 0){
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", session->currentUser.username);
            printf(" 1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf(" 2. DAFTAR_CHECKUP: Mendaftarkan diri untuk pemeriksaan dokter\n");
        //Kasus 4: Login sebagai Manager
        } else if (strcmp(role, "Manager") == 0){
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan sekarang:\n\n", session->currentUser.username);
            printf(" 1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf(" 2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
        }

        scanf("%s", input);

        if(strcmp(input, "LOGOUT")== 0){
            F03_logout(session);
        }else if (strcmp(role, "Dokter") == 0 && strcmp(input, "DIAGNOSIS") == 0){
            printf("Fungsi DIAGNOSIS belum diimplementasi.\n");
        }else if (strcmp(role, "Pasien") == 0 && strcmp(input, "DAFTAR_CHECKUP") ==0){
            printf("Fungsi DAFTAR_CHECKUP belum diimplementasi.\n");
        }else if (strcmp(role, "Manager") == 0 && strcmp(input, "TAMBAH_DOKTER") ==0){
            F10_tambahDokter(userSet, *session);
        }else{
            printf("Input tidak valid atau tidak tersedia.\n");
        }
    }

    printf("\nFootnote:\n");
    printf("Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("Jangan lupa untuk memasukkan input yang valid\n");
}
