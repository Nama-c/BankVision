#ifndef FENETRECONNEXION_H
#define FENETRECONNEXION_H

#include <QWidget>
#include <QFrame>
#include <QPainter>
#include <QPaintEvent>
#include <QPixmap>
#include <QColor>

class QLineEdit;
class QPushButton;

class FenetreConnexion : public QWidget
{
    Q_OBJECT

public:
    explicit FenetreConnexion(QWidget *parent = nullptr);



signals:
    void connexionReussie();


private:
    QLineEdit *emailInput;
    QLineEdit *passwordInput;
    QPushButton *loginButton;

    void setupUI();
};

class RightPanel : public QFrame
{
public:
    explicit RightPanel(QWidget *parent = nullptr) : QFrame(parent) {}

protected:
    void paintEvent(QPaintEvent *event) override
    {
        QPainter painter(this);
        QPixmap bg(":/images/bank-bg.png");
        painter.drawPixmap(rect(), bg.scaled(
            size(),
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
        ));
        painter.fillRect(rect(), QColor(13, 44, 84, 140)); // overlay bleu semi-transparent
        QFrame::paintEvent(event);
    }
};

#endif