#include "penawar.h"

// F17_penawar
// Fitur untuk mengeluarkan satu obat paling atas dari stack perut (seakan "memuntahkan" obat),
// kemudian obat dikembalikan ke inventory pasien.
void F17_penawar(StackPerut *perut, InventoryObat *inventory) {
    // Cek jika stack perut masih kosong
    if (perut->top == 0) {
        printf("Perut kosong!! Belum ada obat yang dimakan.\n");
        return;
    }

    // Pop obat dari stack perut (ambil yang paling atas)
    perut->top--;
    char obatKeluar[NAMA_OBAT_LEN];
    strcpy(obatKeluar, perut->namaObat[perut->top]);

    // Jika inventory belum penuh, masukkan obat kembali ke inventory
    if (inventory->jumlah < MAX_INVENTORY) {
        strcpy(inventory->namaObat[inventory->jumlah], obatKeluar);
        inventory->jumlah++;
    }
    printf("Uwekkk!!! %s keluar dan kembali ke inventory\n", obatKeluar);
}