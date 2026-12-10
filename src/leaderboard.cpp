#include "leaderboard.h"
#include <QFile>
#include <QTextStream>
#include <algorithm>

bool Leaderboard::simpanSkor(const QString &pathFile, const Skor &skorBaru) {
    QFile file(pathFile);
    if (!file.open(QIODevice::Append | QIODevice::Text)) {
        return false;
    }

    QTextStream out(&file);
    // Bersihkan tanda koma jika pemain mengetik koma di namanya agar format CSV aman
    QString namaAman = skorBaru.nama;
    namaAman.replace(",", " ");

    out << namaAman << ","
        << skorBaru.mode << ","
        << skorBaru.genre << ","
        << skorBaru.nilai << "\n";

    file.close();
    return true;
}

QVector<Skor> Leaderboard::muatSemuaSkor(const QString &pathFile) {
    QVector<Skor> daftar;
    QFile file(pathFile);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return daftar;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString baris = in.readLine().trimmed();
        if (baris.isEmpty()) continue;

        QStringList kolom = baris.split(",");
        if (kolom.size() >= 4) {
            Skor s;
            s.nama  = kolom[0].trimmed();
            s.mode  = kolom[1].trimmed();
            s.genre = kolom[2].trimmed();
            s.nilai = kolom[3].trimmed().toInt();
            daftar.append(s);
        }
    }
    file.close();
    return daftar;
}

void Leaderboard::urutkanSkorTertinggi(QVector<Skor> &daftarSkor) {
    // Selection Sort (Descending: skor terbesar di urutan paling atas)
    int n = daftarSkor.size();
    for (int i = 0; i < n - 1; ++i) {
        int indeksMax = i;
        for (int j = i + 1; j < n; ++j) {
            if (daftarSkor[j].nilai > daftarSkor[indeksMax].nilai) {
                indeksMax = j;
            }
        }
        if (indeksMax != i) {
            std::swap(daftarSkor[i], daftarSkor[indeksMax]);
        }
    }
}

QVector<Skor> Leaderboard::cariPemain(const QVector<Skor> &daftarSkor, const QString &kataKunci) {
    if (kataKunci.trimmed().isEmpty()) {
        return daftarSkor;
    }

    QVector<Skor> hasilCari;
    // Linear Search berdasarkan nama pemain (tidak sensitif huruf besar/kecil)
    for (const Skor &s : daftarSkor) {
        if (s.nama.contains(kataKunci.trimmed(), Qt::CaseInsensitive)) {
            hasilCari.append(s);
        }
    }
    return hasilCari;
}