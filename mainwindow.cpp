#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QDebug>
#include <QRandomGenerator>
#include <QCheckBox>

#include "city.h"
#include "strasse.h"
#include "addcitydialog.h"
#include "addstreetdialog.h"
#include "mapionrw.h"
#include "dijkstra.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , scene(new QGraphicsScene(this))
    , map(new Map()) //GUI quited unexpectedly, da Map nicht initialisiert ist!
    , mapio(new MapIoNrw())
{
    ui->setupUi(this);
    scene->setSceneRect(-500, -500, 1000, 1000);
    //Ausblenden aller Test-Knooepfe
    ui->pushButton_test_eingabe->hide();
    ui->pushButton_test_draw_city->hide();
    ui->pushButton_test_draw_map->hide();
    ui->pushButton_test_draw_street->hide();
    ui->pushButton_test_draw_rect->hide();
    ui->lineEdit_teste_was->hide();
    ui->pushButton_test_abstract_map->hide();
    ui->label_eingabe->hide();
    ui->pushButton_test_dijkstra->hide();
    ui->graphicsView->setScene(scene);
    ui->label_error_weg_suchen->hide();
    ui->label_error_weg_suchen->setStyleSheet("color: red;");
}

MainWindow::~MainWindow()
{
    delete scene;
    delete ui;
}

void MainWindow::on_pushButton_test_eingabe_clicked()
{
    qDebug() << "PushButton Test Eingabe wurde geklickt";

    QString text = ui->lineEdit_teste_was ->text();

    //pruft ob der eingegebene Text eine Zahl ist
    bool ok;
    int a = text.toInt(&ok);
    QMessageBox msgBox;
    QString ausgeben;
    if (!ok)
    {
        ausgeben = QString("Der eingegebene Text lautet: %1").arg(text);
        qDebug() << ausgeben;

        msgBox.setText(ausgeben);
        msgBox.exec();
    }
    else
    {
        qDebug() << "Die Zahl" << a << "wird um 4 erhöht.";

        ausgeben = QString("Die eingegebene Zahl lautet: %1").arg(a+4);

        msgBox.setText(ausgeben);
        msgBox.exec();
    }

    qDebug() << "---------------------------------------------";
}


void MainWindow::on_actionExit_triggered()
{
    close();
}


void MainWindow::on_actionClear_Scene_triggered()
{
    scene->clear();

}


void MainWindow::on_actionAbout_triggered()
{
    QMessageBox::about(this, "About Streetplanner", "Entwickelt von Hong Jay für das Praktikum Informatik 2. Semester Elektrotechnik RWTH Aachen");
}


void MainWindow::on_pushButton_test_draw_city_clicked()
{
    qDebug() << "PushButton Test Draw City wurde geklickt";

    City aachen("Aachen", -300, 150);
    aachen.draw(*scene);
    qDebug() << "Stadt gezeichnet: „Aachen“ bei (200,150)";

    City berlin("Berlin", 400, 300);
    berlin.draw(*scene);
    qDebug() << "Stadt gezeichnet: Berlin bei (500,300)";
    qDebug() << "---------------------------------------------";
}

void MainWindow::on_pushButton_test_draw_map_clicked()
{
    qDebug() << "PushButton Test Draw Map wurde geklickt";

    City hamburg("Hamburg", 0, 50);
    map->addCity(&hamburg);
    City braunschweig("Braunschweig", -400, 300);
    map->addCity(&braunschweig);

    City koeln("Koeln", -250, 150);

    //Test fuer gueltige Strasse
    Street s1(&hamburg, &braunschweig);
    map->addStreet(&s1);
    map->draw(*scene);
    qDebug() << "---------------------------------------------";

    //Test fuer ungueltige Strasse (Koeln ist nicht in der Karte)
    Street s2(&hamburg, &koeln);
    if (!map->addStreet(&s2))
    {
        qDebug() << "Die Strasse ist nicht hinzugefuegt!";
        qDebug() << "Köln ist nicht in der Karte!";
    }
    else
    {
        map->draw(*scene);
    }
    qDebug() << "---------------------------------------------";
}


void MainWindow::on_pushButton_test_draw_street_clicked()
{
    qDebug() << "PushButton Test Draw Street wurde geklickt";

    City munich("Muenchen", 200, -400);
    munich.draw(*scene);
    City dresden("Dresden", 400, 300);
    dresden.draw(*scene);

    Street s1(&munich, &dresden);
    s1.draw(*scene);
    qDebug() << "Strasse gezeichnet: s1 zwischen Muenich und Dresden";
    qDebug() << "---------------------------------------------";
}


