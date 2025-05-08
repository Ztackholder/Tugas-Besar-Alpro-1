#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>
#include "hospital.h"

int isUsernameTaken(UserSet *userSet, char *username) {
    for (int i = 0; i < userSet->count; i++) {
        if (strcasecmp(userSet->data[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

void registerUser(UserSet *userSet, char *username, char *password, const char *role) {
    strcpy(userSet->data[userSet->count].username, username);
    strcpy(userSet->data[userSet->count].password, password);
    strcpy(userSet->data[userSet->count].role, role);
    userSet->count++;
}

void F01_login(UserSet *userSet, Session *session){
    int i = 0;
    bool found = false;
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];

    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    
    while (i < userSet->count && !found){
        if (strcmp(username, userSet->data[i].username)==0 || strcmp(password, userSet->data[i].password)==0){
            if (strcmp(username, userSet->data[i].username)==0 && strcmp(password, userSet->data[i].password)==0){
                found = true;
                session->isLoggedIn = true;
                session->currentUser = userSet->data[i];
                //Kasus 1: Login sebagai Manager
                if (strcmp(userSet->data[i].role, "Manager")==0){
                    printf("Selamat pagi Manager %s!\n", username);
                }
                //Kasus 2: Login sebagai Dokter
                else if (strcmp(userSet->data[i].role, "Dokter")==0){
                    printf("Selamat pagi Dokter %s\n", username);
                }
                //Kasus 3: Login sebagai Pasien
                else{
                    printf("Selamat pagi %s! Ada keluhan apa?\n", username);
                }
                return;
            }
            //Kasus 5: Kasus password salah
            else{
                printf("Username atau password salah untuk pengguna bernama %s!\n", username);
                return;
            }
        }
        i++;
    }
    //Kasus 4: Tidak ada username yang terdaftar
    printf("Tidak ada Manager, Dokter, ataupun Pasien yang bernama %s!\n", username);
}

void F02_registerPasien(UserSet *userSet){
    
    if (userSet->count >= CAPACITY){
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    if (isUsernameTaken(userSet, username)){
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        return;
    }

    registerUser(userSet, username, password, "Pasien");
    printf("Pasien %s berhasil ditambahkan!\n", username);
}

void F03_logout(Session *session){
    if (session->isLoggedIn){
        session->isLoggedIn = false;

        session->currentUser.username[0] = '\0';
        session->currentUser.password[0] = '\0';
        session->currentUser.role[0] = '\0';
        
        printf ("Sampai Jumpa!\n");
    }
    else {
        printf ("Logout gagal!\n");
        printf ("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}

void runlengthEncode(char input[], char output[]){ //input adalah username asli dari user yang akan di-encode.
    int i = 0;
    int j = 0;
    int len = strlen(input);

    while (i<len){
        int count = 1;
        while (i + count < len && input[i]==input[i+count]){
            count ++;
        }
        if (count>1){
            if (count >= 10){
                output[j++]= (count/10) + '0';
            }
            output [j++] = (count %10) + '0';
        }
        output[j++]= input[i];
        i += count;
    }
    output[j]='\0';
}

void F04_lupaPassword(UserSet *userSet){
    char username[MAX_USERNAME];
    char kodeUnik[2*MAX_USERNAME];
    char hasilEncode[2*MAX_USERNAME];

    printf("Username: ");
    scanf("%s", username);
    printf("Kode Unik: ");
    scanf("%s", kodeUnik);

    int idx = -1;
    for (int i=0; i<userSet->count; i++){
        if (strcmp(userSet->data[i].username, username)== 0){
            idx = i;
        }
    }
    if (idx== -1){
        printf("Username tidak terdafatar!\n");
    } else {
        runlengthEncode(username, hasilEncode);
        if (strcmp(kodeUnik, hasilEncode)== 0){
            //salam untuk role manager
            if (strcmp(userSet->data[idx].role, "Manager")==0){
                printf("Halo Manager %s, silahkan daftarkan ulang password anda!\n", username);
            }
            //salam untuk role dokter
            else if(strcmp(userSet->data[idx].role, "Dokter")==0){
                printf("Halo Dokter %s, silahkan daftarkan ulang password anda!\n",username);
            }
            //salam untuk role pasien
            else {
                printf("Halo %s, silahkan daftarkan ulang password anda!\n",username);
            }

            //input password baru
            char newPassword[MAX_PASSWORD];
            printf("Password Baru: ");
            scanf("%s", newPassword);
            strcpy(userSet->data[idx].password, newPassword);
        } 
        else {
            printf("Kode unik salah!\n");
        }
    }
}


void F10_tambahDokter(UserSet *userSet, Session session) {
    if (!session.isLoggedIn || strcmp(session.currentUser.role, "manager") != 0) {
        printf("Anda tidak memiliki izin untuk menjalankan perintah ini.\n");
        return;
    }

    if (userSet->count >= CAPACITY) {
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }

    char username[MAX_USERNAME], password[MAX_PASSWORD];

    printf("Username: ");
    scanf("%s", username);

    if (isUsernameTaken(userSet, username)) {
        printf("Username telah digunakan. Silakan coba lagi.\n");
        return;
    }

    printf("Password: ");
    scanf("%s", password);

    registerUser(userSet, username, password, "dokter");

    printf("Dokter %s berhasil ditambahkan!\n", username);
}

void F10_assignDokter(UserSet *userSet, RuanganList *ruanganList) {
    char username[MAX_USERNAME];
    char inputRuangan[10];
    int nomorRuangan;

    printf("Username: ");
    scanf("%s", username);
    printf("Ruangan: ");
    scanf("%s", inputRuangan);

    int idx = 0;
    int idxDokter = -1;
    while (idx < userSet->count && idxDokter == -1) {
        if (strcmp(userSet->data[idx].username, username) == 0 &&
            strcmp(userSet->data[idx].role, "Dokter") == 0) {
            idxDokter = idx;
        }
        idx++;
    }

    if (idxDokter == -1) {
        printf("Dokter dengan username %s tidak ditemukan!\n", username);
        return;
    }

    if (inputRuangan[0] != 'A' || strlen(inputRuangan) < 2) {
        printf("Format ruangan tidak valid!\n");
        return;
    }

    nomorRuangan = atoi(&inputRuangan[1]) - 1;

    if (nomorRuangan < 0 || nomorRuangan >= ruanganList->jumlahRuangan) {
        printf("Nomor ruangan di luar jangkauan!\n");
        return;
    }

    int ruanganDokter = -1;
    int i = 0;
    while (i < ruanganList->jumlahRuangan && ruanganDokter == -1) {
        if (strcmp(ruanganList->data[i].namaDokter, username) == 0) {
            ruanganDokter = i;
        }
        i++;
    }

    bool ruanganKosong = strcmp(ruanganList->data[nomorRuangan].namaDokter, "") == 0;

    if (ruanganKosong && ruanganDokter == -1) {
        strcpy(ruanganList->data[nomorRuangan].namaDokter, username);
        printf("Dokter %s berhasil diassign ke ruangan %s!\n", username, inputRuangan);
    } else if (!ruanganKosong && ruanganDokter == -1) {
        printf("Dokter %s sudah menempati ruangan %s!\n", ruanganList->data[nomorRuangan].namaDokter, inputRuangan);
        printf("Silakan cari ruangan lain untuk dokter %s.\n", username);
    } else if (ruanganKosong && ruanganDokter != -1) {
        printf("Dokter %s sudah diassign ke ruangan A%d!\n", username, ruanganDokter + 1);
    } else {
        printf("Dokter %s sudah menempati ruangan A%d!\n", username, ruanganDokter + 1);
        printf("Ruangan %s juga sudah ditempati dokter %s!\n", inputRuangan, ruanganList->data[nomorRuangan].namaDokter);
    }
}
