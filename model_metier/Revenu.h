/**
 * @file Revenu.h
 * @brief Classe représentant un revenu (sous-classe d'Operation)
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef REVENU_H
#define REVENU_H

#include "Operation.h"
#include <QString>

class Compte;
class Categorie;

/**
 * @class Revenu
 * @brief Représente un revenu (entrée d'argent)
 * 
 * Hérite d'Operation et ajoute une information de provenance.
 */
class Revenu : public Operation {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom du revenu
     * @param date La date du revenu
     * @param montant Le montant du revenu
     * @param compte Le compte qui reçoit le revenu
     * @param categorie La catégorie du revenu
     * @param provenance L'origine du revenu (ex: "Salaire", "Freelance")
     */
    Revenu(const QString& nom, const QDate& date, double montant,
           Compte* compte, Categorie* categorie, const QString& provenance = "");

    // Getters et setters
    QString getProvenance() const { return m_provenance; }
    void setProvenance(const QString& provenance) { m_provenance = provenance; }

private:
    QString m_provenance;  ///< Origine/provenance du revenu
};

#endif // REVENU_H


