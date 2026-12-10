#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "models.h"
#include <QString>
#include <QVector>

class FileHandler {
public:
    // Membaca semua lagu dari file teks
    static QVector<Lagu> muatSemuaLagu(const QString &pathFile);

    // Menyaring lagu sesuai genre ("Pop Indo", "Barat", "Jawa") lalu mengacak urutannya
    static QVector<Lagu> ambilSoalPerGenre(const QVector<Lagu> &semuaLagu, const QString &genre, int maksimalSoal = 10);
};

#endif // FILE_HANDLER_H