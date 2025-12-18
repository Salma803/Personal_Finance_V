#include "Utilisateur.h"
#include "Compte.h"

Utilisateur::Utilisateur(const QString& nom)
    : m_id(QUuid::createUuid())
    , m_nom(nom)
{
}

Utilisateur::~Utilisateur()
{
    // Ne pas supprimer les comptes ici car ils peuvent être gérés ailleurs
    // (ex: dans la base de données)
}

void Utilisateur::ajouterCompte(Compte* compte)
{
    if (compte && !m_comptes.contains(compte)) {
        m_comptes.append(compte);
    }
}

void Utilisateur::supprimerCompte(Compte* compte)
{
    m_comptes.removeAll(compte);
}


