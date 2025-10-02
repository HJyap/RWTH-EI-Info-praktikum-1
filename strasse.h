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

private:
    City* city1;
    City* city2;
};
#endif // STREET_H
