#include "IndicateurSolde.h"
#include <QPainter>

IndicateurSolde::IndicateurSolde(QWidget* parent) : QWidget(parent) {
    setMinimumSize(220, 100);
}

void IndicateurSolde::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    QColor couleur;
    if (solde < 0) couleur = QColor(192, 57, 43);        // rouge
    else if (solde > objectif) couleur = QColor(39, 174, 96); // vert
    else couleur = QColor(46, 109, 180);                 // bleu neutre

    // Carte de fond
    QRectF cadre = rect().adjusted(1, 1, -1, -1);
    p.setBrush(QColor(18, 36, 74));
    p.setPen(QPen(couleur, 2));
    p.drawRoundedRect(cadre, 10, 10);

    // Pastille indicatrice
    p.setBrush(couleur);
    p.setPen(Qt::NoPen);
    p.drawEllipse(QPointF(24, 24), 8, 8);

    // Libelle
    p.setPen(QColor(150, 180, 220));
    QFont f = p.font();
    f.setPointSize(10);
    p.setFont(f);
    p.drawText(QRectF(44, 12, cadre.width() - 60, 20), Qt::AlignLeft | Qt::AlignVCenter, libelle);

    // Montant
    p.setPen(Qt::white);
    f.setPointSize(18);
    f.setBold(true);
    p.setFont(f);
    QString texte = QString::number(solde, 'f', 2) + " FCFA";
    p.drawText(QRectF(16, 40, cadre.width() - 32, 40), Qt::AlignLeft | Qt::AlignVCenter, texte);
}
