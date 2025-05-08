#include <stdio.h>
#include <string.h>
#include "hospital.h"

void logout (Session *session){
    printf(">>> LOGOUT\n");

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