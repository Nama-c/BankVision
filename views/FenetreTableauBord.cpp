#include "FenetreTableauBord.h"
#include <QGraphicsDropShadowEffect>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QFrame>
#include <QStackedWidget>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QScrollArea>

FenetreTableauBord::FenetreTableauBord(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
}

void FenetreTableauBord::setupUI()
{
    resize(1400,850);

    setWindowTitle("BankVision");

    QWidget *central = new QWidget;
    setCentralWidget(central);

    QHBoxLayout *mainLayout = new QHBoxLayout(central);
    mainLayout->setContentsMargins(0,0,0,0);
    mainLayout->setSpacing(0);

    //////////////////////////////////////////////////////
    /// SIDEBAR
    //////////////////////////////////////////////////////

    QFrame *sidebar = new QFrame;

    sidebar->setFixedWidth(260);

    sidebar->setStyleSheet(R"(

        background:#0F2245;
        color:white;

    )");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);

    sideLayout->setContentsMargins(20,20,20,20);

    QLabel *logo = new QLabel("🏦 BankVision");

    logo->setStyleSheet(R"(

        font-size:28px;
        font-weight:bold;
        color:white;

    )");

    sideLayout->addWidget(logo);

    sideLayout->addSpacing(40);

    QStringList menus{

        "📊 Tableau de bord",
        "💳 Comptes",
        "👤 Clients",
        "💸 Transactions",
        "🔄 Virements",
        "💰 Dépôts",
        "🏧 Retraits",
        "📄 Rapports",
        "⚙ Paramètres"

    };

    for(QString texte : menus)
    {
        QPushButton *btn = new QPushButton(texte);

        btn->setCursor(Qt::PointingHandCursor);

        btn->setMinimumHeight(45);

        btn->setStyleSheet(R"(

            QPushButton{

                background:transparent;
                color:white;
                text-align:left;
                border:none;
                border-radius:10px;
                padding-left:15px;
                font-size:16px;

            }

            QPushButton:hover{

                background:#1D4ED8;

            }

        )");

        sideLayout->addWidget(btn);
    }

    sideLayout->addStretch();

    QLabel *admin = new QLabel("👤 Admin");

    admin->setStyleSheet("font-size:18px;font-weight:bold;");

    sideLayout->addWidget(admin);

    //////////////////////////////////////////////////////
    /// CONTENU
    //////////////////////////////////////////////////////

    QWidget *page = new QWidget;

    page->setStyleSheet("background:#f8f9fa;");

    QVBoxLayout *content = new QVBoxLayout(page);

    content->setContentsMargins(30,25,30,25);

    //////////////////////////////////////////////////////
    /// TOP BAR
    //////////////////////////////////////////////////////

    QHBoxLayout *top = new QHBoxLayout;

    QLabel *titre = new QLabel("Tableau de bord");

    titre->setStyleSheet(R"(

        font-size:30px;
        font-weight:bold;
        color:#0F172A;

    )");

    top->addWidget(titre);

    top->addStretch();

    QLineEdit *search = new QLineEdit;

    search->setPlaceholderText("Rechercher...");

    search->setFixedWidth(300);

    search->setStyleSheet(R"(

        background:white;
        border-radius:12px;
        border:1px solid #D1D5DB;
        padding:10px;
        color:black;

    )");

    top->addWidget(search);

    QPushButton *notif = new QPushButton("🔔");
    notif->setFixedSize(42,42);

    notif->setStyleSheet(R"(

    QPushButton{

    background:white;
    border:none;
    border-radius:21px;
    font-size:18px;

    }

    QPushButton:hover{

    background:#ECEFF3;

    }

    )");

    top->addSpacing(10);

    top->addWidget(notif);

    QLabel *profil = new QLabel("👤 Admin");

    profil->setStyleSheet(R"(

    font-size:17px;
    font-weight:bold;
    color:black;

    )");

    top->addSpacing(15);

    top->addWidget(profil);

    content->addLayout(top);

    //////////////////////////////////////////////////////
    /// BIENVENUE
    //////////////////////////////////////////////////////

    QLabel *welcome = new QLabel("Bienvenue, Admin 👋");

    welcome->setStyleSheet(R"(

        font-size:32px;
        font-weight:bold;
        color:black;

    )");

    content->addSpacing(20);

    content->addWidget(welcome);

    QLabel *txt = new QLabel("Voici un aperçu de votre banque aujourd'hui.");

    txt->setStyleSheet("font-size:16px;color:gray;");

    content->addWidget(txt);

    //////////////////////////////////////////////////////
    /// CARTES
    //////////////////////////////////////////////////////

    QHBoxLayout *cards = new QHBoxLayout;

    QStringList titres{

        "Solde total",
        "Clients",
        "Transactions",
        "Dépôts"

    };

    QStringList valeurs{

        "12 450 000 FCFA",
        "1248",
        "326",
        "4 560 000 FCFA"

    };

    for(int i=0;i<4;i++)
    {
        QFrame *card = new QFrame;
        QGraphicsDropShadowEffect *shadow = new QGraphicsDropShadowEffect;

        shadow->setBlurRadius(18);
        shadow->setOffset(0,4);
        shadow->setColor(QColor(0,0,0,25));

        card->setGraphicsEffect(shadow);
        card->setMinimumHeight(150);

        card->setStyleSheet(R"(

            background:white;
            border-radius:18px;

        )");

        QVBoxLayout *v = new QVBoxLayout(card);

        QLabel *t = new QLabel(titres[i]);

        t->setStyleSheet("color:gray;font-size:16px;");

        QLabel *val = new QLabel(valeurs[i]);

        val->setStyleSheet(R"(

            font-size:28px;
            font-weight:bold;
            color:black;

        )");

        QLabel *gain = new QLabel("+8,4 % depuis hier");

        gain->setStyleSheet("color:#16A34A;");

        v->addWidget(t);

        v->addStretch();

        v->addWidget(val);

        v->addWidget(gain);

        cards->addWidget(card);
    }

    content->addSpacing(20);

    content->addLayout(cards);

    QHBoxLayout *bottom = new QHBoxLayout;

    //////////////////////////////////////////////
    // graphique
    //////////////////////////////////////////////

    QFrame *graph = new QFrame;

    graph->setMinimumHeight(380);

    graph->setStyleSheet(R"(

    background:white;
    border-radius:20px;

    )");

    QGraphicsDropShadowEffect *graphShadow = new QGraphicsDropShadowEffect;

    graphShadow->setBlurRadius(20);
    graphShadow->setOffset(0,4);
    graphShadow->setColor(QColor(0,0,0,25));

    graph->setGraphicsEffect(graphShadow);

    QVBoxLayout *graphLayout = new QVBoxLayout(graph);

    QLabel *titreGraph = new QLabel("Transactions mensuelles");

    titreGraph->setStyleSheet(R"(

    font-size:22px;
    font-weight:bold;
    color:black;

    )");

    graphLayout->addWidget(titreGraph);

    QLabel *placeholder = new QLabel();

    placeholder->setAlignment(Qt::AlignCenter);

    placeholder->setStyleSheet(R"(

    background:#F3F6FA;
    border-radius:15px;
    font-size:18px;
    color:gray;

    )");

    placeholder->setText(

    "\n\n\n\n\n"
    "Le graphique QtCharts sera ajouté ici."

    );

    graphLayout->addWidget(placeholder);

    bottom->addWidget(graph,3);

    mainLayout->addWidget(sidebar);

    mainLayout->addWidget(page);

    //////////////////////////////////////////////
    // Activités récentes
    //////////////////////////////////////////////

    QFrame *activity = new QFrame;

    activity->setFixedWidth(320);

    activity->setStyleSheet(R"(

    background:white;
    border-radius:20px;

    )");

    QGraphicsDropShadowEffect *shadow2 =
    new QGraphicsDropShadowEffect;

    shadow2->setBlurRadius(18);
    shadow2->setOffset(0,4);
    shadow2->setColor(QColor(0,0,0,25));

    activity->setGraphicsEffect(shadow2);

    QVBoxLayout *activityLayout =
    new QVBoxLayout(activity);

    QLabel *titreAct =
    new QLabel("Activités récentes");

    titreAct->setStyleSheet(R"(

    font-size:20px;
    font-weight:bold;
    color:black;

    )");

    activityLayout->addWidget(titreAct);

    QStringList liste{

    "💳 Dépôt effectué",
    "💸 Virement envoyé",
    "🏧 Retrait au guichet",
    "👤 Nouveau client",
    "📈 Rapport généré"

    };

    for(QString texte : liste)
    {
        QLabel *l = new QLabel(texte);

        l->setMinimumHeight(40);

        l->setStyleSheet(R"(

    font-size:15px;
    color:#555;

    )");

        activityLayout->addWidget(l);
    }

    activityLayout->addStretch();

    bottom->addSpacing(20);

    bottom->addWidget(activity,1);

    content->addSpacing(25);

    content->addLayout(bottom);
}