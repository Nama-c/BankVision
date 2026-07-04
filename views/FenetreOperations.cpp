#include "FenetreOperations.h"
#include "../controllers/CompteController.h"
#include "../models/Banque.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QTabWidget>
#include <QPushButton>
#include <QMessageBox>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>

FenetreOperations::FenetreOperations(int clientId, const QString& ibanCourant, QWidget* parent)
    : QDialog(parent), clientId(clientId), ibanCourant(ibanCourant) {

    setWindowTitle("BankVision — Operations bancaires");
    resize(480, 520);
    setStyleSheet("background-color: #0F1E3D; color: #E8F0FF;");

    auto* layout = new QVBoxLayout(this);
    auto* onglets = new QTabWidget(this);
    onglets->addTab(construireOngletDepotRetrait(), "Depot / Retrait");
    onglets->addTab(construireOngletVirement(), "Virement");
    onglets->addTab(construireOngletPret(), "Demande de pret");
    layout->addWidget(onglets);
}

// ---------- Depot / retrait ----------
QWidget* FenetreOperations::construireOngletDepotRetrait() {
    auto* page = new QWidget(this);
    auto* form = new QFormLayout(page);

    montantDepotRetrait = new QDoubleSpinBox(page);
    montantDepotRetrait->setRange(1, 100000000);
    montantDepotRetrait->setSuffix(" FCFA");
    form->addRow("Montant :", montantDepotRetrait);

    categorieDepotRetrait = new QComboBox(page);
    categorieDepotRetrait->addItems({"Alimentation", "Logement", "Transport", "Loisirs", "Sante", "Autre"});
    form->addRow("Categorie :", categorieDepotRetrait);

    descriptionDepotRetrait = new QLineEdit(page);
    descriptionDepotRetrait->setPlaceholderText("Description (optionnel)");
    form->addRow("Description :", descriptionDepotRetrait);

    auto* barreBoutons = new QHBoxLayout();
    auto* boutonDepot = new QPushButton("Deposer", page);
    boutonDepot->setProperty("type", "primary");
    auto* boutonRetrait = new QPushButton("Retirer", page);
    boutonRetrait->setProperty("type", "danger");
    barreBoutons->addWidget(boutonDepot);
    barreBoutons->addWidget(boutonRetrait);
    form->addRow(barreBoutons);

    statutDepotRetrait = new QLabel("", page);
    statutDepotRetrait->setWordWrap(true);
    form->addRow(statutDepotRetrait);

    connect(boutonDepot, &QPushButton::clicked, this, &FenetreOperations::effectuerDepot);
    connect(boutonRetrait, &QPushButton::clicked, this, &FenetreOperations::effectuerRetrait);

    return page;
}

static CategorieDepense categorieDepuisIndex(int i) {
    switch (i) {
        case 0: return CategorieDepense::ALIMENTATION;
        case 1: return CategorieDepense::LOGEMENT;
        case 2: return CategorieDepense::TRANSPORT;
        case 3: return CategorieDepense::LOISIRS;
        case 4: return CategorieDepense::SANTE;
        default: return CategorieDepense::AUTRE;
    }
}

void FenetreOperations::effectuerDepot() {
    double montant = montantDepotRetrait->value();
    auto cat = categorieDepuisIndex(categorieDepotRetrait->currentIndex());
    bool ok = CompteController::deposer(ibanCourant, montant, descriptionDepotRetrait->text(), cat);

    if (ok) {
        statutDepotRetrait->setStyleSheet("color: #27AE60;");
        statutDepotRetrait->setText(QString("Depot de %1 FCFA effectue avec succes.").arg(montant, 0, 'f', 2));

        // Petite animation de confirmation graphique
        auto* effet = new QGraphicsOpacityEffect(statutDepotRetrait);
        statutDepotRetrait->setGraphicsEffect(effet);
        auto* anim = new QPropertyAnimation(effet, "opacity", this);
        anim->setDuration(600);
        anim->setStartValue(0.0);
        anim->setEndValue(1.0);
        anim->start(QAbstractAnimation::DeleteWhenStopped);
    } else {
        statutDepotRetrait->setStyleSheet("color: #FF6B6B;");
        statutDepotRetrait->setText("Le depot a echoue. Verifiez le montant ou le statut du compte.");
    }
}

