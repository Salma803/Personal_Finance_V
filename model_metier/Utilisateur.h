/**
 * @file Utilisateur.h
 * @brief Classe représentant un utilisateur du système
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef UTILISATEUR_H
#define UTILISATEUR_H

#include <QString>
#include <QList>
#include <QUuid>

class Compte;

/**
 * @class Utilisateur
 * @brief Représente un utilisateur du système de gestion de budget
 * 
 * Un utilisateur possède une liste de comptes (courant, épargne, etc.).
 */
class Utilisateur {
public:
    /**
     * @brief Constructeur
     * @param nom Le nom de l'utilisateur
     */
    explicit Utilisateur(const QString& nom);

    /**
     * @brief Destructeur
     */
    ~Utilisateur();

    // Getters
    QUuid getId() const { return m_id; }
    QString getNom() const { return m_nom; }
    QList<Compte*> getComptes() const { return m_comptes; }

    // Setters
    void setNom(const QString& nom) { m_nom = nom; }

    /**
     * @brief Ajoute un compte à l'utilisateur
     * @param compte Le compte à ajouter
     */
    void ajouterCompte(Compte* compte);

    /**
     * @brief Supprime un compte de l'utilisateur
     * @param compte Le compte à supprimer
     */
    void supprimerCompte(Compte* compte);

private:
    QUuid m_id;                ///< Identifiant unique de l'utilisateur
    QString m_nom;             ///< Nom de l'utilisateur
    QList<Compte*> m_comptes;  ///< Liste des comptes de l'utilisateur
};

#endif // UTILISATEUR_H


