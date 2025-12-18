#include "Budget.h"
#include "Categorie.h"

Budget::Budget(int mois, int annee, Categorie* categorie, double montant)
    : m_id(QUuid::createUuid())
    , m_mois((mois >= 1 && mois <= 12) ? mois : 1)
    , m_annee(annee)
    , m_categorie(categorie)
    , m_montant(montant >= 0 ? montant : 0)
{
}


