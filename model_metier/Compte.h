/**
 * @file Compte.h
 * @brief Classe abstraite de base pour tous les types de comptes
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef COMPTE_H
#define COMPTE_H

#include <QString>
#include <QList>
#include <QUuid>

class Operation;
class Transfert;

/**
 * @class Compte
 * @brief Classe abstraite représentant un compte financier
 * 
 * Gère les opérations (revenus/dépenses) et les transferts.
 * Le solde est calculé automatiquement à partir des opérations.
 */
class Compte {
public:
    /**
     * @brief Destructeur virtuel
     */
    virtual ~Compte() = default;

    // Getters
    QUuid getId() const { return m_id; }
    QString getNom() const { return m_nom; }
    double getSolde() const { return m_solde; }
    QList<Operation*> getOperations() const { return m_operations; }
    QList<Transfert*> getTransfertsSource() const { return m_transfertsSource; }
    QList<Transfert*> getTransfertsDestination() const { return m_transfertsDestination; }

    // Setters
    void setNom(const QString& nom) { m_nom = nom; }

    /**
     * @brief Ajoute une opération au compte
     * @param operation L'opération à ajouter
     */
    void ajouterOperation(Operation* operation);

    /**
     * @brief Supprime une opération du compte
     * @param operation L'opération à supprimer
     */
    void supprimerOperation(Operation* operation);

    /**
     * @brief Met à jour le solde du compte en recalculant à partir des opérations
     */
    void mettreAJourSolde();

    /**
     * @brief Ajoute un transfert source (débit)
     * @param transfert Le transfert source
     */
    void ajouterTransfertSource(Transfert* transfert);

    /**
     * @brief Ajoute un transfert destination (crédit)
     * @param transfert Le transfert destination
     */
    void ajouterTransfertDestination(Transfert* transfert);

protected:
    /**
     * @brief Constructeur protégé (classe abstraite)
     * @param nom Le nom du compte
     */
    explicit Compte(const QString& nom);

    QUuid m_id;                              ///< Identifiant unique du compte
    QString m_nom;                           ///< Nom du compte
    double m_solde;                          ///< Solde actuel du compte
    QList<Operation*> m_operations;          ///< Liste des opérations du compte
    QList<Transfert*> m_transfertsSource;    ///< Liste des transferts sortants
    QList<Transfert*> m_transfertsDestination; ///< Liste des transferts entrants
};

#endif // COMPTE_H