void FenetreOperations::effectuerRetrait() {
    double montant = montantDepotRetrait->value();
    auto cat = categorieDepuisIndex(categorieDepotRetrait->currentIndex());
    bool ok = CompteController::retirer(ibanCourant, montant, descriptionDepotRetrait->text(), cat);

    if (ok) {
        statutDepotRetrait->setStyleSheet("color: #27AE60;");
        statutDepotRetrait->setText(QString("Retrait de %1 FCFA effectue avec succes.").arg(montant, 0, 'f', 2));
    } else {
        statutDepotRetrait->setStyleSheet("color: #FF6B6B;");
        statutDepotRetrait->setText("Solde insuffisant ou compte inactif : retrait refuse.");
    }
}

// ---------- Virement ----------
QWidget* FenetreOperations::construireOngletVirement() {
    auto* page = new QWidget(this);
    auto* layoutPage = new QVBoxLayout(page);

    pileVirement = new QStackedWidget(page);

    // Page 0 : saisie
    auto* pageSaisie = new QWidget(pileVirement);
    auto* form = new QFormLayout(pageSaisie);

    typeVirement = new QComboBox(pageSaisie);
    typeVirement->addItems({"Interne (entre mes comptes)", "Externe (autre IBAN)"});
    form->addRow("Type de virement :", typeVirement);

    compteDestination = new QComboBox(pageSaisie);
    for (auto* c : Banque::instance().comptesDuClient(clientId)) {
        if (c->getIBAN() != ibanCourant) {
            compteDestination->addItem(typeCompteVersTexte(c->getType()) + " — " + c->getIBAN(), c->getIBAN());
        }
    }
    form->addRow("Compte destinataire (interne) :", compteDestination);

    ibanExterne = new QLineEdit(pageSaisie);
    ibanExterne->setPlaceholderText("IBAN du beneficiaire externe");
    form->addRow("IBAN externe :", ibanExterne);

    montantVirement = new QDoubleSpinBox(pageSaisie);
    montantVirement->setRange(1, 100000000);
    montantVirement->setSuffix(" FCFA");
    form->addRow("Montant :", montantVirement);

    descriptionVirement = new QLineEdit(pageSaisie);
    descriptionVirement->setPlaceholderText("Motif du virement");
    form->addRow("Motif :", descriptionVirement);

    auto* boutonSuivant = new QPushButton("Continuer", pageSaisie);
    boutonSuivant->setProperty("type", "primary");
    form->addRow(boutonSuivant);
    connect(boutonSuivant, &QPushButton::clicked, this, &FenetreOperations::demarrerVirement);

    pileVirement->addWidget(pageSaisie);

    // Page 1 : confirmation (etape 2)
    auto* pageConfirmation = new QWidget(pileVirement);
    auto* layoutConfirmation = new QVBoxLayout(pageConfirmation);

    recapVirement = new QLabel("", pageConfirmation);
    recapVirement->setWordWrap(true);
    recapVirement->setStyleSheet("font-size: 13px;");
    layoutConfirmation->addWidget(recapVirement);

    auto* barreConfirmation = new QHBoxLayout();
    auto* boutonConfirmer = new QPushButton("Confirmer le virement", pageConfirmation);
    boutonConfirmer->setProperty("type", "primary");
    auto* boutonAnnuler = new QPushButton("Annuler", pageConfirmation);
    boutonAnnuler->setProperty("type", "danger");
    barreConfirmation->addWidget(boutonConfirmer);
    barreConfirmation->addWidget(boutonAnnuler);
    layoutConfirmation->addLayout(barreConfirmation);

    statutVirement = new QLabel("", pageConfirmation);
    statutVirement->setWordWrap(true);
    layoutConfirmation->addWidget(statutVirement);
    layoutConfirmation->addStretch();

    connect(boutonConfirmer, &QPushButton::clicked, this, &FenetreOperations::confirmerVirement);
    connect(boutonAnnuler, &QPushButton::clicked, this, &FenetreOperations::annulerVirement);

    pileVirement->addWidget(pageConfirmation);

    layoutPage->addWidget(pileVirement);
    return page;
}

void FenetreOperations::demarrerVirement() {
    bool interne = (typeVirement->currentIndex() == 0);
    QString destination = interne ? compteDestination->currentData().toString() : ibanExterne->text().trimmed();
    double montant = montantVirement->value();

    if (destination.isEmpty()) {
        QMessageBox::warning(this, "Virement", "Veuillez indiquer un compte destinataire valide.");
        return;
    }
    if (montant <= 0) {
        QMessageBox::warning(this, "Virement", "Le montant doit etre superieur a zero.");
        return;
    }

    QString recap = QString(
        "<b>Recapitulatif du virement</b><br><br>"
        "Compte source : %1<br>"
        "Compte destinataire : %2<br>"
        "Montant : %3 FCFA<br>"
        "Motif : %4<br><br>"
        "Veuillez verifier ces informations avant de confirmer."
    ).arg(ibanCourant, destination, QString::number(montant, 'f', 2),
          descriptionVirement->text().isEmpty() ? "—" : descriptionVirement->text());

    recapVirement->setText(recap);
    statutVirement->clear();
    pileVirement->setCurrentIndex(1);
}

