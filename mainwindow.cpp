#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QtPrintSupport/QPrinter>
#include <QPainter>
#include <QFileDialog>

#include <QStandardItemModel>
#include <QStandardItem>
#include <QDate>
#include <QMessageBox>
#include <QtSql>
#include <QDebug>
#include <QHeaderView>
#include <QVariant>

// ================== CONSTRUCTEUR ==================
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    isEditingClient = false;

    afficherDrivers();

    // ================== TABLE COMMANDES ==================
    commandesModel = new QStandardItemModel(this);
    commandesModel->setColumnCount(4);
    commandesModel->setHeaderData(0, Qt::Horizontal, "ID");
    commandesModel->setHeaderData(1, Qt::Horizontal, "Titre");
    commandesModel->setHeaderData(2, Qt::Horizontal, "Description");
    commandesModel->setHeaderData(3, Qt::Horizontal, "Date Commande");
    ui->tableCommandes->setModel(commandesModel);
    ui->tableCommandes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableCommandes->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableCommandes->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableCommandes->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->tableCommandes, &QTableView::clicked,
            this, &MainWindow::on_tableCommandes_clicked);

    // ================== TABLE CLIENTS ==================
    clientModel = new QStandardItemModel(this);
    clientModel->setColumnCount(4);
    clientModel->setHeaderData(0, Qt::Horizontal, "ID");
    clientModel->setHeaderData(1, Qt::Horizontal, "Nom");
    clientModel->setHeaderData(2, Qt::Horizontal, "Prénom");
    clientModel->setHeaderData(3, Qt::Horizontal, "Âge");
    ui->tableClients->setModel(clientModel);
    ui->tableClients->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    ui->tableClients->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableClients->setSelectionMode(QAbstractItemView::SingleSelection);
    ui->tableClients->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connect(ui->tableClients, &QTableView::clicked,
            this, &MainWindow::on_tableClients_clicked);
    connect(ui->btnTrierClients, &QPushButton::clicked,
            this, &MainWindow::on_btnTrierClients_clicked);
    connect(ui->lineRechercheNom, &QLineEdit::textChanged,
            this, &MainWindow::rechercherClientsParNom);
    connect(ui->btnExporterPDF, &QPushButton::clicked,
            this, &MainWindow::on_btnExporterPDF_clicked);

    // Boutons ajoutés dans le .ui
    connect(ui->btnAfficherStats, &QPushButton::clicked,
            this, &MainWindow::on_btnAfficherStats_clicked);
    connect(ui->btnAfficherCommandes, &QPushButton::clicked,
            this, &MainWindow::on_btnAfficherCommandes_clicked);

    ui->spinClientAge->setMinimum(0);

    if (QSqlDatabase::database().isOpen()) {
        chargerClientsDepuisBD();
        chargerCommandesDepuisBD();
        ui->stackedWidget->setCurrentWidget(ui->pageClientForm);
    } else {
        QMessageBox::warning(this, "Oracle", "Connexion Oracle non ouverte.");
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ================== PILOTES ==================
void MainWindow::afficherDrivers()
{
    QStringList drivers = QSqlDatabase::drivers();
    qDebug() << "Pilotes SQL disponibles :" << drivers;
    if (drivers.contains("QODBC")) {
        qDebug() << "✅ Pilote QODBC disponible.";
    } else {
        qDebug() << "❌ Pilote QODBC manquant.";
    }
}

// ================== CHARGEMENT CLIENTS ==================
void MainWindow::chargerClientsDepuisBD()
{
    if (!QSqlDatabase::database().isOpen()) return;

    clientModel->removeRows(0, clientModel->rowCount());

    QSqlQuery q(QSqlDatabase::database());
    if (!q.exec("SELECT ID, NOM, PRENOM, AGE FROM CLIENT ORDER BY ID")) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }
    while (q.next()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(q.value(0).toString());
        row << new QStandardItem(q.value(1).toString());
        row << new QStandardItem(q.value(2).toString());
        row << new QStandardItem(q.value(3).toString());
        clientModel->appendRow(row);
    }
    q.finish();
}

