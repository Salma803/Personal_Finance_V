/**
 * @file Transfert.h
 * @brief Classe représentant un transfert entre deux comptes
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef TRANSFERT_H
#define TRANSFERT_H

#include <QDate>
#include <QUuid>

class Compte;

/**
 * @class Transfert
 * @brief Représente un transfert d'argent entre deux comptes
 * 
 * Un transfert relie un compte source et un compte destination.
 * Il n'hérite pas d'Operation car c'est une opération interne
 * qui affecte deux comptes simultanément.
 */
class Transfert {
public:
    /**
     * @brief Constructeur
     * @param montant Le montant transféré
     * @param date La date du transfert
     * @param source Le compte source (débité)
     * @param destination Le compte destination (crédité)
     */
    Transfert(double montant, const QDate& date, Compte* source, Compte* destination);

    // Getters
    QUuid getId() const { return m_id; }
    double getMontant() const { return m_montant; }
    QDate getDate() const { return m_date; }
    Compte* getSource() const { return m_source; }
    Compte* getDestination() const { return m_destination; }

    // Setters
    void setMontant(double montant) { m_montant = montant > 0 ? montant : 0; }
    void setDate(const QDate& date) { m_date = date; }
    void setSource(Compte* source) { m_source = source; }
    void setDestination(Compte* destination) { m_destination = destination; }

private:
    QUuid m_id;          ///< Identifiant unique du transfert
    double m_montant;    ///< Montant transféré
    QDate m_date;        ///< Date du transfert
    Compte* m_source;    ///< Compte source (débité)
    Compte* m_destination; ///< Compte destination (crédité)
};

#endif // TRANSFERT_H


