#include "Depense.h"
#include "Compte.h"
#include "Categorie.h"

Depense::Depense(const QString& nom, const QDate& date, double montant,
                 Compte* compte, Categorie* categorie,
                 bool estRecurrente, Frequence frequence)
    : Operation(nom, date, montant, compte, categorie)
    , m_estRecurrente(estRecurrente)
    , m_frequence(frequence)
{
}


