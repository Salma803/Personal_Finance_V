#include "OperationRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Operation.h"
#include "../model_metier/Revenu.h"
#include "../model_metier/Depense.h"
#include "../model_metier/Frequence.h"
#include "../model_metier/Compte.h"
#include "../model_metier/Categorie.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QDate>

OperationRepository::OperationRepository()
{
}

bool OperationRepository::insert(Operation* operation)
{
    if (!operation) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    // NOTE: Les opérations récurrentes sont gérées dans recurring_operations
    query.prepare(R"(
        INSERT INTO operations (id, nom, date, montant, type, compte_id, categorie_id, provenance)
        VALUES (:id, :nom, :date, :montant, :type, :compte_id, :categorie_id, :provenance)
    )");

    query.bindValue(":id", operation->getId().toString());
    query.bindValue(":nom", operation->getNom());
    query.bindValue(":date", operation->getDate().toString(Qt::ISODate));
    query.bindValue(":montant", operation->getMontant());
    query.bindValue(":compte_id", operation->getCompte()->getId().toString());
    
    if (operation->getCategorie()) {
        query.bindValue(":categorie_id", operation->getCategorie()->getId().toString());
    } else {
        query.bindValue(":categorie_id", QVariant());
    }

    Revenu* revenu = dynamic_cast<Revenu*>(operation);
    Depense* depense = dynamic_cast<Depense*>(operation);

    if (revenu) {
        query.bindValue(":type", "Revenu");
        query.bindValue(":provenance", revenu->getProvenance());
    } else if (depense) {
        query.bindValue(":type", "Depense");
        query.bindValue(":provenance", QVariant());
        // Vérifier que les dépenses ont une catégorie (règle métier)
        if (!depense->getCategorie()) {
            qDebug() << "Erreur: une dépense doit avoir une catégorie";
            return false;
        }
    } else {
        return false;
    }

    if (!query.exec()) {
        qDebug() << "Erreur insertion opération:" << query.lastError().text();
        return false;
    }

    return true;
}

bool OperationRepository::update(Operation* operation)
{
    if (!operation) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    // NOTE: Les opérations récurrentes sont gérées dans recurring_operations
    query.prepare(R"(
        UPDATE operations 
        SET nom = :nom, date = :date, montant = :montant, compte_id = :compte_id, 
            categorie_id = :categorie_id, provenance = :provenance
        WHERE id = :id
    )");

    query.bindValue(":id", operation->getId().toString());
    query.bindValue(":nom", operation->getNom());
    query.bindValue(":date", operation->getDate().toString(Qt::ISODate));
    query.bindValue(":montant", operation->getMontant());
    query.bindValue(":compte_id", operation->getCompte()->getId().toString());
    
    if (operation->getCategorie()) {
        query.bindValue(":categorie_id", operation->getCategorie()->getId().toString());
    } else {
        query.bindValue(":categorie_id", QVariant());
    }

    Revenu* revenu = dynamic_cast<Revenu*>(operation);
    Depense* depense = dynamic_cast<Depense*>(operation);

    if (revenu) {
        query.bindValue(":provenance", revenu->getProvenance());
    } else if (depense) {
        query.bindValue(":provenance", QVariant());
        // Vérifier que les dépenses ont une catégorie (règle métier)
        if (!depense->getCategorie()) {
            qDebug() << "Erreur: une dépense doit avoir une catégorie";
            return false;
        }
    } else {
        return false;
    }

    if (!query.exec()) {
        qDebug() << "Erreur mise à jour opération:" << query.lastError().text();
        return false;
    }

    return true;
}

bool OperationRepository::remove(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM operations WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression opération:" << query.lastError().text();
        return false;
    }

    return true;
}

Operation* OperationRepository::findById(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM operations WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    // Pour créer l'opération, il faudrait aussi charger le compte et la catégorie
    // Cette implémentation est simplifiée - dans un vrai projet, il faudrait
    // utiliser les repositories correspondants
    // Pour l'instant, on retourne nullptr car cela nécessite des dépendances
    // entre repositories
    return nullptr;
}

QList<Operation*> OperationRepository::findByCompte(const QUuid& compteId)
{
    QList<Operation*> operations;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM operations WHERE compte_id = :compte_id");
    query.bindValue(":compte_id", compteId.toString());

    if (!query.exec()) {
        return operations;
    }

    // Même remarque que pour findById - implémentation simplifiée
    return operations;
}

QList<Operation*> OperationRepository::findAll()
{
    QList<Operation*> operations;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.exec("SELECT * FROM operations");

    // Même remarque que pour findById - implémentation simplifiée
    return operations;
}


