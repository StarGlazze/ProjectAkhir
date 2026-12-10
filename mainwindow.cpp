#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFile>
#include <QTextStream>
#include <QUrl>
#include <QCoreApplication>
#include <QMessageBox>
#include <algorithm>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("GuessTheBeat - Tes 1 Babak");
    resize(450, 520);

    // Tema Modern Dark Arcade (QSS / CSS-nya Qt)
    this->setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #121218;
            color: #FFFFFF;
            font-family: 'Segoe UI', sans-serif;
            font-size: 14px;
        }
        QLabel {
            color: #E2E8F0;
            padding: 8px;
        }
        QPushButton {
            background-color: #1E1E2E;
            color: #FFFFFF;
            border: 2px solid #3B3B54;
            border-radius: 10px;
            padding: 12px;
            font-weight: bold;
            text-align: left;
        }
        QPushButton:hover {
            background-color: #2A2A40;
            border-color: #7C3AED;
        }
        QPushButton:pressed {
            background-color: #6D28D9;
        }
        QLineEdit {
            background-color: #1E1E2E;
            border: 2px solid #3B3B54;
            border-radius: 8px;
            padding: 10px;
            color: #FFFFFF;
        }
        QLineEdit:focus {
            border-color: #10B981;
        }
        QTableWidget {
            background-color: #181824;
            border: 1px solid #2E2E42;
            border-radius: 8px;
            gridline-color: #2E2E42;
        }
        QHeaderView::section {
            background-color: #252538;
            color: #A78BFA;
            padding: 8px;
            border: none;
            font-weight: bold;
        }
    )");


    // 1. Setup Audio Player
    player = new QMediaPlayer(this);
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    audioOutput = new QAudioOutput(this);
    player->setAudioOutput(audioOutput);
    audioOutput->setVolume(0.8);
#else
    player->setVolume(80);
#endif

    // 2. Setup Tampilan UI Sederhana
    QWidget *central = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(central);

    lblInfo = new QLabel("Tekan 'Putar Lagu' lalu tebak judulnya!", this);
    lblInfo->setStyleSheet("font-size: 15px; font-weight: bold;");
    layout->addWidget(lblInfo);

    btnPlay = new QPushButton("▶ Putar Lagu", this);
    btnPlay->setStyleSheet("background-color: #10B981; color: #090D16; border: none; border-radius: 10px; padding: 12px; font-weight: bold; text-align: center;");
    layout->addWidget(btnPlay);

    // 4 Tombol Pilihan Jawaban
    for (int i = 0; i < 4; i++) {
        btnOpsi[i] = new QPushButton("-", this);
        layout->addWidget(btnOpsi[i]);
        connect(btnOpsi[i], &QPushButton::clicked, this, [=]() { cekJawaban(i); });
    }

    // Input Nama & Simpan Skor
    QHBoxLayout *rowSimpan = new QHBoxLayout();
    inputNama = new QLineEdit(this);
    inputNama->setPlaceholderText("Ketik namamu...");
    btnSimpan = new QPushButton("Simpan ke Leaderboard", this);
    rowSimpan->addWidget(inputNama);
    rowSimpan->addWidget(btnSimpan);
    layout->addLayout(rowSimpan);

    // Tabel Leaderboard
    tabelLeaderboard = new QTableWidget(0, 2, this);
    tabelLeaderboard->setHorizontalHeaderLabels({"Nama Pemain", "Skor"});
    layout->addWidget(tabelLeaderboard);

    setCentralWidget(central);

    // 3. Hubungkan Tombol & Muat Data
    connect(btnPlay, &QPushButton::clicked, this, &MainWindow::putarLagu);
    connect(btnSimpan, &QPushButton::clicked, this, &MainWindow::simpanSkor);

    muatSoal();
    muatLeaderboard();
}

MainWindow::~MainWindow() {}

void MainWindow::muatSoal() {
    QString path = QCoreApplication::applicationDirPath() + "/assets/daftar_lagu.txt";
    QFile file(path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        QString line = in.readLine();
        QStringList data = line.split("|");
        if (data.size() >= 7) {
            soalAktif = {data[0], data[1], data[2], data[3], data[4], data[5], data[6].trimmed()};
            // Kunci ditaruh di tombol pertama (A) untuk tes awal
            indexKunci = 0;
            btnOpsi[0]->setText("A. " + soalAktif.judul + " - " + soalAktif.penyanyi);
            btnOpsi[1]->setText("B. " + soalAktif.opsiB);
            btnOpsi[2]->setText("C. " + soalAktif.opsiC);
            btnOpsi[3]->setText("D. " + soalAktif.opsiD);
        }
        file.close();
    } else {
        lblInfo->setText("Gagal buka daftar_lagu.txt!");
    }
}

void MainWindow::putarLagu() {
    QString audioPath = QCoreApplication::applicationDirPath() + "/assets/audio/" + soalAktif.fileAudio;
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    player->setSource(QUrl::fromLocalFile(audioPath));
#else
    player->setMedia(QUrl::fromLocalFile(audioPath));
#endif
    player->play();
    lblInfo->setText("Memutar: " + soalAktif.fileAudio);
}

void MainWindow::cekJawaban(int pilihan) {
    player->stop();
    if (pilihan == indexKunci) {
        skorSementara = 100;
        QMessageBox::information(this, "Benar!", "Jawaban tepat! Skor kamu: 100");
    } else {
        skorSementara = 0;
        QMessageBox::warning(this, "Salah!", "Kurang tepat! Skor kamu: 0");
    }
}

void MainWindow::simpanSkor() {
    QString nama = inputNama->text().trimmed();
    if (nama.isEmpty()) return;

    // Simpan ke CSV
    QString path = QCoreApplication::applicationDirPath() + "/assets/leaderboard.csv";
    QFile file(path);
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << nama << "," << skorSementara << "\n";
        file.close();
    }

    inputNama->clear();
    muatLeaderboard();
}

void MainWindow::muatLeaderboard() {
    daftarSkor.clear();
    QString path = QCoreApplication::applicationDirPath() + "/assets/leaderboard.csv";
    QFile file(path);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&file);
        while (!in.atEnd()) {
            QStringList col = in.readLine().split(",");
            if (col.size() >= 2) {
                daftarSkor.append({col[0], col[1].toInt()});
            }
        }
        file.close();
    }

    // Sorting skor tertinggi ke terendah
    std::sort(daftarSkor.begin(), daftarSkor.end(), [](const Skor &a, const Skor &b) {
        return a.nilai > b.nilai;
    });

    // Tampilkan ke tabel
    tabelLeaderboard->setRowCount(daftarSkor.size());
    for (int i = 0; i < daftarSkor.size(); i++) {
        tabelLeaderboard->setItem(i, 0, new QTableWidgetItem(daftarSkor[i].nama));
        tabelLeaderboard->setItem(i, 1, new QTableWidgetItem(QString::number(daftarSkor[i].nilai)));
    }
}