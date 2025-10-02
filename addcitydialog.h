#ifndef ADDCITYDIALOG_H
#define ADDCITYDIALOG_H

#include <QDialog>
#include "city.h"

namespace Ui {
class addCityDialog;
}

/**
 * @brief Klasse für den Dialog addCityDialog
 */
class addCityDialog : public QDialog
{
    Q_OBJECT

public:
    /**
     * @brief Konstruktor
     *
     * Initialisiert die Klasse addStreetDialog
     */
    explicit addCityDialog(QWidget *parent = nullptr);

    /**
     * @brief Destruktor
     */
    ~addCityDialog();

    /**
     * @brief Auswertung der Benutzerdaten, Erzeugung einer Stadt und Rückgabe eines Yeigers darauf
     * @return City*: ein Zeiger auf eine Stadt
     */
    City* addCity();

    /**
     * @brief Prüfen, ob der Name nicht leer ist oder ob alle Buchstaben des Namens gültig sind.
     * @param name: die zu prüfende String.
     * @return true, falls die Name gültig ist. false, falls die Name ungültig ist.
     */
    bool isValidName(const QString &name);


private:
    Ui::addCityDialog *ui;
    City* city;
};

#endif // ADDCITYDIALOG_H
