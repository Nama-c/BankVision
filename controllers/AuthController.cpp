#include "AuthController.h"

bool AuthController::connecter(const QString &email,
                               const QString &motDePasse)
{
    return email == "admin@bankvision.com"
        && motDePasse == "admin123";
}