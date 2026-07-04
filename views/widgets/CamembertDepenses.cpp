#include "CamembertDepenses.h"
#include <QVBoxLayout>
#include <QChart>
#include <QPieSeries>
#include <QPieSlice>

CamembertDepenses::CamembertDepenses(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);

    chartView = new QChartView(this);
    chartView->setRenderHint(QPainter::Antialiasing);
    layout->addWidget(chartView);

    setDonnees({});
}

void CamembertDepenses::setDonnees(const QVector<QPair<CategorieDepense, double>>& donnees) {
    auto* series = new QPieSeries();

    static const QVector<QColor> palette = {
        QColor(46, 109, 180), QColor(91, 163, 224), QColor(192, 57, 43),
        QColor(39, 174, 96),  QColor(241, 196, 15), QColor(142, 68, 173)
    };

    if (donnees.isEmpty()) {
        series->append("Aucune depense", 1);
    } else {
        int i = 0;
        for (const auto& paire : donnees) {
            QPieSlice* slice = series->append(categorieVersTexte(paire.first), paire.second);
            slice->setBrush(palette[i % palette.size()]);
            slice->setLabelVisible(true);
            i++;
        }
    }

    auto* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Repartition des depenses par categorie");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);
    chart->setBackgroundBrush(QColor(18, 36, 74));
    chart->setTitleBrush(QColor(220, 230, 250));
    chart->legend()->setLabelColor(QColor(200, 215, 240));

    chartView->setChart(chart);
}
