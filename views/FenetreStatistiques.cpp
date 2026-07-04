#include "FenetreStatistiques.h"
#include "../controllers/StatController.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QChart>
#include <QBarSeries>
#include <QBarSet>
#include <QBarCategoryAxis>
#include <QValueAxis>

FenetreStatistiques::FenetreStatistiques(const QString& iban, QWidget* parent)
    : QWidget(parent), iban(iban) {

    setWindowTitle("BankVision — Statistiques — " + iban);
    resize(850, 700);
    setStyleSheet("background-color: #0F1E3D; color: #E8F0FF;");

    construireInterface();
    chargerDonnees();
}

void FenetreStatistiques::construireInterface() {
    auto* layout = new QVBoxLayout(this);

    // Indicateurs cles
    auto* groupeIndic = new QGroupBox("Indicateurs cles", this);
    groupeIndic->setStyleSheet("QGroupBox { color: #D0E4FF; font-weight: bold; }");
    auto* layoutIndic = new QHBoxLayout(groupeIndic);

    labelSoldeMoyen = new QLabel(this);
    labelDepenseMax = new QLabel(this);
    labelTauxEpargne = new QLabel(this);
    for (auto* l : {labelSoldeMoyen, labelDepenseMax, labelTauxEpargne}) {
        l->setStyleSheet("font-size: 14px; color: #E8F0FF; padding: 8px;");
        layoutIndic->addWidget(l);
    }
    layout->addWidget(groupeIndic);

    // Courbe d'evolution
    auto* groupeCourbe = new QGroupBox("Evolution du solde sur 12 mois", this);
    groupeCourbe->setStyleSheet("QGroupBox { color: #D0E4FF; font-weight: bold; }");
    auto* layoutCourbe = new QVBoxLayout(groupeCourbe);
    graphiqueSolde = new GraphiqueSolde(this);
    layoutCourbe->addWidget(graphiqueSolde);
    layout->addWidget(groupeCourbe);

    // Camembert + histogramme cote a cote
    auto* layoutBas = new QHBoxLayout();

    camembertDepenses = new CamembertDepenses(this);
    camembertDepenses->setMinimumHeight(280);
    layoutBas->addWidget(camembertDepenses, 1);

    histogramme = construireHistogramme();
    layoutBas->addWidget(histogramme, 1);

    layout->addLayout(layoutBas);
}

QChartView* FenetreStatistiques::construireHistogramme() {
    auto* chartView = new QChartView(this);
    chartView->setRenderHint(QPainter::Antialiasing);
    chartView->setMinimumHeight(280);
    return chartView;
}

void FenetreStatistiques::chargerDonnees() {
    // Indicateurs
    auto indic = StatController::calculerIndicateurs(iban);
    labelSoldeMoyen->setText(QString("Solde moyen (30j)\n%1 FCFA").arg(indic.soldeMoyen, 0, 'f', 2));
    labelDepenseMax->setText(QString("Depense maximale\n%1 FCFA").arg(indic.depenseMax, 0, 'f', 2));
    labelTauxEpargne->setText(QString("Taux d'epargne\n%1 %").arg(indic.tauxEpargne, 0, 'f', 1));

    // Courbe
    graphiqueSolde->setValeurs(StatController::soldesMensuels(iban, 12));

    // Camembert
    camembertDepenses->setDonnees(StatController::repartitionDepenses(iban));

    // Histogramme recettes / depenses
    auto donnees = StatController::recettesDepensesParMois(iban, 6);
    auto* setRecettes = new QBarSet("Recettes");
    auto* setDepenses = new QBarSet("Depenses");
    QStringList categories;

    for (int i = 0; i < donnees.size(); i += 2) {
        double recettes = donnees[i].second;
        double depenses = (i + 1 < donnees.size()) ? donnees[i + 1].second : 0.0;
        *setRecettes << recettes;
        *setDepenses << depenses;
        QString mois = donnees[i].first;
        mois.chop(4); // retire " (R)"
        categories << mois;
    }

    setRecettes->setColor(QColor(39, 174, 96));
    setDepenses->setColor(QColor(192, 57, 43));

    auto* series = new QBarSeries();
    series->append(setRecettes);
    series->append(setDepenses);

    auto* chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Recettes / Depenses par mois");
    chart->setBackgroundBrush(QColor(18, 36, 74));
    chart->setTitleBrush(QColor(220, 230, 250));
    chart->legend()->setLabelColor(QColor(200, 215, 240));
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    auto* axeX = new QBarCategoryAxis();
    axeX->append(categories);
    axeX->setLabelsColor(QColor(200, 215, 240));
    chart->addAxis(axeX, Qt::AlignBottom);
    series->attachAxis(axeX);

    auto* axeY = new QValueAxis();
    axeY->setLabelsColor(QColor(200, 215, 240));
    chart->addAxis(axeY, Qt::AlignLeft);
    series->attachAxis(axeY);

    histogramme->setChart(chart);
}
