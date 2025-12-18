#include "Categorie.h"

Categorie::Categorie(const QString& nom, Categorie* parent)
    : m_id(QUuid::createUuid())
    , m_nom(nom)
    , m_parent(parent)
{
    if (m_parent) {
        m_parent->ajouterEnfant(this);
    }
}

void Categorie::setParent(Categorie* parent)
{
    if (m_parent) {
        m_parent->supprimerEnfant(this);
    }
    m_parent = parent;
    if (m_parent) {
        m_parent->ajouterEnfant(this);
    }
}

void Categorie::ajouterEnfant(Categorie* enfant)
{
    if (enfant && !m_enfants.contains(enfant)) {
        m_enfants.append(enfant);
    }
}

void Categorie::supprimerEnfant(Categorie* enfant)
{
    m_enfants.removeAll(enfant);
}


