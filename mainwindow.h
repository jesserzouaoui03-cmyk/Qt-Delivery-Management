#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStandardItemModel>
#include <QModelIndex>
#include <QString>

// Qt Charts pour les statistiques (facultatif)
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QChart>
using namespace QtCharts;

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // ======== Clients ========
    void on_btnClientAjouter_clicked();
    void on_btnClientModifier_clicked();
    void on_btnClientSupprimer_clicked();
    void on_tableClients_clicked(const QModelIndex &index);
    void on_btnTrierClients_clicked();
    void rechercherClientsParNom(const QString &texte);
    void on_btnExporterPDF_clicked();

    // ======== Commandes ========
    void on_btnCommandeAjouter_clicked();
    void on_btnCommandeModifier_clicked();
    void on_btnCommandeSupprimer_clicked();
    void on_tableCommandes_clicked(const QModelIndex &index);

    // ======== Autres (optionnels) ========
    void on_btnAfficherCommandes_clicked();
    void on_btnAfficherStats_clicked();   // ✅ corrige ton erreur ici

private:
    Ui::MainWindow *ui;

    // Modèles pour les QTableView
    QStandardItemModel *commandesModel {nullptr};
    QStandardItemModel *clientModel {nullptr};

    // Sélections courantes
    QModelIndex selectedCommandeIndex;
    QModelIndex selectedClientIndex;

    // État d'édition côté Client
    bool isEditingClient {false};

    // Utilitaires internes
    void afficherDrivers();
    void chargerClientsDepuisBD();
    void chargerCommandesDepuisBD();
    void chargerCommandesPourClient(const QString&);

    // Statistiques
    void afficherStats();
};

#endif // MAINWINDOW_H
