#include "minum-obat.h"

// F16_minumObat
// Fitur untuk meminum obat dari inventory dan menambahkannya ke stack perut pasien
void F16_minumObat(InventoryObat *inventory, StackPerut *perut) {
    printf("============ DAFTAR OBAT ============\n");
    // Tampilkan daftar obat yang tersedia di inventory pasien
    for (int i = 0; i < inventory->jumlah; i++) {
        printf("%d. %s\n", i + 1, inventory->namaObat[i]);
    }
    // Jika inventory kosong, beri pesan dan return
    if (inventory->jumlah == 0) {
        printf("Tidak ada obat di inventory.\n");
        return;
    }

    // Input pilihan user untuk meminum obat
    printf("Pilih obat untuk diminum: ");
    int pilihan;
    scanf("%d", &pilihan);

    // Validasi input pilihan obat
    if (pilihan < 1 || pilihan > inventory->jumlah) {
        printf("Pilihan nomor tidak tersedia!\n");
        return;
    }

    // Cek apakah stack perut masih muat/tidak penuh
    if (perut->top < MAX_PERUT) {
        // Masukkan nama obat ke stack perut (push)
        strcpy(perut->namaObat[perut->top], inventory->namaObat[pilihan-1]);
        perut->top++;
        printf("GLEKGLEKGLEK... %s berhasil diminum!!!\n", inventory->namaObat[pilihan-1]);
        // Hapus obat dari inventory (geser semua setelahnya ke kiri)
        for (int i = pilihan - 1; i < inventory->jumlah - 1; i++) {
            strcpy(inventory->namaObat[i], inventory->namaObat[i+1]);
        }
        inventory->jumlah--;
    } else {
        // Jika stack perut sudah penuh
        printf("Perut sudah penuh! Tidak bisa minum obat lagi.\n");
    }
}