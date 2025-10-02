#include "strasse.h"

//Standardkonstruktor
Strasse::Strasse()
{
}

//Konstruktor
Strasse::Strasse(City* city1, City* city2)
    : city1(city1)
    , city2(city2)
{
}

//Destruktor
Strasse::~Strasse()
{
}

//Zeichnen einer Strasse in GraphicsView als roten Linien zwischen zwei Staedte
void Strasse::draw(QGraphicsScene& scene)
{
    if (city1 && city2){
        scene.addLine(city1->getX(), city1->getY(), city2->getX(), city2->getY(), QPen(Qt::blue));
    }
}
