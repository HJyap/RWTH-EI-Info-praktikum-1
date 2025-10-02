#ifndef MAP_H
#define MAP_H

#include <QList>
#include "city.h"
#include "abstractmap.h"
#include "street.h"

/**
 * @brief Klasse für ein Map
 */
class Map : public AbstractMap
{
public:
    /**
     * @brief Konstruktor fuer eine gegebene Stadt
     *
     * Initialisiert die Klasse Map
     */
    Map();

    /**
     * @brief Destruktor
     */
    ~Map();

    /**
     * @brief Hinzufügen einer Stadt zur Liste cities und Ausgebe der Name der neue Stadt auf der Konsole
     * @param city: Ein Zeiger auf eine Stadt
     */
    void addCity(City* city);

    /**
     * @brief Prufung der Gueltigkeit einer Strasse und Hinzufuegen der Strasse zur Liste
     * @param street: Ein Zeiger auf eine Street
     * @return false, falls eine/beide der mit der Strasse verbundenen Staedte nicht in der Karte sind.
     *         true, falls beide Staedte in der Karte ist und die Strasse ist erfolgreich hinzugefuegt.
     */
    bool addStreet(Street* street);

    /**
     * @brief Zeichnen aller Objekte (Städte, Strasse...) auf Scene
     * @param scene: Referenz auf QGraphicsScene
     */
    void draw(QGraphicsScene& scene);

    /**
     * @brief Search for a city in this map by given name.
     * @param name
     * @return the city pointer, if city not found nullptr
     */
    City* findCity(const QString cityName) const;

    /**
     * @brief Search for all cities in this map.
     * @return A list of all cities in this map.
     */
    QList<City*> getCityList() const;

    /**
     * @brief Search for streets in this map.
     * @param city where you want the street_list from
     * @return A list of all streets in this map connected to provided city.
     */
    QVector<Street*> getStreetList(const City* city) const;

    /**
     * @brief Look for opposite city.
     * @param street
     * @param city
     * @return Opposite city of the street. If city has no connection to street returns nullptr.
     */
    City* getOppositeCity(const Street* street, const City* city) const;

    /**
     * @brief Calculate the street length.
     * @param street
     * @return Length of the street
     */
    double getLength(const Street* street) const;

private:
    QList<City*> cities;
    QList<Street*> streets;
};

#endif // MAP_H
