#include "MainWindow.h"
#include "xcore.h"
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QFileInfo>
#include <QFile>
#include <QDir>
#include <QSharedPointer>
#include <QIcon>

static QString prettySize(qint64 bytes) {
    if (bytes >= 1024LL * 1024 * 1024) return QString::number(bytes / (1024.0 * 1024 * 1024), 'f', 2) + " Gio";
    if (bytes >= 1024LL * 1024) return QString::number(bytes / (1024.0 * 1024), 'f', 1) + " Mio";
    return QString::number(bytes) + " octets";
}
MainWindow::MainWindow() {
    setWindowTitle("X-Emulateur V4");
    setWindowIcon(QIcon(":/branding/app-icon.png"));
    resize(1180, 760);
    setMinimumSize(850, 560);
    setStyleSheet(R"(
      QWidget { background:#0b0b12; color:#f4f2ff; font-family:'Noto Sans'; font-size:14px; }
      QLabel#muted { color:#a6a3b8; } QPushButton { background:#201d32; border:1px solid #514174; border-radius:10px; padding:11px 16px; text-align:left; }
      QPushButton:hover { background:#342957; border-color:#9b7bff; }
      QPushButton#primary { background:#7654dc; border:0; font-weight:700; }
      QLineEdit,QListWidget { background:#151421; border:1px solid #302b43; border-radius:10px; padding:10px; }
      QListWidget::item { padding:13px; border-radius:7px; } QListWidget::item:selected { background:#342957; }
    )");
    auto *central = new QWidget(this);
    auto *layout = new QHBoxLayout(central);
    auto *sidebar = new QVBoxLayout;
    auto *brand = new QLabel("<h1 style='color:#a78bfa'>✦ X-EMULATEUR</h1><span style='color:#38bdf8'>PLAY YOUR PSP LIBRARY</span>");
    sidebar->addWidget(brand);
    auto *status = new QLabel("ÉDITION PC  •  V4 STABLE"); status->setObjectName("muted"); sidebar->addWidget(status);
    auto *import = new QPushButton("＋  Importer un jeu"); import->setObjectName("primary");
    auto *remove = new QPushButton("Retirer de la bibliothèque");
    auto *details = new QPushButton("Informations du fichier");
    auto *settings = new QPushButton("Paramètres");
    sidebar->addSpacing(22); sidebar->addWidget(import); sidebar->addWidget(remove); sidebar->addWidget(details); sidebar->addWidget(settings); sidebar->addStretch();
    auto *notice = new QLabel("Moteur PSP : non intégré\nLes jeux peuvent être catalogués,\nmais pas encore exécutés.");
    notice->setObjectName("muted"); notice->setWordWrap(true); sidebar->addWidget(notice);
    auto *content = new QVBoxLayout;
    auto *title = new QLabel("<h1>Bibliothèque</h1><span style='color:#a6a3b8'>Votre collection PSP, au même endroit.</span>");
    content->addWidget(title);
    auto *search = new QLineEdit; search->setPlaceholderText("Rechercher dans la bibliothèque…"); content->addWidget(search);
    auto *list = new QListWidget; content->addWidget(list, 1);
    auto *footer = new QLabel("Formats reconnus : ISO · CSO · PBP     |     Aucun jeu ni firmware fourni");
    footer->setObjectName("muted"); content->addWidget(footer);
    layout->addLayout(sidebar, 1); layout->addLayout(content, 3); setCentralWidget(central);

    auto games = QSharedPointer<QStringList>::create();
    auto store = QSharedPointer<QSettings>::create("XEmulateur", "XEmulateurV4");
    *games = store->value("library/files").toStringList();
    auto refresh = [list, games]() {
        list->clear();
        for (const auto &path : *games) {
            QFileInfo info(path);
            if (info.exists()) list->addItem(info.completeBaseName() + "   ·   " + info.suffix().toUpper() + "   ·   " + prettySize(info.size()));
        }
    };
    refresh();
    connect(import, &QPushButton::clicked, this, [this, games, store, refresh]() {
        const auto files = QFileDialog::getOpenFileNames(this, "Importer des jeux PSP", QDir::homePath(), "Jeux PSP (*.iso *.cso *.pbp)");
        QStringList rejected;
        for (const auto &path : files) {
            xemu::Core validator;
            if (validator.LoadGame(path.toStdString())) {
                if (!games->contains(path)) games->append(path);
            } else {
                rejected.append(QFileInfo(path).fileName() + " : " + QString::fromStdString(validator.lastError()));
            }
        }
        store->setValue("library/files", *games); refresh();
        if (!rejected.isEmpty()) QMessageBox::warning(this, "Fichiers ignorés", rejected.join("\n"));
    });
    connect(remove, &QPushButton::clicked, this, [list, games, store, refresh]() {
        const int row = list->currentRow(); if (row < 0 || row >= games->size()) return;
        games->removeAt(row); store->setValue("library/files", *games); refresh();
    });
    connect(details, &QPushButton::clicked, this, [this, list, games]() {
        const int row = list->currentRow(); if (row < 0 || row >= games->size()) return;
        QFileInfo info(games->at(row));
        QMessageBox::information(this, "Détails du jeu", info.fileName() + "\nFormat : " + info.suffix().toUpper() + "\nTaille : " + prettySize(info.size()) + "\n\nL'émulation n'est pas disponible : moteur PSP non intégré.");
    });
    connect(search, &QLineEdit::textChanged, this, [list](const QString &query) {
        for (int i = 0; i < list->count(); ++i) list->item(i)->setHidden(!list->item(i)->text().contains(query, Qt::CaseInsensitive));
    });
    connect(settings, &QPushButton::clicked, this, [this]() {
        QMessageBox::information(this, "État du projet", "Interface PC Qt6 et bibliothèque locale actives.\nRendu PSP, audio, commandes moteur et sauvegardes d'état : indisponibles tant que PPSSPP n'est pas intégré.");
    });
}
