#ifndef MODELS_H
#define MODELS_H

#include <QString>
#include <QVector>

// 1. Struct untuk menyimpan 1 paket soal lagu
struct Lagu {
    QString genre;       // "Pop Indo", "Barat", atau "Jawa"
    QString judul;       // Jawaban benar (Opsi A sebelum diacak)
    QString penyanyi;
    QString opsiB;
    QString opsiC;
    QString opsiD;
    QString fileAudio;   // Nama file di assets/audio/, misal: "blindinglights.mp3"
};

// 2. Struct untuk data pemain aktif (dipakai juga dengan Pointer untuk 1v1)
struct Pemain {
    QString nama;
    int skor = 0;
    int nyawa = 3;
    int combo = 0;       // Hitungan jawaban benar beruntun (untuk rekursi)
};

// 3. Struct untuk menyimpan riwayat ke leaderboard.csv
struct Skor {
    QString nama;
    QString mode;        // "Solo" atau "1v1"
    QString genre;       // Genre yang dimainkan
    int nilai = 0;
};

#endif // MODELS_H