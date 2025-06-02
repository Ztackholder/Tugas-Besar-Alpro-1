#include "register-pasien.h"
#include "utils.h"

// F02_registerPasien
// Fungsi untuk registrasi akun pasien baru, cek ketersediaan username, tambah ke userSet
void F02_registerPasien(UserSet *userSet){
    
    // Cek jika kapasitas sudah penuh
    if (userSet->count >= CAPACITY){
        printf("Jumlah maksimal user telah tercapai.\n");
        return;
    }
    
    char username[MAX_USERNAME];
    char password[MAX_PASSWORD];
    
    // Input username dan password baru dari user
    printf("Username: ");
    scanf("%s", username);
    printf("Password: ");
    scanf("%s", password);

    // Cek jika username sudah digunakan
    if (isUsernameTaken(userSet, username)){
        printf("Registrasi gagal! Pasien dengan nama %s sudah terdaftar.\n", username);
        return;
    }

    // Ambil id user berikutnya (otomatis = id user terakhir + 1)
    int id = userSet->data[userSet->count-1].id + 1;

    // Daftarkan user baru dengan role Pasien, dan penyakit "-"
    registerUser(userSet, id, username, password, "Pasien", "-");
    printf("Pasien %s berhasil ditambahkan!\n", username);
}