// ================== CHARGEMENT COMMANDES (toutes) ==================
void MainWindow::chargerCommandesDepuisBD()
{
    if (!QSqlDatabase::database().isOpen()) return;

    commandesModel->removeRows(0, commandesModel->rowCount());

    QSqlQuery q(QSqlDatabase::database());
    if (!q.exec("SELECT ID, TITRE, DESCRIPTION, TO_CHAR(DATE_CMD,'DD/MM/YYYY') "
                "FROM COMMANDES ORDER BY ID")) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }
    while (q.next()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(q.value(0).toString());
        row << new QStandardItem(q.value(1).toString());
        row << new QStandardItem(q.value(2).toString());
        row << new QStandardItem(q.value(3).toString());
        commandesModel->appendRow(row);
    }
    q.finish();
}

// ================== CHARGEMENT COMMANDES (pour un client) ==================
void MainWindow::chargerCommandesPourClient(const QString& clientId)
{
    if (!QSqlDatabase::database().isOpen()) return;

    commandesModel->removeRows(0, commandesModel->rowCount());

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("SELECT ID, TITRE, DESCRIPTION, TO_CHAR(DATE_CMD,'DD/MM/YYYY') "
              "FROM COMMANDES WHERE CLIENT_ID = ? ORDER BY ID");
    q.addBindValue(clientId);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }
    while (q.next()) {
        QList<QStandardItem*> row;
        row << new QStandardItem(q.value(0).toString());
        row << new QStandardItem(q.value(1).toString());
        row << new QStandardItem(q.value(2).toString());
        row << new QStandardItem(q.value(3).toString());
        commandesModel->appendRow(row);
    }
    q.finish();
}

// ================== AJOUT / MAJ CLIENT ==================
void MainWindow::on_btnClientAjouter_clicked()
{
    const QString idStr  = ui->lineClientId->text().trimmed();
    const QString nom    = ui->lineClientNom->text().trimmed();
    const QString prenom = ui->lineClientPrenom->text().trimmed();
    const int age        = ui->spinClientAge->value();

    if (age <= 18) {
        QMessageBox::warning(this, "Âge invalide", "L'âge doit être strictement supérieur à 18.");
        return;
    }

    QSqlQuery query(QSqlDatabase::database());
    bool okPrepare = false;

    if (isEditingClient) {
        okPrepare = query.prepare("UPDATE CLIENT SET NOM = ?, PRENOM = ?, AGE = ? WHERE ID = ?");
        query.addBindValue(nom);
        query.addBindValue(prenom);
        query.addBindValue(age);

        bool idIsNumOk = false;
        const int idNum = idStr.toInt(&idIsNumOk);
        query.addBindValue(idIsNumOk ? QVariant(idNum) : QVariant(idStr));

        isEditingClient = false;
    } else {
        okPrepare = query.prepare("INSERT INTO CLIENT (NOM, PRENOM, AGE) VALUES (?, ?, ?)");
        query.addBindValue(nom);
        query.addBindValue(prenom);
        query.addBindValue(age);
    }

    if (!okPrepare || !query.exec()) {
        const QSqlError e = query.lastError();
        QMessageBox::critical(this, "Erreur Oracle", e.text());
        return;
    }

    chargerClientsDepuisBD();

    ui->lineClientId->clear();
    ui->lineClientNom->clear();
    ui->lineClientPrenom->clear();
    ui->spinClientAge->setValue(19);
    selectedClientIndex = QModelIndex();
    ui->stackedWidget->setCurrentWidget(ui->pageClientTable);
}

// ================== MODIFIER CLIENT ==================
void MainWindow::on_btnClientModifier_clicked()
{
    if (!selectedClientIndex.isValid()) return;

    int row = selectedClientIndex.row();
    ui->lineClientId->setText(clientModel->item(row, 0)->text());
    ui->lineClientNom->setText(clientModel->item(row, 1)->text());
    ui->lineClientPrenom->setText(clientModel->item(row, 2)->text());
    ui->spinClientAge->setValue(clientModel->item(row, 3)->text().toInt());

    isEditingClient = true;
    ui->stackedWidget->setCurrentWidget(ui->pageClientForm);
}