void FenetreOperations::confirmerVirement() {
    bool interne = (typeVirement->currentIndex() == 0);
    QString destination = interne ? compteDestination->currentData().toString() : ibanExterne->text().trimmed();
    double montant = montantVirement->value();

    bool ok = false;
    if (interne) {
        ok = CompteController::virer(ibanCourant, destination, montant, descriptionVirement->text());
    } else {
        // Pour un virement externe, on verifie si le compte existe dans la banque (sinon simulation refusee)
        if (Banque::instance().trouverCompte(destination)) {
            ok = CompteController::virer(ibanCourant, destination, montant, descriptionVirement->text());
        } else {
            statutVirement->setStyleSheet("color: #FF6B6B;");
            statutVirement->setText("IBAN externe inconnu de BankVision : virement refuse (demo).");
            return;
        }
    }

    if (ok) {
        statutVirement->setStyleSheet("color: #27AE60;");
        statutVirement->setText("Virement effectue avec succes.");
    } else {
        statutVirement->setStyleSheet("color: #FF6B6B;");
        statutVirement->setText("Le virement a echoue (solde insuffisant ou compte inactif).");
    }
}

void FenetreOperations::annulerVirement() {
    pileVirement->setCurrentIndex(0);
}

// ---------- Pret ----------
QWidget* FenetreOperations::construireOngletPret() {
    auto* page = new QWidget(this);
    auto* form = new QFormLayout(page);

    montantPret = new QDoubleSpinBox(page);
    montantPret->setRange(10000, 50000000);
    montantPret->setValue(1000000);
    montantPret->setSuffix(" FCFA");
    form->addRow("Montant souhaite :", montantPret);

    tauxPret = new QDoubleSpinBox(page);
    tauxPret->setRange(0, 30);
    tauxPret->setValue(6.5);
    tauxPret->setSuffix(" % / an");
    form->addRow("Taux annuel :", tauxPret);

    dureePret = new QSpinBox(page);
    dureePret->setRange(3, 360);
    dureePret->setValue(24);
    dureePret->setSuffix(" mois");
    form->addRow("Duree :", dureePret);

    auto* boutonSimuler = new QPushButton("Simuler la mensualite", page);
    form->addRow(boutonSimuler);

    mensualiteEstimee = new QLabel("", page);
    mensualiteEstimee->setStyleSheet("font-size: 15px; font-weight: bold; color: #5BA3E0;");
    form->addRow("Mensualite estimee :", mensualiteEstimee);

    auto* boutonSoumettre = new QPushButton("Soumettre la demande", page);
    boutonSoumettre->setProperty("type", "primary");
    form->addRow(boutonSoumettre);

    statutPret = new QLabel("", page);
    statutPret->setWordWrap(true);
    form->addRow(statutPret);

    connect(boutonSimuler, &QPushButton::clicked, this, &FenetreOperations::simulerPret);
    connect(boutonSoumettre, &QPushButton::clicked, this, &FenetreOperations::soumettrePret);

    return page;
}

void FenetreOperations::simulerPret() {
    Pret p(-1, clientId, ibanCourant, montantPret->value(), tauxPret->value(), dureePret->value());
    double mensualite = p.calculerMensualite();
    double coutTotal = p.calculerCoutTotal();
    mensualiteEstimee->setText(QString("%1 FCFA / mois  (cout total : %2 FCFA)")
                                    .arg(mensualite, 0, 'f', 2)
                                    .arg(coutTotal, 0, 'f', 2));
}

void FenetreOperations::soumettrePret() {
    int id = CompteController::demanderPret(clientId, ibanCourant, montantPret->value(),
                                             tauxPret->value(), dureePret->value());
    if (id > 0) {
        statutPret->setStyleSheet("color: #27AE60;");
        statutPret->setText(QString("Demande de pret #%1 soumise. En attente de validation par un administrateur.").arg(id));
    } else {
        statutPret->setStyleSheet("color: #FF6B6B;");
        statutPret->setText("La demande de pret n'a pas pu etre enregistree.");
    }
}
