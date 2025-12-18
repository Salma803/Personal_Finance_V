#include "CompteRepository.h"
#include "DatabaseManager.h"
#include "../model_metier/Compte.h"
#include "../model_metier/CompteCourant.h"
#include "../model_metier/CompteEpargne.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

CompteRepository::CompteRepository()
{
}

bool CompteRepository::insert(Compte* compte)
{
    if (!compte) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    // NOTE: Le solde n'est PAS stocké en base, il est calculé dynamiquement
    query.prepare(R"(
        INSERT INTO comptes (id, nom, type, utilisateur_id)
        VALUES (:id, :nom, :type, :utilisateur_id)
    )");

    query.bindValue(":id", compte->getId().toString());
    query.bindValue(":nom", compte->getNom());

    QString type;
    if (dynamic_cast<CompteCourant*>(compte)) {
        type = "CompteCourant";
    } else if (dynamic_cast<CompteEpargne*>(compte)) {
        type = "CompteEpargne";
    } else {
        return false;
    }

    query.bindValue(":type", type);
    // NOTE: utilisateur_id devrait être passé en paramètre
    // Pour l'instant, on récupère l'utilisateur par défaut
    // Dans une vraie application, on passerait l'utilisateur en paramètre
    query.bindValue(":utilisateur_id", QVariant()); // À adapter pour utiliser l'utilisateur par défaut

    if (!query.exec()) {
        qDebug() << "Erreur insertion compte:" << query.lastError().text();
        return false;
    }

    return true;
}

bool CompteRepository::update(Compte* compte)
{
    if (!compte) return false;

    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    // NOTE: Le solde n'est PAS stocké en base, il est calculé dynamiquement
    query.prepare(R"(
        UPDATE comptes 
        SET nom = :nom
        WHERE id = :id
    )");

    query.bindValue(":id", compte->getId().toString());
    query.bindValue(":nom", compte->getNom());

    if (!query.exec()) {
        qDebug() << "Erreur mise à jour compte:" << query.lastError().text();
        return false;
    }

    return true;
}

bool CompteRepository::remove(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("DELETE FROM comptes WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec()) {
        qDebug() << "Erreur suppression compte:" << query.lastError().text();
        return false;
    }

    return true;
}

Compte* CompteRepository::findById(const QUuid& id)
{
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM comptes WHERE id = :id");
    query.bindValue(":id", id.toString());

    if (!query.exec() || !query.next()) {
        return nullptr;
    }

    QString nom = query.value("nom").toString();
    QString type = query.value("type").toString();
    // NOTE: Le solde n'est PAS stocké en base, il sera calculé dynamiquement

    Compte* compte = nullptr;
    if (type == "CompteCourant") {
        compte = new CompteCourant(nom);
    } else if (type == "CompteEpargne") {
        compte = new CompteEpargne(nom);
    }

    // Le solde sera recalculé après chargement des opérations et transferts
    return compte;
}

QList<Compte*> CompteRepository::findByUtilisateur(const QUuid& utilisateurId)
{
    QList<Compte*> comptes;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.prepare("SELECT * FROM comptes WHERE utilisateur_id = :utilisateur_id");
    query.bindValue(":utilisateur_id", utilisateurId.toString());

    if (!query.exec()) {
        return comptes;
    }

    while (query.next()) {
        QString nom = query.value("nom").toString();
        QString type = query.value("type").toString();
        // NOTE: Le solde n'est PAS stocké en base, il sera calculé dynamiquement

        Compte* compte = nullptr;
        if (type == "CompteCourant") {
            compte = new CompteCourant(nom);
        } else if (type == "CompteEpargne") {
            compte = new CompteEpargne(nom);
        }

        if (compte) {
            comptes.append(compte);
        }
    }

    return comptes;
}

QList<Compte*> CompteRepository::findAll()
{
    QList<Compte*> comptes;
    QSqlQuery query(DatabaseManager::getInstance().getDatabase());
    query.exec("SELECT * FROM comptes");

    while (query.next()) {
        QString nom = query.value("nom").toString();
        QString type = query.value("type").toString();
        // NOTE: Le solde n'est PAS stocké en base, il sera calculé dynamiquement

        Compte* compte = nullptr;
        if (type == "CompteCourant") {
            compte = new CompteCourant(nom);
        } else if (type == "CompteEpargne") {
            compte = new CompteEpargne(nom);
        }

        if (compte) {
            comptes.append(compte);
        }
    }

    return comptes;
}


