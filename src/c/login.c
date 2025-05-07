#include <stdio.h>
#include <string.h>
#include "hospital.h"

void login (UserSet *userSet, Session *session){
    session->isLoggedIn = false;
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    
    printf(">>> LOGIN\n");
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    
    for (int i=0; i<userSet->count; i++){
        if (strcmp(username, userSet->data[i].username)==0){
            if (strcmp(password, userSet->data[i].password)==0){
                session->isLoggedIn = true;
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
    }
    //Kasus 4: Tidak ada username yang terdaftar
    printf("Tidak ada Manager, Dokter, ataupun Pasien yang bernama %s!\n", username);
}

