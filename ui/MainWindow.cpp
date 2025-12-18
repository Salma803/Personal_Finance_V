#include "MainWindow.h"
#include "ui_MainWindow.h"

#include "../qt_models/OperationTableModel.h"
#include "../qt_models/CompteListModel.h"
#include "../database/DatabaseManager.h"
#include "../database/OperationRepository.h"
#include "../database/CompteRepository.h"
#include "../model_metier/Operation.h"
#include "../model_metier/Revenu.h"
#include "../model_metier/Depense.h"
#include "../model_metier/Compte.h"
#include "../model_metier/CompteCourant.h"
#include "../model_metier/Categorie.h"
#include "../model_metier/Frequence.h"
#include "../model_metier/CompteEpargne.h"
#include "../model_metier/CompteCourant.h"


#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDate>
#include <QDebug>
#include <QRegularExpression>
#include <QPushButton>
#include <QAction>
#include <QItemSelectionModel>



MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , m_operationModel(nullptr)
    , m_compteModel(nullptr)
    , m_proxyModel(nullptr)
    , m_operationRepo(nullptr)
    , m_compteRepo(nullptr)
{
    ui->setupUi(this);

    // Initialiser la base de données
    DatabaseManager::getInstance().openDatabase();

    // Initialiser les repositories
    m_operationRepo = new OperationRepository();
    m_compteRepo = new CompteRepository();

    // Initialiser les modèles Qt
    setupModels();

    // Charger les données
    loadData();

    // Connecter les signaux et slots
    setupConnections();

    // Initialiser l'UI
    setupUI();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete m_operationRepo;
    delete m_compteRepo;
    // Les modèles Qt seront supprimés automatiquement par leur parent
}

void MainWindow::setupUI()
{
    // Configurer la table des opérations
    ui->tableViewOperations->setModel(m_proxyModel);
    ui->tableViewOperations->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableViewOperations->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableViewOperations->setAlternatingRowColors(true);
    ui->tableViewOperations->resizeColumnsToContents();

    // Masquer la colonne ID
    ui->tableViewOperations->hideColumn(OperationTableModel::COL_ID);

    // Configurer la liste des comptes
    ui->tableViewAccounts->setModel(m_compteModel);
}

void MainWindow::setupModels()
{
    // Créer le modèle d'opérations
    m_operationModel = new OperationTableModel(this);

    // Créer le modèle proxy pour le filtrage
    m_proxyModel = new QSortFilterProxyModel(this);
    m_proxyModel->setSourceModel(m_operationModel);
    m_proxyModel->setFilterKeyColumn(OperationTableModel::COL_NOM);
    m_proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);

    // Créer le modèle de comptes
    m_compteModel = new CompteListModel(this);
}

void MainWindow::loadData()
{
    // Charger les comptes
    QList<Compte*> comptes = m_compteRepo->findAll();
    m_compteModel->setComptes(comptes);

    // Pour les opérations, on devrait charger depuis le repository
    // Pour l'instant, on crée quelques données de test
    // Dans une vraie application, on chargerait depuis la DB via le repository
}

void MainWindow::setupConnections()
{
    // ===== OPERATIONS =====
    connect(ui->pushButtonAddIncome, &QPushButton::clicked,
            this, &MainWindow::onAjouterRevenu);

    connect(ui->pushButtonAddExpense, &QPushButton::clicked,
            this, &MainWindow::onAjouterDepense);


    connect(ui->pushButtonEditOperation, &QPushButton::clicked,
            this, &MainWindow::onModifierOperation);

    connect(ui->pushButtonDeleteOperation, &QPushButton::clicked,
            this, &MainWindow::onSupprimerOperation);

    connect(ui->pushButtonFilterOperations, &QPushButton::clicked,
            this, &MainWindow::onFiltrerOperations);


    connect(ui->tableViewOperations->selectionModel(),
            &QItemSelectionModel::selectionChanged,
            this, &MainWindow::onOperationSelected);

    // ===== COMPTES =====
    connect(ui->pushButtonAddAccount, &QPushButton::clicked,
            this, &MainWindow::onCreerCompte);

    connect(ui->pushButtonDeleteAccount, &QPushButton::clicked,
            this, &MainWindow::onSupprimerCompte);

    connect(ui->pushButtonTransfer, &QPushButton::clicked,
            this, &MainWindow::onTransfererCompte);

    // ===== MENU =====
    connect(ui->actionExporter, &QAction::triggered,
            this, &MainWindow::onExporter);

    connect(ui->actionQuitter, &QAction::triggered,
            this, &QWidget::close);
}