// ================== SUPPRIMER CLIENT ==================
void MainWindow::on_btnClientSupprimer_clicked()
{
    QModelIndexList selection =
        ui->tableClients->selectionModel()
        ? ui->tableClients->selectionModel()->selectedRows()
        : QModelIndexList();

    if (selection.isEmpty()) {
        QMessageBox::information(this, "Suppression", "Veuillez sélectionner un client à supprimer.");
        return;
    }

    const QString idStr = clientModel->item(selection.first().row(), 0)->text();
    if (QMessageBox::question(this, "Confirmation",
                              "Supprimer ce client ? (les commandes liées seront supprimées)",
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes) {
        return;
    }

    QSqlQuery query(QSqlDatabase::database());
    query.prepare("DELETE FROM CLIENT WHERE ID = ?");
    query.addBindValue(idStr);

    if (!query.exec()) {
        QMessageBox::critical(this, "Erreur SQL", query.lastError().text());
        return;
    }

    chargerClientsDepuisBD();
    chargerCommandesDepuisBD();
}

// ================== AUTRES FONCTIONS ==================
void MainWindow::on_tableClients_clicked(const QModelIndex &index)
{
    selectedClientIndex = index;
    const QString clientId = clientModel->item(index.row(), 0)->text();
    chargerCommandesPourClient(clientId);
}

void MainWindow::on_btnTrierClients_clicked()
{
    clientModel->sort(3, Qt::AscendingOrder);
}

void MainWindow::rechercherClientsParNom(const QString &texte)
{
    for (int row = 0; row < clientModel->rowCount(); ++row) {
        QString nom = clientModel->item(row, 1)->text();
        ui->tableClients->setRowHidden(row, !nom.contains(texte, Qt::CaseInsensitive));
    }
}

// ================== EXPORT PDF ==================
void MainWindow::on_btnExporterPDF_clicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, "Exporter en PDF", "", "*.pdf");
    if (fileName.isEmpty()) return;
    if (!fileName.endsWith(".pdf", Qt::CaseInsensitive)) fileName += ".pdf";

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    printer.setPageMargins(QMarginsF(15, 15, 15, 15));

    QPainter painter;
    if (!painter.begin(&printer)) {
        QMessageBox::critical(this, "Erreur", "Impossible de créer le fichier PDF.");
        return;
    }

    int y = 50;
    int rowHeight = 30;
    int colWidth = 120;

    painter.setFont(QFont("Arial", 16, QFont::Bold));
    painter.drawText(0, y, "Liste des Clients");
    y += 40;

    painter.setFont(QFont("Arial", 10, QFont::Bold));
    painter.drawText(0, y, "ID");
    painter.drawText(colWidth, y, "Nom");
    painter.drawText(colWidth * 2, y, "Prénom");
    painter.drawText(colWidth * 3, y, "Âge");
    y += rowHeight;

    painter.setFont(QFont("Arial", 10));
    for (int row = 0; row < clientModel->rowCount(); ++row) {
        painter.drawText(0, y, clientModel->item(row, 0)->text());
        painter.drawText(colWidth, y, clientModel->item(row, 1)->text());
        painter.drawText(colWidth * 2, y, clientModel->item(row, 2)->text());
        painter.drawText(colWidth * 3, y, clientModel->item(row, 3)->text());
        y += rowHeight;
    }

    painter.end();
    QMessageBox::information(this, "Succès", "PDF exporté avec succès !");
}

// ================== COMMANDES : AJOUT ==================
void MainWindow::on_btnCommandeAjouter_clicked()
{
    if (!selectedClientIndex.isValid()) {
        QMessageBox::information(this, "Info", "Sélectionnez un client avant d’ajouter une commande.");
        return;
    }

    QString clientId = clientModel->item(selectedClientIndex.row(), 0)->text();
    QString titre = ui->lineCommandeTitre->text().trimmed();
    QString desc = ui->textCommandeDesc->toPlainText().trimmed();
    QString dateStr = ui->dateCommande->date().toString("dd/MM/yyyy");

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("INSERT INTO COMMANDES (TITRE, DESCRIPTION, DATE_CMD, CLIENT_ID) "
              "VALUES (?, ?, TO_DATE(?, 'DD/MM/YYYY'), ?)");
    q.addBindValue(titre);
    q.addBindValue(desc);
    q.addBindValue(dateStr);
    q.addBindValue(clientId);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }

    chargerCommandesPourClient(clientId);
}

