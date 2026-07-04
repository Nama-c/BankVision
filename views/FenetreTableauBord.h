#ifndef FENETRETABLEAUBORD_H
#define FENETRETABLEAUBORD_H

#include <QMainWindow>

class FenetreTableauBord : public QMainWindow
{
    Q_OBJECT

public:
    explicit FenetreTableauBord(QWidget *parent = nullptr);

private:
    void setupUI();
};

#endif