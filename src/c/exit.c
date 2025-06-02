#include "denah-rumah-sakit.h"

// Fungsi F18_exitProgram
// Men-set flag 'run' menjadi false agar program utama berhenti
void F18_exitProgram(bool *run) {
    *run = false; // Set flag utama loop ke false (agar program keluar dari while/run utama)
    printf("Anda telah keluar dari program.\n");
}
