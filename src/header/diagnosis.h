#ifndef DIAGNOSIS_H
#define DIAGNOSIS_H

#include "ruangan.h"   // asumsi struct RuanganList dideklarasikan di sini
#include "user.h"      // asumsi struct Session, UserSet dideklarasikan di sini
#include "antrian.h"

void F11_diagnosis(Session session, RuanganList *ruanganList, UserSet *userSet);

#endif
