#ifndef LEADERBOARD_H
#define LEADERBOARD_H

#include "models.h"
#include <QString>
#include <QVector>

class Leaderboard {
public:
    // Menyimpan 1 skor baru ke leaderboard.csv
    static bool simpanSkor(const QString &pathFile, const Skor &skorBaru);

    // Membaca seluruh riwayat skor dari leaderboard.csv
    static QVector<Skor> muatSemuaSkor(const QString &pathFile);

    // Mengurutkan skor dari tertinggi ke terendah (Bubble/Selection Sort)
    static void urutkanSkorTertinggi(QVector<Skor> &daftarSkor);

    // Mencari pemain berdasarkan kata kunci nama (Linear Search)
    static QVector<Skor> cariPemain(const QVector<Skor> &daftarSkor, const QString &kataKunci);
};

#endif // LEADERBOARD_H