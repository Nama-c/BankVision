#pragma once
#include <QWidget>
#include <QLabel>
#include "widgets/GraphiqueSolde.h"
#include "widgets/CamembertDepenses.h"
#include <QChartView>

// Tableau de bord statistique : courbe, camembert, histogramme, indicateurs cles
class FenetreStatistiques : public QWidget {
    Q_OBJECT
public:
    explicit FenetreStatistiques(const QString& iban, QWidget* parent = nullptr);

private:
    void construireInterface();
    void chargerDonnees();
    QChartView* construireHistogramme();

    QString iban;
    GraphiqueSolde*     graphiqueSolde;
    CamembertDepenses*  camembertDepenses;
    QChartView*         histogramme = nullptr;
    QLabel*             labelSoldeMoyen;
    QLabel*             labelDepenseMax;
    QLabel*             labelTauxEpargne;
};
