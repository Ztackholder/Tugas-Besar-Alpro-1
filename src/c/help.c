#include "help.h"

void F05_help(Session session) {
    if (!session.isLoggedIn)
    {
        printf("=========== HELP ===========\n");
        printf("\n");
        printf("Kamu belum login sebagai role apapun. Silahkan login terlebih dahulu.\n");
        printf("\n");
        printf("  1. LOGIN: Masuk ke dalam akun yang sudah terdaftar\n");
        printf("  2. LUPA_PASSWORD: Mengubah password akun yang sudah terdaftar\n");
        printf("  3. REGISTER_PASIEN: Membuat akun baru sebagai pasien\n");
        printf("  4. LIHAT_DENAH: Melihat denah rumah sakit\n");
        printf("  5. LIHAT_RUANGAN: Melihat daftar ruangan yang ada di rumah sakit\n");
        printf("\n");
    } else {
        if (strcmp(session.currentUser.role, "Manager") == 0)
        {
            printf("=========== HELP ===========\n");
            printf("\n");
            printf("Halo Manager %s. Kenapa kamu memanggil command HELP? Kan kamu manager, tapi\n", session.currentUser.username);
            printf("yasudahlah kamu pasti sedang kebingungan. Berikut adalah hal-hal yang dapat kamu lakukan\n");
            printf("sekarang:\n");
            printf("\n");
            printf("  1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("  2. TAMBAH_DOKTER: Mendaftarkan dokter baru ke sistem\n");
            printf("  3. ASSIGN_DOKTER: Melakukan assign ruangan ke dokter tertentu yang belum memiliki ruangan\n");
            printf("  4. LIHAT_DENAH: Melihat denah rumah sakit\n");
            printf("  5. LIHAT_RUANGAN: Melihat daftar ruangan yang ada di rumah sakit\n");
            printf("\n");
        } else if (strcmp(session.currentUser.role, "Dokter") == 0)
        {
            printf("=========== HELP ===========\n");
            printf("\n");
            printf("Halo Dokter %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut\n", session.currentUser.username);
            printf("adalah hal-hal yang dapat kamu lakukan sekarang:\n");
            printf("\n");
            printf("  1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("  2. LIHAT_DENAH: Melihat denah rumah sakit\n");
            printf("  3. LIHAT_RUANGAN: Melihat daftar ruangan yang ada di rumah sakit\n");
            printf("\n");
        } else
        {
            printf("=========== HELP ===========\n");
            printf("\n");
            printf("Selamat datang, %s. Kamu memanggil command HELP. Kamu pasti sedang kebingungan. Berikut\n", session.currentUser.username);
            printf("adalah hal-hal yang dapat kamu lakukan sekarang:\n");
            printf("\n");
            printf("  1. LOGOUT: Keluar dari akun yang sedang digunakan\n");
            printf("  2. LIHAT_DENAH: Melihat denah rumah sakit\n");
            printf("  3. LIHAT_RUANGAN: Melihat daftar ruangan yang ada di rumah sakit\n");
            printf("\n");
        }
    }
    printf("Footnote:\n");
    printf("  1. Untuk menggunakan aplikasi, silahkan masukkan nama fungsi yang terdaftar\n");
    printf("  2. Jangan lupa untuk memasukkan input yang valid\n");
}