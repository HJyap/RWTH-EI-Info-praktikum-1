#include "addstreetdialog.h"
#include "ui_addstreetdialog.h"

addStreetDialog::addStreetDialog(Map& map, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::addStreetDialog)
    , street(nullptr)
    , map(map)
{
    ui->setupUi(this);
    ui->label_error_city1->hide();
    ui->label_error_city1->setStyleSheet("color: red;");
    ui->label_error_city2->hide();
    ui->label_error_city2->setStyleSheet("color: red;");
}

addStreetDialog::~addStreetDialog()
{
    delete ui;
}

Street* addStreetDialog::addStreet()
{
    QString city1 = ui->lineEdit_city1->text();
    QString city2 = ui->lineEdit_city2->text();

    City* city1Checked = map.findCity(city1);
    City* city2Checked = map.findCity(city2);

    bool isExist = true;

    clearError(ui->label_error_city1);
    clearError(ui->label_error_city2);
    if (city1Checked == nullptr)
    {
        showError(ui->label_error_city1, "Stadt nicht gefunden!");
        isExist = false;
    }
    else if (city2Checked == nullptr)
    {
        showError(ui->label_error_city2, "Stadt nicht gefunden!");
        isExist = false;
    }
    else if (city1Checked == city2Checked)
    {
        showError(ui->label_error_city1, "Städte müssen anders sein!");
        showError(ui->label_error_city2, "Städte müssen anders sein!");

        return nullptr;
    }

    if (isExist == false)
    {
        return nullptr;
    }


    qDebug() << "Strasse erstellt zwischen " << city1 << " und " << city2;
    qDebug() << "---------------------------------------------";

    return new Street(city1Checked, city2Checked);
}

void addStreetDialog::clearError(QLabel* errorLabel)
{
    errorLabel->hide();
}

void addStreetDialog::showError(QLabel* errorLabel, const QString &message)
{
    errorLabel->setText(message);
    errorLabel->show();
}
