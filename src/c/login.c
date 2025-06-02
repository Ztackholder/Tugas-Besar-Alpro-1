#include "login.h"

// F01_login
// Fungsi untuk login user. Melakukan validasi user & password, serta set status session jika login sukses.
void F01_login(UserSet *userSet, Session *session){
    int i = 0;
    bool found = false;

    // Cegah login ganda (harus logout dulu jika sudah login)
    if (session->isLoggedIn) {
        printf("Anda sudah login sebagai %s! Silakan LOGOUT terlebih dahulu\n", session->currentUser.username);
        return;
    }
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];

    // Input username dan password dari user
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);
    
    // Cari user di array userSet
    while (i < userSet->count && !found){
        // Cek apakah username atau password cocok (minimal salah satu, baru lanjut verifikasi)
        if (strcmp(username, userSet->data[i].username)==0 || strcmp(password, userSet->data[i].password)==0){
            // Jika username DAN password cocok, login berhasil
            if (strcmp(username, userSet->data[i].username)==0 && strcmp(password, userSet->data[i].password)==0){
                found = true;
                session->isLoggedIn = true;
                session->currentUser = userSet->data[i]; // Copy data user ke session
                // Salam berdasarkan role
                if (strcmp(userSet->data[i].role, "Manager")==0){
                    printf("Selamat pagi Manager %s!\n", username);
                }
                else if (strcmp(userSet->data[i].role, "Dokter")==0){
                    printf("Selamat pagi Dokter %s!\n", username);
                }
                else{
                    printf("Selamat pagi %s! Ada keluhan apa?\n", username);
                }
                return;
            }
            // Username cocok tapi password salah (atau sebaliknya)
            else{
                printf("Username atau password salah untuk pengguna bernama %s!\n", username);
                return;
            }
        }
        i++;
    }
    // Tidak ada user yang cocok dengan username input
    printf("Tidak ada Manager, Dokter, ataupun Pasien yang bernama %s!\n", username);
}
