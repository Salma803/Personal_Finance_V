/**
 * @file MainWindow.h
 * @brief Fenêtre principale de l'application FinanceApp
 * @author FinanceApp Team
 * @date 2025
 */

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableView>
#include <QListView>
#include <QSortFilterProxyModel>

class OperationTableModel;
class CompteListModel;
class Operation;
class Compte;
class OperationRepository;
class CompteRepository;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
 * @class MainWindow
 * @brief Fenêtre principale de l'application - Contrôleur MVC
 * 
 * Cette classe agit comme contrôleur dans l'architecture MVC.
 * Elle coordonne l'interaction entre les modèles Qt, les vues,
 * et les repositories pour la persistance.
 * 
 * Aucune logique métier ne doit être présente dans cette classe.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    /**
     * @brief Constructeur
     * @param parent Parent Qt
     */
    explicit MainWindow(QWidget* parent = nullptr);

    /**
     * @brief Destructeur
     */
    ~MainWindow();

private slots:
    /**
     * @brief Slot appelé lorsqu'une opération est sélectionnée
     */
    void onOperationSelected();



    /**
     * @brief Slot pour modifier une opération
     */
    void onModifierOperation();

    /**
     * @brief Slot pour supprimer une opération
     */
    void onSupprimerOperation();

    /**
     * @brief Slot pour créer un nouveau compte
     */
    void onCreerCompte();

    /**
     * @brief Slot pour supprimer un compte
     */
    void onSupprimerCompte();

    /**
     * @brief Slot pour filtrer les opérations
     */
    void onFiltrerOperations();

    /**
     * @brief Slot pour exporter les données (JSON/PDF)
     */
    void onExporter();

    /**
     * @brief Slot pour afficher le budget mensuel
     */
    void onAfficherBudget();
    /**
     * @brief Slot pour transferer entre comptes
     */
    void onTransfererCompte();

    void onAjouterRevenu();
    void onAjouterDepense();


private:
    /**
     * @brief Initialise l'interface utilisateur
     */
    void setupUI();

    /**
     * @brief Initialise les modèles Qt
     */
    void setupModels();

    /**
     * @brief Charge les données depuis la base de données
     */
    void loadData();

    /**
     * @brief Connecte les signaux et slots
     */
    void setupConnections();

    Ui::MainWindow* ui;                          ///< Interface utilisateur générée
    OperationTableModel* m_operationModel;      ///< Modèle pour les opérations
    CompteListModel* m_compteModel;             ///< Modèle pour les comptes
    QSortFilterProxyModel* m_proxyModel;        ///< Modèle proxy pour le filtrage
    OperationRepository* m_operationRepo;       ///< Repository pour les opérations
    CompteRepository* m_compteRepo;             ///< Repository pour les comptes
};

#endif // MAINWINDOW_H
