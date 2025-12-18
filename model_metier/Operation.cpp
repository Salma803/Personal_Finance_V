#include "Operation.h"
#include "Compte.h"

Operation::Operation(const QString& nom, const QDate& date, double montant, 
                     Compte* compte, Categorie* categorie)
    : m_id(QUuid::createUuid())
    , m_nom(nom)
    , m_date(date)
    , m_montant(montant > 0 ? montant : 0)
    , m_compte(compte)
    , m_categorie(categorie)
{
}


