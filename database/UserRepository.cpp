#include "UserRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Utilisateur.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

UserRepository::UserRepository()
{
}

bool UserRepository::insert(Utilisateur* user)
{
    if (!user) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("INSERT INTO utilisateurs (id, nom) VALUES (:id, :nom)");

    query.bindValue(":id", user->getId().toString());
    query.bindValue(":nom", user->getNom());

    if (!query.exec()) {
        qDebug() << "Erreur insertion utilisateur:" << query.lastError().text();
        return false;
    }

    return true;
}

Utilisateur* UserRepository::findDefault()
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.exec("SELECT * FROM utilisateurs LIMIT 1");

    if (!query.next()) {
        return nullptr;
    }

    QString id = query.value("id").toString();
    QString nom = query.value("nom").toString();

    Utilisateur* user = new Utilisateur(nom);
    // Note: l'ID devrait être récupéré depuis la DB, mais pour simplifier
    // on garde l'implémentation actuelle
    return user;
}

Utilisateur* UserRepository::findById(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM utilisateurs WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    QString nom = query.value("nom").toString();
    Utilisateur* user = new Utilisateur(nom);
    return user;
}

