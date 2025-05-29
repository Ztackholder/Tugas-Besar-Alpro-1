#ifndef PULANG_H
#define PULANG_H

#include "penyakit.h"  // pastikan deklarasi peta mapping
#include "user.h"      // untuk UserSet
#include "antrian.h"   // untuk shift antrian
#include "ruangan.h"   // untuk ruangan
#include "obat.h"      // untuk inventory/perut

void F13_pulangDok(Session session, UserSet *userSet, InventoryObat *inventorySet, StackPerut *perutSet, PenyakitObatMap *peta, int jumlahPenyakit, RuanganList *ruanganList, DokterQueueMap *map, int jumlahDokter);

#endif