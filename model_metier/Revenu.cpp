#include "Revenu.h"
#include "Compte.h"
#include "Categorie.h"

Revenu::Revenu(const QString& nom, const QDate& date, double montant,
               Compte* compte, Categorie* categorie, const QString& provenance)
    : Operation(nom, date, montant, compte, categorie)
    , m_provenance(provenance)
{
}


