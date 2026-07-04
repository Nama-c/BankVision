#include "Client.h"

Client::Client(int id, const QString& nom, const QString& prenom,
               const QString& email, const QString& telephone,
               const QString& login, const QString& motDePasseHash)
    : id(id), nom(nom), prenom(prenom), email(email),
      telephone(telephone), login(login), motDePasseHash(motDePasseHash)
{
}
