#pragma once
#include <QDialog>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QStackedWidget>
#include <QSpinBox>
#include <QDoubleSpinBox>

// Fenetre des operations bancaires : depot, retrait, virement (2 etapes), demande de pret
class FenetreOperations : public QDialog {
    Q_OBJECT
public:
    FenetreOperations(int clientId, const QString& ibanCourant, QWidget* parent = nullptr);

private slots:
    void effectuerDepot();
    void effectuerRetrait();
    void demarrerVirement();      // etape 1 : saisie
    void confirmerVirement();     // etape 2 : validation
    void annulerVirement();
    void simulerPret();
    void soumettrePret();

private:
    QWidget* construireOngletDepotRetrait();
    QWidget* construireOngletVirement();
    QWidget* construireOngletPret();

    int      clientId;
    QString  ibanCourant;

    // Depot / retrait
    QDoubleSpinBox* montantDepotRetrait;
    QLineEdit*      descriptionDepotRetrait;
    QComboBox*      categorieDepotRetrait;
    QLabel*         statutDepotRetrait;

    // Virement
    QComboBox*      compteDestination;
    QLineEdit*      ibanExterne;
    QComboBox*      typeVirement; // interne / externe
    QDoubleSpinBox* montantVirement;
    QLineEdit*      descriptionVirement;
    QStackedWidget* pileVirement;   // page 0 = saisie, page 1 = confirmation
    QLabel*         recapVirement;
    QLabel*         statutVirement;

    // Pret
    QDoubleSpinBox* montantPret;
    QDoubleSpinBox* tauxPret;
    QSpinBox*       dureePret;
    QLabel*         mensualiteEstimee;
    QLabel*         statutPret;
};
