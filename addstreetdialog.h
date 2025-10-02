#ifndef ADDSTREETDIALOG_H
#define ADDSTREETDIALOG_H

#include <QDialog>
#include <QLabel>
#include "street.h"
#include "map.h"

namespace Ui {
class addStreetDialog;
}

/**
 * @brief Klasse für den Dialog addStreetDialog
 */
class addStreetDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Konstruktor
     *
     * Initialisiert die Klasse addStreetDialog
     */
    explicit addStreetDialog(Map& map, QWidget *parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~addStreetDialog();

    /**
     * @brief Auswertung der Benutzerdaten, Erzeugung einer Stadt und Rückgabe eines Yeigers darauf
     * @return Street*: ein Zeiger auf eine Strasse
     */
    Street* addStreet();

private:
    Ui::addStreetDialog *ui;
    Street* street;
    Map& map;
    void clearError(QLabel* errorLabel);
    void showError(QLabel* errorLabel, const QString &message);
};

#endif // ADDSTREETDIALOG_H
