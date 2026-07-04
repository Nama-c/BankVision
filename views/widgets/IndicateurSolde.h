#pragma once
#include <QWidget>

// Affiche le solde avec un indicateur colore :
// rouge si solde < 0, vert si solde > objectif, bleu sinon
class IndicateurSolde : public QWidget {
    Q_OBJECT
public:
    explicit IndicateurSolde(QWidget* parent = nullptr);

    void setSolde(double solde) { this->solde = solde; update(); }
    void setObjectif(double objectif) { this->objectif = objectif; update(); }
    void setLibelle(const QString& lib) { this->libelle = lib; update(); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    double solde = 0.0;
    double objectif = 100000.0;
    QString libelle = "Solde";
};