void MainWindow::onOperationSelected()
{
    QModelIndexList selectedIndexes =
        ui->tableViewOperations->selectionModel()->selectedRows();

    if (selectedIndexes.isEmpty()) {
        // Réinitialiser les détails
        ui->labelOperationName->setText("-");
        ui->labelOperationDate->setText("-");
        ui->labelOperationAmount->setText("-");
        ui->labelOperationType->setText("-");
        ui->labelOperationCategory->setText("-");
        return;
    }

    QModelIndex proxyIndex = selectedIndexes.first();
    QModelIndex sourceIndex = m_proxyModel->mapToSource(proxyIndex);

    Operation* operation = m_operationModel->getOperation(sourceIndex.row());
    if (!operation) {
        return;
    }

    ui->labelOperationName->setText(operation->getNom());
    ui->labelOperationDate->setText(operation->getDate().toString(Qt::ISODate));
    ui->labelOperationAmount->setText(
        QString::number(operation->getMontant(), 'f', 2) + " €"
        );

    if (dynamic_cast<Revenu*>(operation)) {
        ui->labelOperationType->setText("Revenu");
    } else if (dynamic_cast<Depense*>(operation)) {
        ui->labelOperationType->setText("Dépense");
    } else {
        ui->labelOperationType->setText("Inconnu");
    }

    if (operation->getCategorie()) {
        ui->labelOperationCategory->setText(operation->getCategorie()->getNom());
    } else {
        ui->labelOperationCategory->setText("-");
    }
}

void MainWindow::onAjouterRevenu()
{
    QModelIndexList selected =
        ui->tableViewAccounts->selectionModel()->selectedRows();

    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez sélectionner un compte.");
        return;
    }

    Compte* compte = m_compteModel->getCompte(selected.first().row());
    if (!compte) return;

    bool ok;
    QString nom = QInputDialog::getText(this, "Nouveau revenu",
                                        "Nom :", QLineEdit::Normal, "", &ok);
    if (!ok || nom.isEmpty()) return;

    double montant = QInputDialog::getDouble(this, "Montant",
                                             "Montant :", 0, 0, 1e9, 2, &ok);
    if (!ok) return;

    QString provenance = QInputDialog::getText(this, "Provenance",
                                               "Source :", QLineEdit::Normal, "", &ok);
    if (!ok) return;

    Categorie* categorie = new Categorie("Revenu");

    Operation* revenu = new Revenu(
        nom,
        QDate::currentDate(),
        montant,
        compte,
        categorie,
        provenance
        );

    compte->ajouterOperation(revenu);
    m_operationModel->addOperation(revenu);
    m_operationRepo->insert(revenu);
    m_compteRepo->update(compte);
}
void MainWindow::onAjouterDepense()
{
    QModelIndexList selected =
        ui->tableViewAccounts->selectionModel()->selectedRows();

    if (selected.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez sélectionner un compte.");
        return;
    }

    Compte* compte = m_compteModel->getCompte(selected.first().row());
    if (!compte) return;

    bool ok;
    QString nom = QInputDialog::getText(this, "Nouvelle dépense",
                                        "Nom :", QLineEdit::Normal, "", &ok);
    if (!ok || nom.isEmpty()) return;

    double montant = QInputDialog::getDouble(this, "Montant",
                                             "Montant :", 0, 0, 1e9, 2, &ok);
    if (!ok) return;

    Categorie* categorie = new Categorie("Général");

    Operation* depense = new Depense(
        nom,
        QDate::currentDate(),
        montant,
        compte,
        categorie,
        false,
        Frequence::Mensuelle
        );

    compte->ajouterOperation(depense);
    m_operationModel->addOperation(depense);
    m_operationRepo->insert(depense);
    m_compteRepo->update(compte);
}


void MainWindow::onModifierOperation()
{
    QModelIndexList selectedIndexes = ui->tableViewOperations->selectionModel()->selectedRows();
    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une opération à modifier.");
        return;
    }

    QModelIndex proxyIndex = selectedIndexes.first();
    QModelIndex sourceIndex = m_proxyModel->mapToSource(proxyIndex);
    Operation* operation = m_operationModel->getOperation(sourceIndex.row());

    if (operation) {
        // Édition via setData (édition in-place)
        ui->tableViewOperations->edit(proxyIndex);
        m_operationRepo->update(operation);
    }
}

