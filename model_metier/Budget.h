/**
 * @file Budget.h
 * @brief Classe représentant un budget mensuel pour une catégorie
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef BUDGET_H
#define BUDGET_H

#include <QUuid>

class Categorie;

/**
 * @class Budget
 * @brief Représente un budget défini pour une catégorie sur un mois/année
 * 
 * Permet de définir un montant budgétaire mensuel pour une catégorie.
 */
class Budget {
public:
    /**
     * @brief Constructeur
     * @param mois Le mois (1-12)
     * @param annee L'année
     * @param categorie La catégorie concernée
     * @param montant Le montant du budget
     */
    Budget(int mois, int annee, Categorie* categorie, double montant = 0.0);

    // Getters
    QUuid getId() const { return m_id; }
    int getMois() const { return m_mois; }
    int getAnnee() const { return m_annee; }
    Categorie* getCategorie() const { return m_categorie; }
    double getMontant() const { return m_montant; }

    // Setters
    void setMois(int mois) { m_mois = (mois >= 1 && mois <= 12) ? mois : 1; }
    void setAnnee(int annee) { m_annee = annee; }
    void setCategorie(Categorie* categorie) { m_categorie = categorie; }
    void setMontant(double montant) { m_montant = montant >= 0 ? montant : 0; }

private:
    QUuid m_id;          ///< Identifiant unique du budget
    int m_mois;          ///< Mois (1-12)
    int m_annee;         ///< Année
    Categorie* m_categorie; ///< Catégorie concernée par le budget
    double m_montant;    ///< Montant du budget
};

#endif // BUDGET_H


