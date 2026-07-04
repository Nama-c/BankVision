#include "FenetreConnexion.h"
#include "FenetreTableauBord.h"
#include "../controllers/AuthController.h"
#include "../models/Banque.h"
#include "../data/DataManager.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFont>
#include <QGraphicsOpacityEffect>
#include <QTimer>

FenetreConnexion::FenetreConnexion(QWidget* parent) : QWidget(parent) {
    setWindowTitle("BankVision — Connexion");
    resize(420, 480);
    setStyleSheet("background-color: #0F1E3D;");
    construireInterface();
}

void FenetreConnexion::construireInterface() {
    auto* layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setContentsMargins(50, 60, 50, 40);
    layoutPrincipal->setSpacing(14);

    // Logo (texte stylise, pas d'image externe requise)
    auto* logo = new QLabel("🏦", this);
    logo->setAlignment(Qt::AlignCenter);
    QFont fLogo; fLogo.setPointSize(40);
    logo->setFont(fLogo);
    layoutPrincipal->addWidget(logo);

    auto* titre = new QLabel("BankVision", this);
    titre->setAlignment(Qt::AlignCenter);
    titre->setStyleSheet("color: #E8F0FF; font-size: 24px; font-weight: bold;");
    layoutPrincipal->addWidget(titre);

    auto* sousTitre = new QLabel("Gestion bancaire simplifiee", this);
    sousTitre->setAlignment(Qt::AlignCenter);
    sousTitre->setStyleSheet("color: #5BA3E0; font-size: 12px;");
    layoutPrincipal->addWidget(sousTitre);

    layoutPrincipal->addSpacing(20);

    champLogin = new QLineEdit(this);
    champLogin->setPlaceholderText("Identifiant");
    layoutPrincipal->addWidget(champLogin);

    champMotDePasse = new QLineEdit(this);
    champMotDePasse->setPlaceholderText("Mot de passe");
    champMotDePasse->setEchoMode(QLineEdit::Password);
    layoutPrincipal->addWidget(champMotDePasse);

    labelErreur = new QLabel("", this);
    labelErreur->setStyleSheet("color: #FF6B6B; font-size: 12px;");
    labelErreur->setWordWrap(true);
    labelErreur->setAlignment(Qt::AlignCenter);
    layoutPrincipal->addWidget(labelErreur);

    boutonConnexion = new QPushButton("Se connecter", this);
    boutonConnexion->setProperty("type", "primary");
    boutonConnexion->setCursor(Qt::PointingHandCursor);
    layoutPrincipal->addWidget(boutonConnexion);

    labelChargement = new QLabel("", this);
    labelChargement->setAlignment(Qt::AlignCenter);
    labelChargement->setStyleSheet("color: #5BA3E0;");
    layoutPrincipal->addWidget(labelChargement);

    auto* indice = new QLabel("Compte demo : demo / demo1234\nCompte admin : admin / admin1234", this);
    indice->setAlignment(Qt::AlignCenter);
    indice->setStyleSheet("color: #3E5A8C; font-size: 10px;");
    layoutPrincipal->addWidget(indice);

    layoutPrincipal->addStretch();

    connect(boutonConnexion, &QPushButton::clicked, this, &FenetreConnexion::tenterConnexion);
    connect(champMotDePasse, &QLineEdit::returnPressed, this, &FenetreConnexion::tenterConnexion);
}

void FenetreConnexion::afficherErreur(const QString& message) {
    labelErreur->setText(message);
}

void FenetreConnexion::lancerAnimationChargement() {
    labelChargement->setText("Connexion en cours...");
    auto* effet = new QGraphicsOpacityEffect(labelChargement);
    labelChargement->setGraphicsEffect(effet);

    animationChargement = new QPropertyAnimation(effet, "opacity", this);
    animationChargement->setDuration(700);
    animationChargement->setStartValue(0.2);
    animationChargement->setEndValue(1.0);
    animationChargement->setLoopCount(-1);
    animationChargement->start();
}

void FenetreConnexion::tenterConnexion() {
    labelErreur->clear();
    QString login = champLogin->text().trimmed();
    QString motDePasse = champMotDePasse->text();

    if (login.isEmpty() || motDePasse.isEmpty()) {
        afficherErreur("Veuillez renseigner l'identifiant et le mot de passe.");
        return;
    }

    lancerAnimationChargement();
    boutonConnexion->setEnabled(false);

    // Petite temporisation pour laisser l'animation visible (UX)
    QTimer::singleShot(500, this, [this, login, motDePasse]() {
        int essaisRestants = AuthController::MAX_ESSAIS;
        QDateTime verrouilleJusqua;
        auto resultat = AuthController::seConnecter(login, motDePasse, &essaisRestants, &verrouilleJusqua);

        if (animationChargement) animationChargement->stop();
        labelChargement->clear();
        boutonConnexion->setEnabled(true);

        switch (resultat) {
            case AuthController::Resultat::SUCCES: {
                Banque::instance().chargerDepuisBase();
                int clientId = DataManager::instance().getClientIdParLogin(login);
                bool admin = DataManager::instance().estAdmin(login);

                auto* tableauBord = new FenetreTableauBord(clientId, admin);
                tableauBord->setAttribute(Qt::WA_DeleteOnClose);
                tableauBord->show();
                this->close();
                break;
            }
            case AuthController::Resultat::IDENTIFIANTS_INVALIDES:
                afficherErreur(QString("Identifiants invalides. Essais restants : %1")
                                   .arg(essaisRestants));
                break;
            case AuthController::Resultat::COMPTE_VERROUILLE:
                afficherErreur(QString("Compte verrouille jusqu'a %1 suite a trop d'essais.")
                                   .arg(verrouilleJusqua.toString("HH:mm:ss")));
                break;
        }
    });
}