void MainWindow::on_checkBox_show_testButtons_clicked()
{
    //einblenden der Test-Knoepfe
    if (ui->checkBox_show_testButtons->isChecked()){
        qDebug() << "Alle Test-Knoepfe sind eingeblendet";
        ui->pushButton_test_eingabe->show();
        ui->pushButton_test_draw_city->show();
        ui->pushButton_test_draw_map->show();
        ui->pushButton_test_draw_street->show();
        ui->pushButton_test_draw_rect->show();
        ui->lineEdit_teste_was->show();
        ui->pushButton_test_abstract_map->show();
        ui->label_eingabe->show();
        ui->pushButton_test_dijkstra->show();

    }
    else {//ausblenden der Test-Knoepfe
        qDebug() << "Alle Test-Knoepfe sind ausgeblendet";
        ui->pushButton_test_eingabe->hide();
        ui->pushButton_test_draw_city->hide();
        ui->pushButton_test_draw_map->hide();
        ui->pushButton_test_draw_street->hide();
        ui->pushButton_test_draw_rect->hide();
        ui->lineEdit_teste_was->hide();
        ui->pushButton_test_abstract_map->hide();
        ui->label_eingabe->hide();
        ui->pushButton_test_dijkstra->hide();
    }

    qDebug() << "---------------------------------------------";
}

void MainWindow::on_pushButton_test_draw_rect_clicked()
{
    qDebug() << "PushButton Test Draw Rect wurde geklickt";

    scene->addRect(QRandomGenerator::global()->bounded(1000)-500, QRandomGenerator::global()->bounded(1000)-500, 40, 40, QPen(Qt::red), QBrush(Qt::red, Qt::SolidPattern));


    qDebug() << "---------------------------------------------";
}


void MainWindow::on_pushButton_add_city_clicked()
{
    addCityDialog dialog(this);
    qDebug() << "Dialog addCityDialog geoffnet!";

    while (true)
    {
        int dialogErgebnis = dialog.exec();
        qDebug() << "Ergebnis: " << dialogErgebnis;

        if (dialogErgebnis == 1)
        {
            City* neuStadt = dialog.addCity();

            if (neuStadt == nullptr)
            {
                qDebug() << "Die Name der Stadt ist nicht gültig!";
                qDebug() << "---------------------------------------------";
                continue;
            }
            qDebug() << "Dialog akzeptiert!";
            qDebug() << "---------------------------------------------";
            map->addCity(neuStadt);
            neuStadt->draw(*scene);
            ui->comboBox_city1->addItem(neuStadt->getName());
            ui->comboBox_city2->addItem(neuStadt->getName());
        }
        else if (dialogErgebnis == 0) qDebug() << "Dialog abgelehnt!";
        qDebug() << "---------------------------------------------";
        break;

    }

}


void MainWindow::on_pushButton_fill_map_clicked()
{
    scene->clear();

    mapio->fillMap(*map);
    map->draw(*scene);

    QList<City*>::iterator itCity;
    QVector<City*> cities = map->getCityList();

    for (itCity = cities.begin(); itCity != cities.end(); ++itCity)
    {
        ui->comboBox_city1->addItem((*itCity)->getName());
        ui->comboBox_city2->addItem((*itCity)->getName());
    }
}


