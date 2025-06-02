#include "logout.h"

// F03_logout
// Fungsi untuk logout user dari session yang sedang aktif.
void F03_logout(Session *session){
    // Jika saat ini sudah login, lakukan proses logout
    if (session->isLoggedIn){
        session->isLoggedIn = false; // Set status login menjadi false

        // Kosongkan seluruh data user pada session
        session->currentUser.username[0] = '\0';
        session->currentUser.password[0] = '\0';
        session->currentUser.role[0] = '\0';
        
        printf ("Sampai Jumpa!\n");
    }
    // Jika belum login, tampilkan pesan gagal logout
    else {
        printf ("Logout gagal!\n");
        printf ("Anda belum login, silahkan login terlebih dahulu sebelum melakukan logout\n");
    }
}
