#include "CategoryRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Categorie.h"
#include "../model_metier/Utilisateur.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

CategoryRepository::CategoryRepository()
{
}

bool CategoryRepository::insert(Categorie* categorie, Utilisateur* user)
{
    if (!categorie) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare(R"(
        INSERT INTO categories (id, nom, parent_id, user_id)
        VALUES (:id, :nom, :parent_id, :user_id)
    )");

    query.bindValue(":id", categorie->getId().toString());
    query.bindValue(":nom", categorie->getNom());
    
    if (categorie->getParent()) {
        query.bindValue(":parent_id", categorie->getParent()->getId().toString());
    } else {
        query.bindValue(":parent_id", QVariant());
    }

    if (user) {
        query.bindValue(":user_id", user->getId().toString());
    } else {
        query.bindValue(":user_id", QVariant()); // Catégorie par défaut
    }

    if (!query.exec()) {
        qDebug() << "Erreur insertion catégorie:" << query.lastError().text();
        return false;
    }

    return true;
}

bool CategoryRepository::remove(const QUuid& id)
{
    // Vérifier que ce n'est pas une catégorie par défaut (user_id NULL)
    QSqlQuery checkQuery(DatabaseManager::getInstance().getDatabase());
    checkQuery.prepare("SELECT user_id FROM categories WHERE id = :id");
    checkQuery.bindValue(":id", id.toString());
    
    if (checkQuery.exec() && checkQuery.next()) {
        if (checkQuery.value("user_id").isNull()) {
            qDebug() << "Impossible de supprimer une catégorie par défaut";
            return false;
        }
    }

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM categories WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression catégorie:" << query.lastError().text();
        return false;
    }

    return true;
}

QList<Categorie*> CategoryRepository::findDefaultCategories()
{
    QList<Categorie*> categories;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.exec("SELECT * FROM categories WHERE user_id IS NULL");

    while (query.next()) {
        QString nom = query.value("nom").toString();
        Categorie* categorie = new Categorie(nom);
        categories.append(categorie);
    }

    return categories;
}

QList<Categorie*> CategoryRepository::findByUser(const QUuid& userId)
{
    QList<Categorie*> categories;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM categories WHERE user_id = :user_id");
    query.bindValue(":user_id", userId.toString());

    if (!query.exec()) {
        return categories;
    }

    while (query.next()) {
        QString nom = query.value("nom").toString();
        Categorie* categorie = new Categorie(nom);
        categories.append(categorie);
    }

    return categories;
}

QList<Categorie*> CategoryRepository::findAll(const QUuid& userId)
{
    QList<Categorie*> categories;
    
    // Catégories par défaut
    categories.append(findDefaultCategories());
    
    // Catégories personnalisées
    categories.append(findByUser(userId));

    return categories;
}

Categorie* CategoryRepository::findById(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM categories WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    QString nom = query.value("nom").toString();
    Categorie* categorie = new Categorie(nom);
    return categorie;
}

