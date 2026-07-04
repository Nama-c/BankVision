#pragma once
#include <QString>
#include <QVector>
#include <QPair>
#include "../models/CompteBancaire.h"

struct IndicateursCompte {
    double soldeMoyen = 0.0;
    double depenseMax = 0.0;
    double tauxEpargne = 0.0;
    double soldeActuel = 0.0;
};

// Calcule les indicateurs et series utilises par le module Statistiques
class StatController {
public:
    static IndicateursCompte calculerIndicateurs(const QString& iban);
    static QVector<double> soldesMensuels(const QString& iban, int mois = 12);
    static QVector<QPair<CategorieDepense, double>> repartitionDepenses(const QString& iban);
    static QVector<QPair<QString, double>> recettesDepensesParMois(const QString& iban, int mois = 6);
};
