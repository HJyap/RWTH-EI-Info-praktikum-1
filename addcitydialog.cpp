#include "addcitydialog.h"
#include "ui_addcitydialog.h"

addCityDialog::addCityDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addCityDialog)
    , city(nullptr)
{
    ui->setupUi(this);
    ui->spinBoxX->setRange(-500, 500);
    ui->spinBoxY->setRange(-500, 500);
    ui->label_name_ungueltig->hide();
    ui->label_name_ungueltig->setStyleSheet("color: red;");
}

addCityDialog::~addCityDialog()
{
    delete ui;
}

City* addCityDialog::addCity()
{
    QString name = ui->nameStadt->text();
    if (!isValidName(name))
    {
        ui->label_name_ungueltig->show();
        return nullptr;
    }

    int x = ui->spinBoxX->value();
    int y = ui->spinBoxY->value();

    qDebug() << "Stadt erstellt: " << name << "\nX: " << x << "\tY: " << y;
    qDebug() << "---------------------------------------------";

    return new City(name, x, y);
}

bool addCityDialog::isValidName(const QString &name)
{
    if (name.isEmpty())return false;

    //Pruft, ob alle Char in name ein gueltiger Buchstabe sind. (nicht nummer)
    const QString gueltigerBuchstabe = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZäöüß ";

    QString::const_iterator it;

    for (it = name.begin(); it != name.end(); ++it) {
        if (!gueltigerBuchstabe.contains(*it)) {
            return false;
        }
    }

    return true;
}
