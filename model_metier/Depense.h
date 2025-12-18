/**
 * @file Depense.h
 * @brief Classe représentant une dépense (sous-classe d'Operation)
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef DEPENSE_H
#define DEPENSE_H

#include "Operation.h"
#include "Frequence.h"

class Compte;
class Categorie;

/**
 * @class Depense
 * @brief Représente une dépense (sortie d'argent)
 * 
 * Hérite d'Operation et peut être récurrente avec une fréquence définie.
 */
class Depense : public Operation {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom de la dépense
     * @param date La date de la dépense
     * @param montant Le montant de la dépense
     * @param compte Le compte qui débite la dépense
     * @param categorie La catégorie de la dépense
     * @param estRecurrente Indique si la dépense est récurrente
     * @param frequence La fréquence de récurrence (si estRecurrente est true)
     */
    Depense(const QString& nom, const QDate& date, double montant,
            Compte* compte, Categorie* categorie, 
            bool estRecurrente = false, Frequence frequence = Frequence::Mensuelle);

    // Getters et setters
    bool getEstRecurrente() const { return m_estRecurrente; }
    void setEstRecurrente(bool estRecurrente) { m_estRecurrente = estRecurrente; }
    
    Frequence getFrequence() const { return m_frequence; }
    void setFrequence(Frequence frequence) { m_frequence = frequence; }

private:
    bool m_estRecurrente;      ///< Indique si la dépense est récurrente
    Frequence m_frequence;     ///< Fréquence de récurrence (si applicable)
};

#endif // DEPENSE_H


