#include <stdio.h>
#include "hospital.h"

void RegisterPasien (UserSet *userSet, Session *session){
    session->isLoggedIn = false;
    
    if (userSet->count >= CAPACITY){
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    
    printf(">>> REGISTER\n");
    printf("Username: ");
    scanf("%s", username);
    if (isUsernameTaken(userSet, username)){
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        return;
    }
    printf("Password: ");
    scanf("%s", password);
    registerUser(userSet, username, password, "Pasien");
    printf("Pasien %s berhasil ditambahkan!", username);
}
