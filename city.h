#ifndef CITY_H
#define CITY_H

#include <QString>
#include <QGraphicsScene>

#include <QDebug>

/**
 * @brief Klasse für eine Stadt
 *
 * Speichert eine Stadt, bestehend aus name, x-Koordinate und y-Koordinate
 * Die Klasse Stadt bietet eine Funktion draw(), die eine neue Stadt auf dem Graphics View gezeichnen werden koennen
 */
class City
{
public:
    /**
     * @brief Standartkonstruktor
     *
     * Initialisiert die Klasse City
     */
    City();

    /**
     * @brief Destruktor
     */
    ~City();

    /**
     * @brief Konstruktor fuer eine gegebene Stadt
     * @param name: Name der Stadt
     * @param x: X-Koordinate der Stadt
     * @param y: Y-Koordinate der Stadt
     */
    City(QString name, int x, int y);

    /**
     * @brief Zeichnen einer Stadt in GraphicsView
     * @param scene: Referenz auf QGraphicsScene
     */
    void draw(QGraphicsScene& scene);

    /**
     * @brief Getter fuer die Name einer Stadt
     * @return const string: Name einer Stadt
     */
    QString getName() const;

    /**
     * @brief Getter fuer X-pos einer Stadt
     * @return const int: X-pos der Stadt
     */
    int getX() const;

    /**
     * @brief Getter fuer X-pos einer Stadt
     * @return const int: Y-pos der Stadt
     */
    int getY() const;

private:
    QString name;
    int x;
    int y;

};

#endif // CITY_H
