#include "file_handler.h"
#include <QFile>
#include <QTextStream>
#include <QRandomGenerator>
#include <algorithm>

QVector<Lagu> FileHandler::muatSemuaLagu(const QString &pathFile) {
    QVector<Lagu> hasil;
    QFile file(pathFile);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return hasil;
    }

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString baris = in.readLine().trimmed();
        if (baris.isEmpty() || baris.startsWith("#")) continue;

        // Format: Genre|Judul|Penyanyi|OpsiB|OpsiC|OpsiD|NamaFile.mp3
        QStringList kolom = baris.split("|");
        if (kolom.size() >= 7) {
            Lagu l;
            l.genre     = kolom[0].trimmed();
            l.judul     = kolom[1].trimmed();
            l.penyanyi  = kolom[2].trimmed();
            l.opsiB     = kolom[3].trimmed();
            l.opsiC     = kolom[4].trimmed();
            l.opsiD     = kolom[5].trimmed();
            l.fileAudio = kolom[6].trimmed();
            hasil.append(l);
        }
    }
    file.close();
    return hasil;
}

QVector<Lagu> FileHandler::ambilSoalPerGenre(const QVector<Lagu> &semuaLagu, const QString &genre, int maksimalSoal) {
    QVector<Lagu> terfilter;

    // 1. Filter lagu berdasarkan genre yang dipilih pemain
    for (const Lagu &l : semuaLagu) {
        if (l.genre.compare(genre, Qt::CaseInsensitive) == 0) {
            terfilter.append(l);
        }
    }

    // 2. Acak urutan soal menggunakan Fisher-Yates shuffle
    for (int i = terfilter.size() - 1; i > 0; --i) {
        int j = QRandomGenerator::global()->bounded(i + 1);
        std::swap(terfilter[i], terfilter[j]);
    }

    // 3. Ambil maksimal 10 soal (atau sebanyak lagu yang tersedia jika < 10)
    if (terfilter.size() > maksimalSoal) {
        terfilter.resize(maksimalSoal);
    }

    return terfilter;
}