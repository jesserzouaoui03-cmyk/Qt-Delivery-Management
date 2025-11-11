#ifndef COMMANDES_H
#define COMMANDES_H

#include <QString>

/**
 * @brief La classe Commandes représente une commande avec un ID, un titre, une description et une date.
 */
class Commandes
{
public:
    // === Constructeurs ===
    Commandes();  // constructeur par défaut
    Commandes(int id, const QString &titre, const QString &description, const QString &date_commande);

    // === Getters ===
    int getId() const;
    QString getTitre() const;
    QString getDescription() const;
    QString getDateCommande() const;

    // === Setters ===
    void setId(int id);
    void setTitre(const QString &titre);
    void setDescription(const QString &description);
    void setDateCommande(const QString &date_commande);

private:
    // === Attributs ===
    int id;
    QString titre;
    QString description;
    QString date_commande;
};

#endif // COMMANDES_H
