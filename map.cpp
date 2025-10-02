#include "map.h"
#include <QDebug>

//Konstruktor
Map::Map()
{
}

//Destruktor
Map::~Map()
{
}

void Map::addCity(City* city)
{
    cities.append(city);
    qDebug() << "Stadt hinzugefügt:" << city->getName();
    qDebug() << "---------------------------------------------";

}

bool Map::addStreet(Street* street)
{
    if (!cities.contains(street -> getCity1()) || !cities.contains(street -> getCity2()))
    {
        qDebug() << "Ungueltige Strasse!!";
        qDebug() << "---------------------------------------------";
        return false;
    }

    streets.append(street);
    qDebug() << "eine Strasse zwischen " << street->getCity1()->getName() << " und " << street->getCity2()->getName() << " hinzugefügt!";
    qDebug() << "---------------------------------------------";
    return true;
}

void Map::draw(QGraphicsScene& scene)
{
    QList<City*>::iterator itCity;

    for (itCity = cities.begin(); itCity != cities.end(); ++itCity)
    {
        (*itCity)->draw(scene);
    }

    QList<Street*>::iterator itStreet;

    for (itStreet = streets.begin(); itStreet != streets.end(); ++itStreet)
    {
        (*itStreet)->draw(scene);
    }

}

City* Map::findCity(const QString cityName) const
{
    QList<City*>::const_iterator itCity;

    for (itCity = cities.constBegin(); itCity != cities.constEnd(); ++itCity)
    {
        if ((*itCity)->getName() == cityName)
        {
            qDebug() << "Stadt " << cityName << "gefunden!";
            qDebug() << "---------------------------------------------";
            return *itCity;
        }
    }
    qDebug() << "Stadt " << cityName << " nicht gefunden!";
    qDebug() << "---------------------------------------------";
    return nullptr;
}

QList<City*> Map::getCityList() const
{
    return cities;
}

QVector<Street*> Map::getStreetList(const City* city) const
{
    QList<Street*>::const_iterator itStreet;
    QVector<Street*> streetList;
    int numStreet = 0;

    for (itStreet = streets.constBegin(); itStreet != streets.constEnd(); ++itStreet)
    {
        if ((*itStreet)->getCity1() == city || (*itStreet)->getCity2() == city)
        {
            streetList.append(*itStreet);
            numStreet++;
        }
    }

    qDebug() << "Anzahl der Strasse gefunden: " << numStreet;
    qDebug() << "---------------------------------------------";
    return streetList;
}

City* Map::getOppositeCity(const Street* street, const City* city) const
{
    if (street->getCity1() == city)
    {
        qDebug() << "Die gegenüberliegende Stadt ist " << street->getCity2()->getName();
        qDebug() << "---------------------------------------------";
        return street->getCity2();
    }
    else if (street->getCity2() == city)
    {
        qDebug() << "Die gegenüberliegende Stadt ist " << street->getCity1()->getName();
        qDebug() << "---------------------------------------------";
        return street->getCity1();
    }
    else
    {
        qDebug() << "Keine gegenüberliegende Stadt gefunden!";
        qDebug() << "---------------------------------------------";
        return nullptr;
    }
}

double Map::getLength(const Street* street) const
{
    City* city1 = street->getCity1();
    City* city2 = street->getCity2();

    if (!city1 || !city2)
    {
        qDebug() << "Die Strasse ist nicht gueltig!";
        qDebug() << "---------------------------------------------";

        return 0;
    }

    int dx = city1->getX() - city2->getX();
    int dy = city1->getY() - city2->getY();
    int length = sqrt(dx*dx + dy*dy);

    qDebug() << "Die Laenge der Strasse ist " << length;
    qDebug() << "---------------------------------------------";
    return length;
}

