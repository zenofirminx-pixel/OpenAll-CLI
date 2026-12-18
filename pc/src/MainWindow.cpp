#include "MainWindow.h"
#include "xcore.h"
#include <QWidget>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QListWidget>
#include <QFileDialog>
#include <QMessageBox>
#include <QSettings>
#include <QFileInfo>
#include <QDir>
#include <QSharedPointer>
#include <QIcon>
#include <QFrame>
#include <QDialog>
#include <QComboBox>
#include <QSpinBox>
#include <QFormLayout>
#include <QStackedWidget>

static QString prettySize(qint64 bytes) {
    if (bytes >= 1024LL*1024*1024) return QString::number(bytes/(1024.0*1024*1024),'f',2)+" Gio";
    if (bytes >= 1024LL*1024) return QString::number(bytes/(1024.0*1024),'f',1)+" Mio";
    return QString::number(bytes)+" octets";
}
static QLabel *heading(const QString &text, QWidget *parent=nullptr) {
    auto *label=new QLabel(text,parent); label->setStyleSheet("font-size:25px;font-weight:800;color:#F5F9FF;"); return label;
}
MainWindow::MainWindow() {
    setWindowTitle("X PSP — PlayStation Portable Emulator");
    setWindowIcon(QIcon(":/branding/app-icon.png"));
    resize(1320,820); setMinimumSize(980,650);
    setStyleSheet(R"(
      QWidget { background:#020B1B; color:#F2F7FF; font-family:'Noto Sans','Segoe UI'; font-size:13px; }
      QLabel#muted { color:#9FB1CC; } QLabel#eyebrow { color:#20B9FF; font-size:10px; font-weight:800; letter-spacing:2px; }
      QPushButton { background:#102342; border:1px solid #1D3D68; border-radius:11px; padding:11px 15px; color:#EAF4FF; text-align:left; }
      QPushButton:hover { background:#15345D; border-color:#168BFF; }
      QPushButton#primary { background:#087BFF; border:0; color:white; font-weight:800; }
      QPushButton#primary:hover { background:#1595FF; }
      QPushButton#nav { background:transparent; border:0; padding:13px 14px; color:#AFC1D9; }
      QPushButton#nav:checked { background:#102D55; color:#31B9FF; border:1px solid #174B83; }
      QLineEdit,QListWidget,QComboBox,QSpinBox { background:#0B1830; border:1px solid #1B3559; border-radius:10px; padding:10px; color:#F2F7FF; }
      QListWidget::item { padding:13px; border-radius:8px; } QListWidget::item:selected { background:#123C70; }
      QFrame#card { background:#0B1830; border:1px solid #17365D; border-radius:17px; }
    )");
    auto *central=new QWidget(this); auto *root=new QHBoxLayout(central); root->setContentsMargins(16,16,16,16); root->setSpacing(16);
    auto *sidebar=new QFrame; sidebar->setObjectName("card"); sidebar->setFixedWidth(225);
    auto *side=new QVBoxLayout(sidebar); side->setContentsMargins(17,20,17,17); side->setSpacing(10);
    auto *brand=new QLabel("<span style='font-size:30px;font-weight:900;color:white'>X</span> <span style='font-size:25px;font-weight:900;color:#168BFF'>PSP</span>");
    side->addWidget(brand); auto *sub=new QLabel("PLAYSTATION PORTABLE EMULATOR"); sub->setObjectName("eyebrow"); side->addWidget(sub); side->addSpacing(22);
    auto *navHome=new QPushButton("⌂   Accueil"); auto *navLibrary=new QPushButton("▦   Bibliothèque");
    auto *navFav=new QPushButton("♡   Favoris"); auto *navSettings=new QPushButton("⚙   Paramètres");
    for(auto *b:{navHome,navLibrary,navFav,navSettings}) { b->setObjectName("nav"); b->setCheckable(true); side->addWidget(b); }
    navHome->setChecked(true); side->addStretch();
    auto *status=new QLabel("MOTEUR PSP"); status->setObjectName("eyebrow"); side->addWidget(status);
    auto *notice=new QLabel("PPSSPP n'est pas encore intégré.\nLa bibliothèque et les réglages d'interface sont disponibles."); notice->setObjectName("muted"); notice->setWordWrap(true); side->addWidget(notice);
    auto *main=new QWidget; auto *content=new QVBoxLayout(main); content->setContentsMargins(8,4,8,4); content->setSpacing(14);
    auto *top=new QHBoxLayout; auto *titleBox=new QVBoxLayout; titleBox->addWidget(heading("Votre univers PSP")); auto *caption=new QLabel("Retrouvez et organisez votre collection."); caption->setObjectName("muted"); titleBox->addWidget(caption); top->addLayout(titleBox); top->addStretch();
    auto *import=new QPushButton("＋  Importer un jeu"); import->setObjectName("primary"); top->addWidget(import); content->addLayout(top);
    auto *hero=new QFrame; hero->setObjectName("card"); auto *heroLay=new QHBoxLayout(hero); heroLay->setContentsMargins(24,20,24,20);
    auto *heroText=new QVBoxLayout; auto *eyebrow=new QLabel("X PSP  •  ÉMULATION PORTABLE"); eyebrow->setObjectName("eyebrow"); heroText->addWidget(eyebrow);
    auto *heroTitle=new QLabel("Votre bibliothèque,\nvotre expérience."); heroTitle->setStyleSheet("font-size:27px;font-weight:900;color:white;"); heroText->addWidget(heroTitle);
    auto *heroSub=new QLabel("Importez vos fichiers ISO, CSO et PBP pour les retrouver dans un espace unique."); heroSub->setObjectName("muted"); heroSub->setWordWrap(true); heroText->addWidget(heroSub);
    heroLay->addLayout(heroText,1); auto *heroX=new QLabel("X"); heroX->setStyleSheet("font-size:96px;font-weight:900;color:#087BFF;"); heroLay->addWidget(heroX); content->addWidget(hero);
    auto *section=new QHBoxLayout; auto *sectionTitle=heading("Bibliothèque"); section->addWidget(sectionTitle); section->addStretch(); auto *search=new QLineEdit; search->setPlaceholderText("⌕  Rechercher un jeu…"); search->setFixedWidth(290); section->addWidget(search); content->addLayout(section);
    auto *list=new QListWidget; list->setViewMode(QListView::IconMode); list->setResizeMode(QListView::Adjust); list->setMovement(QListView::Static); list->setSpacing(10); list->setGridSize(QSize(230,95)); content->addWidget(list,1);
    auto *footer=new QLabel("ISO  •  CSO  •  PBP     |     Aucun jeu ni firmware propriétaire fourni"); footer->setObjectName("muted"); content->addWidget(footer);
    root->addWidget(sidebar); root->addWidget(main,1); setCentralWidget(central);
    auto games=QSharedPointer<QStringList>::create(); auto store=QSharedPointer<QSettings>::create("XPSP","XPSP");
    *games=store->value("library/files").toStringList();
    auto refresh=[list,games](){ list->clear(); for(const auto &path:*games){ QFileInfo f(path); if(!f.exists()) continue; auto *item=new QListWidgetItem(QString("🎮  %1\n%2  •  %3").arg(f.completeBaseName(),f.suffix().toUpper(),prettySize(f.size()))); item->setData(Qt::UserRole,path); list->addItem(item); } };
    refresh();
    connect(import,&QPushButton::clicked,this,[this,games,store,refresh](){ auto files=QFileDialog::getOpenFileNames(this,"Importer des jeux PSP",QDir::homePath(),"Jeux PSP (*.iso *.cso *.pbp)"); QStringList rejected; for(const auto &path:files){ xemu::Core validator; if(validator.LoadGame(path.toStdString())) { if(!games->contains(path)) games->append(path); } else rejected<<QFileInfo(path).fileName()+" : "+QString::fromStdString(validator.lastError()); } store->setValue("library/files",*games); refresh(); if(!rejected.isEmpty()) QMessageBox::warning(this,"Fichiers ignorés",rejected.join("\n")); });
    connect(search,&QLineEdit::textChanged,this,[list](const QString &q){for(int i=0;i<list->count();++i) list->item(i)->setHidden(!list->item(i)->text().contains(q,Qt::CaseInsensitive));});
    connect(list,&QListWidget::itemDoubleClicked,this,[this](QListWidgetItem *item){QFileInfo f(item->data(Qt::UserRole).toString()); QMessageBox::information(this,"Détails du jeu",QString("%1\nFormat : %2\nTaille : %3\n\nLe lancement sera disponible après intégration du moteur PPSSPP.").arg(f.fileName(),f.suffix().toUpper(),prettySize(f.size())));});
    connect(navHome,&QPushButton::clicked,this,[navHome,navLibrary,navFav,navSettings](){navHome->setChecked(true);navLibrary->setChecked(false);navFav->setChecked(false);navSettings->setChecked(false);});
    connect(navLibrary,&QPushButton::clicked,this,[navHome,navLibrary,navFav,navSettings](){navHome->setChecked(false);navLibrary->setChecked(true);navFav->setChecked(false);navSettings->setChecked(false);});
    connect(navFav,&QPushButton::clicked,this,[navHome,navLibrary,navFav,navSettings,this](){navHome->setChecked(false);navLibrary->setChecked(false);navFav->setChecked(true);navSettings->setChecked(false);QMessageBox::information(this,"Favoris","Ajoutez la gestion des favoris dans une prochaine étape.");});
    connect(navSettings,&QPushButton::clicked,this,[navHome,navLibrary,navFav,navSettings,this](){
        navHome->setChecked(false);navLibrary->setChecked(false);navFav->setChecked(false);navSettings->setChecked(true);
        QDialog dialog(this); dialog.setWindowTitle("Paramètres — X PSP"); dialog.resize(440,330); auto *v=new QVBoxLayout(&dialog); v->addWidget(heading("Paramètres"));
        auto *form=new QFormLayout; auto *language=new QComboBox; language->addItems({"Français","English","Español","Português"}); auto *resolution=new QComboBox; resolution->addItems({"Automatique","1x PSP","2x","3x","4x"}); auto *renderer=new QComboBox; renderer->addItems({"Automatique","Vulkan","OpenGL"}); auto *version=new QLineEdit("1.0.0"); form->addRow("Langue",language); form->addRow("Résolution",resolution); form->addRow("Rendu graphique",renderer); form->addRow("Version",version); v->addLayout(form);
        auto *engine=new QLabel("État du moteur : PPSSPP non intégré"); engine->setObjectName("muted"); v->addWidget(engine); auto *close=new QPushButton("Fermer"); close->setObjectName("primary"); v->addWidget(close); QObject::connect(close,&QPushButton::clicked,&dialog,&QDialog::accept); dialog.exec();
    });
}
