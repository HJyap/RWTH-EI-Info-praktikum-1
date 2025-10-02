#ifndef STREET_H
#define STREET_H

#include <QDebug>
#include "city.h"

/**
 * @brief Klasse für eine Strasse
 *
 * Speichert eine Strasse, die mit zwei Staedte verbinden wird und lassen sich zeichnen mit
 * die Funktion draw(...)
 */
class Street
{
public:
    /**
     * @brief Standartkonstruktor
     *
     * Initialisiert die Klasse Strasse
     *
     *
     */
    Street();

    /**
     *  @brief Destruktor
     */
    ~Street();

    /**
     * @brief Konstruktor fuer eine gegebene Strasse
     * @param city1: Ein Zeiger auf eine Stadt
     * @param city2: Ein Zeiger auf eine zweite Stadt
     */
    Street(City* city1, City* city2);

    /**
     * @brief Zeichnen einer Strasse in GraphicsView mit blaue Linie zwischen zwei Staedte
     * @param scene: Referenz auf QGraphicsScene
     */
    void draw(QGraphicsScene& scene);

    /**
     * @brief Getter fuer den Zeiger auf die erste Stadt
     * @return City*: Zeiger auf die erste Stadt
     */
    City* getCity1() const;

    /**
     * @brief Getter fuer den Zeiger auf die zweite Stadt
     * @return City*: Zeiger auf die zweite Stadt
     */
    City* getCity2() const;

    /**
     * @brief Zeichnen einer Strasse, die zu dem von Dijkstra-Algorithmus gefundenen in GraphicsView mit rote breite Linie
     * @param scene: Referenz auf QGraphicsScene
     */
    void drawRed(QGraphicsScene& scene);

private:
    City* city1;
    City* city2;
};

#endif // STREET_H
