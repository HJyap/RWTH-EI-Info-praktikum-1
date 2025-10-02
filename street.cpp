#include "street.h"

//Standardkonstruktor
Street::Street()
{
}

//Konstruktor
Street::Street(City* city1, City* city2)
    : city1(city1)
    , city2(city2)
{
}

//Destruktor
Street::~Street()
{
}

//Zeichnen einer Strasse in GraphicsView als roten Linien zwischen zwei Staedte
void Street::draw(QGraphicsScene& scene)
{
    if (city1 && city2)
    {
        scene.addLine(city1->getX(), city1->getY(), city2->getX(), city2->getY(), QPen(Qt::blue));
    }
}

City* Street::getCity1() const
{
    return city1;
}

City* Street::getCity2() const
{
    return city2;
}

void Street::drawRed(QGraphicsScene& scene)
{
    if (city1 && city2)
    {
        scene.addLine(city1->getX(), city1->getY(), city2->getX(), city2->getY(), QPen(Qt::red, 3));
    }
}
