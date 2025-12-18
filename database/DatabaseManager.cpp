#include "DatabaseManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QUuid>

DatabaseManager::DatabaseManager()
{
    m_database = QSqlDatabase::addDatabase("QSQLITE");
}

DatabaseManager::~DatabaseManager()
{
    if (m_database.isOpen()) {
        m_database.close();
    }
}

DatabaseManager& DatabaseManager::getInstance()
{
    static DatabaseManager instance;
    return instance;
}

bool DatabaseManager::openDatabase(const QString& databasePath)
{
    QString path = databasePath;
    if (path.isEmpty()) {
        // Utiliser un emplacement par défaut
        QString dataPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir dir;
        if (!dir.exists(dataPath)) {
            dir.mkpath(dataPath);
        }
        path = dataPath + "/financeapp.db";
    }

    m_database.setDatabaseName(path);
    
    if (!m_database.open()) {
        qDebug() << "Erreur d'ouverture de la base de données:" << m_database.lastError().text();
        return false;
    }

    // Activer les clés étrangères
    QSqlQuery query(m_database);
    query.exec("PRAGMA foreign_keys = ON");

    if (!createTables()) {
        return false;
    }

    // Initialiser les données par défaut (utilisateur, catégories)
    return initializeDefaultData();
}

bool DatabaseManager::createTables()
{
    return createUtilisateurTable() &&
           createCompteTable() &&
           createCategorieTable() &&
           createOperationTable() &&
           createTransfertTable() &&
           createBudgetTable() &&
           createRecurringOperationTable();
}

bool DatabaseManager::createUtilisateurTable()
{
    QSqlQuery query(m_database);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS utilisateurs (
            id TEXT PRIMARY KEY,
            nom TEXT NOT NULL
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table utilisateurs:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createCompteTable()
{
    QSqlQuery query(m_database);
    // NOTE: Le solde n'est PAS stocké en base, il est calculé dynamiquement
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS comptes (
            id TEXT PRIMARY KEY,
            nom TEXT NOT NULL,
            type TEXT NOT NULL CHECK(type IN ('CompteCourant', 'CompteEpargne')),
            utilisateur_id TEXT NOT NULL,
            FOREIGN KEY (utilisateur_id) REFERENCES utilisateurs(id) ON DELETE CASCADE
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table comptes:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createCategorieTable()
{
    QSqlQuery query(m_database);
    // user_id NULL = catégorie par défaut (non supprimable)
    // user_id NOT NULL = catégorie personnalisée (liée à un utilisateur)
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS categories (
            id TEXT PRIMARY KEY,
            nom TEXT NOT NULL,
            parent_id TEXT,
            user_id TEXT,
            FOREIGN KEY (parent_id) REFERENCES categories(id) ON DELETE SET NULL,
            FOREIGN KEY (user_id) REFERENCES utilisateurs(id) ON DELETE CASCADE
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table categories:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createOperationTable()
{
    QSqlQuery query(m_database);
    // categorie_id peut être NULL pour les revenus, mais devrait être NOT NULL pour les dépenses
    // (géré au niveau applicatif, pas au niveau SQL pour garder la flexibilité)
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS operations (
            id TEXT PRIMARY KEY,
            nom TEXT NOT NULL,
            date TEXT NOT NULL,
            montant REAL NOT NULL CHECK(montant > 0),
            type TEXT NOT NULL CHECK(type IN ('Revenu', 'Depense')),
            compte_id TEXT NOT NULL,
            categorie_id TEXT,
            provenance TEXT,
            FOREIGN KEY (compte_id) REFERENCES comptes(id) ON DELETE CASCADE,
            FOREIGN KEY (categorie_id) REFERENCES categories(id) ON DELETE SET NULL
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table operations:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createTransfertTable()
{
    QSqlQuery query(m_database);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS transferts (
            id TEXT PRIMARY KEY,
            montant REAL NOT NULL CHECK(montant > 0),
            date TEXT NOT NULL,
            source_id TEXT NOT NULL,
            destination_id TEXT NOT NULL,
            FOREIGN KEY (source_id) REFERENCES comptes(id) ON DELETE CASCADE,
            FOREIGN KEY (destination_id) REFERENCES comptes(id) ON DELETE CASCADE,
            CHECK(source_id != destination_id)
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table transferts:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createBudgetTable()
{
    QSqlQuery query(m_database);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS budgets (
            id TEXT PRIMARY KEY,
            mois INTEGER NOT NULL CHECK(mois >= 1 AND mois <= 12),
            annee INTEGER NOT NULL,
            categorie_id TEXT NOT NULL,
            montant REAL NOT NULL CHECK(montant >= 0),
            FOREIGN KEY (categorie_id) REFERENCES categories(id) ON DELETE CASCADE,
            UNIQUE(mois, annee, categorie_id)
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table budgets:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::createRecurringOperationTable()
{
    QSqlQuery query(m_database);
    QString sql = R"(
        CREATE TABLE IF NOT EXISTS recurring_operations (
            id TEXT PRIMARY KEY,
            nom TEXT NOT NULL,
            montant REAL NOT NULL CHECK(montant > 0),
            type TEXT NOT NULL CHECK(type IN ('Revenu', 'Depense')),
            compte_id TEXT NOT NULL,
            categorie_id TEXT,
            frequence TEXT NOT NULL CHECK(frequence IN ('Mensuelle', 'Trimestrielle', 'Annuelle')),
            jour INTEGER NOT NULL CHECK(jour >= 1 AND jour <= 31),
            provenance TEXT,
            FOREIGN KEY (compte_id) REFERENCES comptes(id) ON DELETE CASCADE,
            FOREIGN KEY (categorie_id) REFERENCES categories(id) ON DELETE SET NULL
        )
    )";

    if (!query.exec(sql)) {
        qDebug() << "Erreur création table recurring_operations:" << query.lastError().text();
        return false;
    }
    return true;
}

bool DatabaseManager::initializeDefaultData()
{
    QSqlQuery query(m_database);

    // Vérifier si un utilisateur existe, sinon en créer un par défaut
    query.exec("SELECT COUNT(*) FROM utilisateurs");
    if (query.next() && query.value(0).toInt() == 0) {
        QString defaultUserId = QUuid::createUuid().toString();
        query.prepare("INSERT INTO utilisateurs (id, nom) VALUES (:id, :nom)");
        query.bindValue(":id", defaultUserId);
        query.bindValue(":nom", "Utilisateur par défaut");
        if (!query.exec()) {
            qDebug() << "Erreur création utilisateur par défaut:" << query.lastError().text();
            return false;
        }

        // Créer les catégories par défaut (user_id = NULL)
        QStringList defaultCategories = {
            "Alimentation", "Transport", "Logement", "Santé", "Loisirs",
            "Shopping", "Factures", "Autre", "Salaire", "Autres revenus"
        };

        for (const QString& catName : defaultCategories) {
            query.prepare("INSERT INTO categories (id, nom, user_id) VALUES (:id, :nom, NULL)");
            query.bindValue(":id", QUuid::createUuid().toString());
            query.bindValue(":nom", catName);
            if (!query.exec()) {
                qDebug() << "Erreur création catégorie par défaut" << catName << ":" << query.lastError().text();
            }
        }
    }

    return true;
}


