/**
 * @file Operation.h
 * @brief Classe abstraite de base pour toutes les opérations financières
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef OPERATION_H
#define OPERATION_H

#include <QString>
#include <QDate>
#include <QUuid>

class Compte;
class Categorie;

/**
 * @class Operation
 * @brief Classe abstraite représentant une opération financière
 * 
 * Classe de base pour Revenu et Depense. Une opération est associée
 * à un compte et une catégorie.
 */
class Operation {
public:
    /**
     * @brief Destructeur virtuel
     */
    virtual ~Operation() = default;

    // Getters
    QUuid getId() const { return m_id; }
    QString getNom() const { return m_nom; }
    QDate getDate() const { return m_date; }
    double getMontant() const { return m_montant; }
    Compte* getCompte() const { return m_compte; }
    Categorie* getCategorie() const { return m_categorie; }

    // Setters
    void setNom(const QString& nom) { m_nom = nom; }
    void setDate(const QDate& date) { m_date = date; }
    void setMontant(double montant) { m_montant = montant; }
    void setCompte(Compte* compte) { m_compte = compte; }
    void setCategorie(Categorie* categorie) { m_categorie = categorie; }

protected:
    /**
     * @brief Constructeur protégé (classe abstraite)
     * @param nom Le nom de l'opération
     * @param date La date de l'opération
     * @param montant Le montant de l'opération (doit être positif)
     * @param compte Le compte associé
     * @param categorie La catégorie de l'opération
     */
    Operation(const QString& nom, const QDate& date, double montant, 
              Compte* compte, Categorie* categorie);

    QUuid m_id;          ///< Identifiant unique de l'opération
    QString m_nom;       ///< Nom de l'opération
    QDate m_date;        ///< Date de l'opération
    double m_montant;    ///< Montant de l'opération (toujours positif)
    Compte* m_compte;    ///< Compte associé à l'opération
    Categorie* m_categorie; ///< Catégorie de l'opération
};

#endif // OPERATION_H


