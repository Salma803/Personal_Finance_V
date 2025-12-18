#include "Compte.h"
#include "Operation.h"
#include "Revenu.h"
#include "Depense.h"
#include "Transfert.h"

Compte::Compte(const QString& nom)
    : m_id(QUuid::createUuid())
    , m_nom(nom)
    , m_solde(0.0)
{
}

void Compte::ajouterOperation(Operation* operation)
{
    if (operation && !m_operations.contains(operation)) {
        m_operations.append(operation);
        operation->setCompte(this);
        mettreAJourSolde();
    }
}

void Compte::supprimerOperation(Operation* operation)
{
    if (m_operations.removeAll(operation) > 0) {
        mettreAJourSolde();
    }
}

void Compte::mettreAJourSolde()
{
    m_solde = 0.0;
    
    // Calculer le solde à partir des opérations
    for (Operation* op : m_operations) {
        if (dynamic_cast<Revenu*>(op)) {
            // Revenu = crédit (augmente le solde)
            m_solde += op->getMontant();
        } else if (dynamic_cast<Depense*>(op)) {
            // Dépense = débit (diminue le solde)
            m_solde -= op->getMontant();
        }
    }
    
    // Ajouter les transferts entrants
    for (Transfert* transfert : m_transfertsDestination) {
        m_solde += transfert->getMontant();
    }
    
    // Soustraire les transferts sortants
    for (Transfert* transfert : m_transfertsSource) {
        m_solde -= transfert->getMontant();
    }
}

void Compte::ajouterTransfertSource(Transfert* transfert)
{
    if (transfert && !m_transfertsSource.contains(transfert)) {
        m_transfertsSource.append(transfert);
        mettreAJourSolde();
    }
}

void Compte::ajouterTransfertDestination(Transfert* transfert)
{
    if (transfert && !m_transfertsDestination.contains(transfert)) {
        m_transfertsDestination.append(transfert);
        mettreAJourSolde();
    }
}


