#pragma once
#include <QWidget>
#include <QVector>

// Courbe d'evolution du solde sur N mois, dessinee avec QPainter
class GraphiqueSolde : public QWidget {
    Q_OBJECT
public:
    explicit GraphiqueSolde(QWidget* parent = nullptr);
    void setValeurs(const QVector<double>& v) { valeurs = v; update(); }

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QVector<double> valeurs;
};
