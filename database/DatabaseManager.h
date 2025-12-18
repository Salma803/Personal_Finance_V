/**
 * @file DatabaseManager.h
 * @brief Gestionnaire de la base de données SQLite
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef DATABASEMANAGER_H
#define DATABASEMANAGER_H

#include <QSqlDatabase>
#include <QString>

/**
 * @class DatabaseManager
 * @brief Gère la connexion à la base de données SQLite et la création du schéma
 * 
 * Singleton qui assure l'ouverture et la configuration de la base de données.
 * Crée toutes les tables nécessaires au démarrage.
 */
class DatabaseManager {
public:
    /**
     * @brief Instance unique du gestionnaire (Singleton)
     * @return Référence vers l'instance unique
     */
    static DatabaseManager& getInstance();

    /**
     * @brief Obtient la connexion à la base de données
     * @return Référence vers la base de données
     */
    QSqlDatabase& getDatabase() { return m_database; }

    /**
     * @brief Ouvre la connexion à la base de données
     * @param databasePath Chemin vers le fichier de base de données
     * @return true si l'ouverture réussit, false sinon
     */
    bool openDatabase(const QString& databasePath = "financeapp.db");

    /**
     * @brief Crée toutes les tables nécessaires
     * @return true si la création réussit, false sinon
     */
    bool createTables();

private:
    /**
     * @brief Constructeur privé (Singleton)
     */
    DatabaseManager();

    /**
     * @brief Destructeur
     */
    ~DatabaseManager();

    // Interdire la copie et l'affectation
    DatabaseManager(const DatabaseManager&) = delete;
    DatabaseManager& operator=(const DatabaseManager&) = delete;

    QSqlDatabase m_database;  ///< Connexion à la base de données SQLite

    /**
     * @brief Crée la table des utilisateurs
     */
    bool createUtilisateurTable();

    /**
     * @brief Crée la table des comptes
     */
    bool createCompteTable();

    /**
     * @brief Crée la table des catégories
     */
    bool createCategorieTable();

    /**
     * @brief Crée la table des opérations
     */
    bool createOperationTable();

    /**
     * @brief Crée la table des transferts
     */
    bool createTransfertTable();

    /**
     * @brief Crée la table des budgets
     */
    bool createBudgetTable();

    /**
     * @brief Crée la table des opérations récurrentes
     */
    bool createRecurringOperationTable();

    /**
     * @brief Initialise les données par défaut (utilisateur, catégories)
     */
    bool initializeDefaultData();
};

#endif // DATABASEMANAGER_H


