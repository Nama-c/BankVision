#pragma once
#include <QWidget>
#include <QVector>
#include <QPair>
#include <QChartView>
#include "../../models/Transaction.h"

// Repartition des depenses par categorie (camembert Qt Charts)
class CamembertDepenses : public QWidget {
    Q_OBJECT
public:
    explicit CamembertDepenses(QWidget* parent = nullptr);
    void setDonnees(const QVector<QPair<CategorieDepense, double>>& donnees);

private:
    QChartView* chartView;
};
