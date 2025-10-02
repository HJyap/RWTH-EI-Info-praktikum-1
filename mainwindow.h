#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include <QString>
#include <QLineEdit>

#include <QMessageBox>

#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsTextItem>

#include "map.h"
#include "mapio.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    /**
     * @brief Slot fuer pushButton Teste clicked
     *
     * es pruft erst, ob der in dem lineEdit lineEdit_teste_was eingegebene Text eine Zahl ist.
     * Falls der Text ist ein String, gibt diese Funktion in dem messageBox den Text aus.
     * Falls der Text ist eine Zahl, gibt diese Funktion in dem messageBox die Zahl+4 aus.
     */
    void on_pushButton_test_eingabe_clicked();

    /**
     * @brief Slot fuer actionExit triggered
     *
     * es schliesst das Fenster MainWindow.
     */
    void on_actionExit_triggered();

    /**
     * @brief Slot fuer actionClear triggered
     *
     * Initialisierung der QGraphicsScene (clean)
     */
    void on_actionClear_Scene_triggered();

    /**
     * @brief Slot fuer actionAbout triggered
     *
     * es zeigt in einem messageBox eine bief-Einführung zu diesem Programm Streetplanner.
     */
    void on_actionAbout_triggered();

    /**
     * @brief Slot fuer pushButton test_draw_city clicked
     *
     * Zeichnen den zwei Staedten(Aachen & Berlin) auf QGraphicsScene
     * Testfunktion fuer draw()
     */
    void on_pushButton_test_draw_city_clicked();

    /**
     * @brief Slot fuer pushButton test_draw_map clicked
     *
     * Hinzufuegen von alle Objekte zu der Karte und Zeichnen der Objekte ueber die Karte
     * Testfunktion fuer addCity()
     */
    void on_pushButton_test_draw_map_clicked();

    /**
     * @brief Slot fuer pushButton test_draw_street clicked
     *
     * Hinzufuegen von zwei Staedten(Munich und Dresden) auf QGraphicsScene
     * Testfunktion fuer addStrasse()
     */
    void on_pushButton_test_draw_street_clicked();

    /**
     * @brief Slot fuer checkBox_show_testButtons clicked
     *
     * Aus/einblenden der Test-Knoepfe
     */
    void on_checkBox_show_testButtons_clicked();

    /**
     * @brief Slot fuer pushButton_test_draw_rect clicked
     *
     * Zeichnen eines zufällig positionierten Rechtecks  die Szene
     */
    void on_pushButton_test_draw_rect_clicked();

    /**
     * @brief Slot fuer pushButton_add_city clicked
     *
     * Ausfuerung eines Dialogs.
     * Es erlaubt den Benutzer, die Name, X und Y Koordinate einer Stadt einzugeben und damit
     * eine neue Stadt in die Szene erstellen kann.
     */
    void on_pushButton_add_city_clicked();

    /**
     * @brief Slot fuer pushButton_fill_map_ clicked
     *
     * Einlesen einer vorhandenen Karte und Hinzufuegen allen Staedte und Strassen in der Karte.
     */
    void on_pushButton_fill_map_clicked();

    /**
     * @brief Slot fuer pushButton_test_abstract_map clicked
     *
     * Testfunktion fuer alle Funktionen in abstractmap
     */
    void on_pushButton_test_abstract_map_clicked();

    /**
     * @brief Slot fuer pushButton_test_dijkstra clicked
     *
     * Testfunktion fuer dijkstra.cpp
     */
    void on_pushButton_test_dijkstra_clicked();

    /**
     * @brief on_pushButton_weg_suche_clicked
     *
     * Suche des kürzesten Weges mit Hilfe des Dijkstra-Algorithmus zwischen zwei in LineEdit eingegebenen Städten
     */
    void on_pushButton_weg_suche_clicked();

    /**
     * @brief Slot fuer pushButton_add_street clicked
     *
     * Ausfuerung eines Dialogs.
     * Es erlaubt den Benutzer, city1 und city2 einer Strasse einzugeben und damit
     * eine neue Strasse in die Szene erstellen kann.
     */
    void on_pushButton_add_street_clicked();

private:
    Ui::MainWindow *ui;
    QGraphicsScene *scene;
    Map *map;
    MapIo *mapio;
};
#endif // MAINWINDOW_H