void MainWindow::on_pushButton_test_abstract_map_clicked()
{
    Map testMap;
    City* a = new City("a", 0, 0);
    City* b = new City("b", 0, 100);
    City* c = new City("c", 100, 300);
    Street* s = new Street(a, b);
    Street* s2 = new Street(b, c);


    qDebug() << "MapTest: Start Test of the Map";
    {
        qDebug() << "MapTest: adding wrong street";
        bool t1 = testMap.addStreet(s);
        if (t1) {
            qDebug() << "-Error: Street should not bee added, if cities have not been added.";
        }
    }

    {
        qDebug() << "MapTest: adding correct street";
        testMap.addCity(a);
        testMap.addCity(b);
        bool t1 = testMap.addStreet(s);
        if (!t1) {
            qDebug() << "-Error: It should be possible to add this street.";
        }
    }

    {
        qDebug() << "MapTest: findCity";
        City* city = testMap.findCity("a");
        if (city != a)
            qDebug() << "-Error: City a could not be found.";

        city = testMap.findCity("b");
        if (city != b)
            qDebug() << "-Error: City b could not be found.";

        city = testMap.findCity("c");
        if (city != nullptr)
            qDebug() << "-Error: If city could not be found 0 should be returned.";
    }

    testMap.addCity(c);
    testMap.addStreet(s2);

    {
        qDebug() << "MapTest: getOppositeCity";
        const City* city = testMap.getOppositeCity(s, a);
        if (city != b)
            qDebug() << "-Error: Opposite city should be b.";

        city = map->getOppositeCity(s, c);
        if (city != nullptr)
            qDebug() << "-Error: Opposite city for a city which is not linked by given street should be 0.";
    }

    {
        qDebug() << "MapTest: streetLength";
        double l = testMap.getLength(s2);
        double expectedLength = 223.6;
        // compare doubles with 5% tolerance
        if (l < expectedLength * 0.95 || l > expectedLength *1.05)
            qDebug() << "-Error: Street Length is not equal to the expected.";

    }

    {
        qDebug() << "MapTest: getStreetList";
        QVector<Street*> streetList1 = testMap.getStreetList(a);
        QVector<Street*> streetList2 = testMap.getStreetList(b);
        if (streetList1.size() != 1) {
            qDebug() << "-Error: One street should be found for city a.";
        }
        else if (*streetList1.begin() != s) {
            qDebug() << "-Error: The wrong street has been found for city a.";
        }

        if (streetList2.size() != 2)
            qDebug() << "-Error: Two streets should be found for city b.";
    }

    qDebug() << "MapTest: End Test of the Map.";
}

void MainWindow::on_pushButton_test_dijkstra_clicked()
{
    QVector<Street*> shortestPath = Dijkstra::search(*map, "Aachen", "Bonn");
    QList<Street*>::iterator itPath;

    qDebug() << "Der kürzeste Weg zwischen Aachen und Bonn ist durch: ";
    for (itPath = shortestPath.begin(); itPath != shortestPath.end(); ++itPath)
    {
        qDebug() << (*itPath)->getCity1()->getName() << "--->" << (*itPath)->getCity2()->getName();
        (*itPath)->drawRed(*scene);
    }
    qDebug() << "---------------------------------------------";
}


void MainWindow::on_pushButton_weg_suche_clicked()
{
    QString city1 = ui->comboBox_city1 ->currentText();
    QString city2 = ui->comboBox_city2 ->currentText();

    if (city1 == "none" || city2 == "none")
    {
        ui->label_error_weg_suchen->setText("Bitte wählen Sie existierte Städte!");
        ui->label_error_weg_suchen->show();
    }
    else if (city1 != city2)
    {
        QVector<Street*> shortestPath = Dijkstra::search(*map, city1, city2);
        QList<Street*>::iterator itPath;

        qDebug() << "Der kürzeste Weg zwischen " << city1 << " und " << city2 << " ist durch: ";
        for (itPath = shortestPath.begin(); itPath != shortestPath.end(); ++itPath)
        {
            qDebug() << (*itPath)->getCity1()->getName() << "--->" << (*itPath)->getCity2()->getName();
            (*itPath)->drawRed(*scene);
        }
        qDebug() << "---------------------------------------------";
        ui->label_error_weg_suchen->hide();
    }
    else
    {
        ui->label_error_weg_suchen->show();
        ui->label_error_weg_suchen->setText("Städte müssen anders sein!");
        qDebug() << "Die Start- und Ziellokation sind gleich! Bitte wählen Sie andere Stadt";
        qDebug() << "---------------------------------------------";
    }
}


void MainWindow::on_pushButton_add_street_clicked()
{
    addStreetDialog dialog(*map, this);
    qDebug() << "Dialog addStreetDialog geoffnet!";

    while (true)
    {
        int dialogErgebnis = dialog.exec();
        qDebug() << "Ergebnis: " << dialogErgebnis;

        if (dialogErgebnis == 1)
        {
            Street* neueStrasse = dialog.addStreet();

            if (neueStrasse == nullptr)
            {
                qDebug() << "Die Eingaben sind ungältig!";
                qDebug() << "---------------------------------------------";
                continue;
            }
            qDebug() << "Dialog akzeptiert!";
            qDebug() << "---------------------------------------------";
            map->addStreet(neueStrasse);
            neueStrasse->draw(*scene);
        }
        else if (dialogErgebnis == 0) qDebug() << "Dialog abgelehnt!";
        qDebug() << "---------------------------------------------";
        break;

    }
}

