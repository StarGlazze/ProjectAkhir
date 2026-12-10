#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMediaPlayer>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QTableWidget>
#include <QVector>
#include <QString>

#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
#include <QAudioOutput>
#endif

struct Lagu {
    QString genre, judul, penyanyi, opsiB, opsiC, opsiD, fileAudio;
};

struct Skor {
    QString nama;
    int nilai;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void putarLagu();
    void cekJawaban(int pilihan);
    void simpanSkor();

private:
    QMediaPlayer *player;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    QAudioOutput *audioOutput;
#endif

    QLabel *lblInfo;
    QPushButton *btnPlay;
    QPushButton *btnOpsi[4];
    QLineEdit *inputNama;
    QPushButton *btnSimpan;
    QTableWidget *tabelLeaderboard;

    Lagu soalAktif;
    int indexKunci = 0;
    int skorSementara = 0;
    QVector<Skor> daftarSkor;

    void muatSoal();
    void muatLeaderboard();
};

#endif // MAINWINDOW_H