void MainWindow::onSupprimerOperation()
{
    QModelIndexList selectedIndexes = ui->tableViewOperations->selectionModel()->selectedRows();
    if (selectedIndexes.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une opération à supprimer.");
        return;
    }

    int ret = QMessageBox::question(this, "Confirmation", "Voulez-vous vraiment supprimer cette opération?",
                                     QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) {
        return;
    }

    QModelIndex proxyIndex = selectedIndexes.first();
    QModelIndex sourceIndex = m_proxyModel->mapToSource(proxyIndex);
    Operation* operation = m_operationModel->getOperation(sourceIndex.row());

    if (operation) {
        // Supprimer de la base de données
        m_operationRepo->remove(operation->getId());

        // Supprimer du compte
        if (operation->getCompte()) {
            operation->getCompte()->supprimerOperation(operation);
            m_compteRepo->update(operation->getCompte());
        }

        // Supprimer du modèle
        m_operationModel->removeRows(sourceIndex.row(), 1);
    }
}

void MainWindow::onCreerCompte()
{
    bool ok;
    QString nom = QInputDialog::getText(this, "Nouveau Compte", "Nom du compte:", QLineEdit::Normal, "", &ok);
    if (!ok || nom.isEmpty()) return;

    QStringList types;
    types << "Compte Courant" << "Compte Épargne";
    QString type = QInputDialog::getItem(this, "Nouveau Compte", "Type:", types, 0, false, &ok);
    if (!ok) return;

    Compte* compte = nullptr;
    if (type == "Compte Courant") {
        compte = new CompteCourant(nom);
    } else {
        compte = new CompteEpargne(nom);
    }

    // Ajouter au modèle
    m_compteModel->addCompte(compte);

    // Sauvegarder dans la base de données
    m_compteRepo->insert(compte);
}

void MainWindow::onSupprimerCompte()
{
    QModelIndexList selectedRows =
        ui->tableViewAccounts->selectionModel()->selectedRows();

    if (selectedRows.isEmpty()) {
        QMessageBox::warning(this, "Erreur",
                             "Veuillez sélectionner un compte à supprimer.");
        return;
    }

    int ret = QMessageBox::question(
        this,
        "Confirmation",
        "Voulez-vous vraiment supprimer ce compte ?\n"
        "Toutes les opérations associées seront également supprimées.",
        QMessageBox::Yes | QMessageBox::No
        );

    if (ret != QMessageBox::Yes)
        return;

    int row = selectedRows.first().row();
    Compte* compte = m_compteModel->getCompte(row);

    if (!compte)
        return;

    // Suppression en base
    m_compteRepo->remove(compte->getId());

    // Suppression dans le modèle Qt
    m_compteModel->removeRows(row, 1);
}


void MainWindow::onFiltrerOperations()
{
    QString filterText = ui->lineEditFilterOperations->text();

    m_proxyModel->setFilterRegularExpression(
        QRegularExpression(
            filterText,
            QRegularExpression::CaseInsensitiveOption
            )
        );
}


void MainWindow::onAfficherBudget()
{
    // Afficher le budget mensuel (implémentation simplifiée)
    QMessageBox::information(this, "Budget Mensuel", "Fonctionnalité d'affichage du budget mensuel.\nÀ implémenter selon les besoins spécifiques.");
}
void MainWindow::onTransfererCompte()
{
    QMessageBox::information(this,
                             "Transfert",
                             "Fonctionnalité de transfert à implémenter.");
}
void MainWindow::onExporter()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter les données", "", "JSON Files (*.json)");
    if (fileName.isEmpty()) {
        return;
    }

    // Exporter au format JSON
    QJsonArray operationsArray;
    QList<Operation*> operations = m_operationModel->getOperations();

    for (Operation* op : operations) {
        QJsonObject obj;
        obj["id"] = op->getId().toString();
        obj["nom"] = op->getNom();
        obj["date"] = op->getDate().toString(Qt::ISODate);
        obj["montant"] = op->getMontant();
        obj["compte"] = op->getCompte() ? op->getCompte()->getNom() : "";
        obj["categorie"] = op->getCategorie() ? op->getCategorie()->getNom() : "";

        if (dynamic_cast<Revenu*>(op)) {
            obj["type"] = "Revenu";
            obj["provenance"] = dynamic_cast<Revenu*>(op)->getProvenance();
        } else if (dynamic_cast<Depense*>(op)) {
            obj["type"] = "Depense";
            obj["est_recurrente"] = dynamic_cast<Depense*>(op)->getEstRecurrente();
        }

        operationsArray.append(obj);
    }

    QJsonDocument doc(operationsArray);
    QFile file(fileName);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        QMessageBox::information(this, "Export", "Données exportées avec succès.");
    } else {
        QMessageBox::critical(this, "Erreur", "Impossible d'écrire le fichier.");
    }
}