// ================== COMMANDES : MODIFIER ==================
void MainWindow::on_btnCommandeModifier_clicked()
{
    if (!selectedCommandeIndex.isValid()) return;

    QString id   = commandesModel->item(selectedCommandeIndex.row(), 0)->text();
    QString titre = ui->lineCommandeTitre->text();
    QString desc  = ui->textCommandeDesc->toPlainText();
    QString date  = ui->dateCommande->date().toString("dd/MM/yyyy");

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("UPDATE COMMANDES "
              "SET TITRE=?, DESCRIPTION=?, DATE_CMD=TO_DATE(?, 'DD/MM/YYYY') "
              "WHERE ID=?");
    q.addBindValue(titre);
    q.addBindValue(desc);
    q.addBindValue(date);
    q.addBindValue(id);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }

    if (selectedClientIndex.isValid())
        chargerCommandesPourClient(clientModel->item(selectedClientIndex.row(), 0)->text());
    else
        chargerCommandesDepuisBD();
}

// ================== COMMANDES : SUPPRIMER ==================
void MainWindow::on_btnCommandeSupprimer_clicked()
{
    if (!selectedCommandeIndex.isValid()) return;

    QString id = commandesModel->item(selectedCommandeIndex.row(), 0)->text();

    if (QMessageBox::question(this, "Suppression",
                              "Supprimer cette commande ?",
                              QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
        return;

    QSqlQuery q(QSqlDatabase::database());
    q.prepare("DELETE FROM COMMANDES WHERE ID = ?");
    q.addBindValue(id);

    if (!q.exec()) {
        QMessageBox::critical(this, "Erreur SQL", q.lastError().text());
        return;
    }

    if (selectedClientIndex.isValid())
        chargerCommandesPourClient(clientModel->item(selectedClientIndex.row(), 0)->text());
    else
        chargerCommandesDepuisBD();
}

// ================== COMMANDES : CLIC TABLE ==================
void MainWindow::on_tableCommandes_clicked(const QModelIndex &index)
{
    selectedCommandeIndex = index;
    int row = index.row();
    ui->lineCommandeId->setText(commandesModel->item(row, 0)->text());
    ui->lineCommandeTitre->setText(commandesModel->item(row, 1)->text());
    ui->textCommandeDesc->setPlainText(commandesModel->item(row, 2)->text());
    ui->dateCommande->setDate(QDate::fromString(
        commandesModel->item(row, 3)->text(), "dd/MM/yyyy"));
}

// ================== AFFICHER COMMANDES D’UN CLIENT ==================
void MainWindow::on_btnAfficherCommandes_clicked()
{
    if (!selectedClientIndex.isValid()) {
        QMessageBox::information(this, "Information", "Sélectionnez un client d'abord.");
        return;
    }
    QString clientId = clientModel->item(selectedClientIndex.row(), 0)->text();
    chargerCommandesPourClient(clientId);
}

// ================== AFFICHER STATISTIQUES ==================
void MainWindow::on_btnAfficherStats_clicked()
{
    if (!QSqlDatabase::database().isOpen()) {
        QMessageBox::warning(this, "Statistiques", "Connexion Oracle non ouverte.");
        return;
    }

    auto getInt = [](const QString &queryStr) -> int {
        QSqlQuery q(QSqlDatabase::database());
        if (!q.exec(queryStr) || !q.next()) return 0;
        return q.value(0).toInt();
    };

    auto getDouble = [](const QString &queryStr) -> double {
        QSqlQuery q(QSqlDatabase::database());
        if (!q.exec(queryStr) || !q.next()) return 0.0;
        return q.value(0).toDouble();
    };

    int nbClients    = getInt("SELECT COUNT(*) FROM CLIENT");
    int nbCommandes  = getInt("SELECT COUNT(*) FROM COMMANDES");
    double ageMoyen  = getDouble("SELECT AVG(AGE) FROM CLIENT");

    QString msg;
    msg += "📊 Statistiques Générales\n\n";
    msg += QString("• Nombre de clients : %1\n").arg(nbClients);
    msg += QString("• Nombre de commandes : %2\n").arg(nbCommandes);
    msg += QString("• Âge moyen des clients : %1 ans\n")
               .arg(QString::number(ageMoyen, 'f', 1));

    QMessageBox::information(this, "Statistiques", msg);
}
