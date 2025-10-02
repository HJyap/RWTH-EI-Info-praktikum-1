#include "city.h"
#include <QGraphicsTextItem>
#include <QDebug>

//Standardkonstruktor
City::City()
{
}

//Konstruktor
City::City(QString name, int x, int y)
    : name(name)
    , x(x)
    , y(y)
{
}

//Destruktor
City::~City()
{
}

//Zeichnen einer Stadt in GraphicsView als roten Punkt mit ihrem Namen
void City::draw(QGraphicsScene& scene)
{
    //Punkt zeichnen
    scene.addEllipse(x-2, y-2, 4, 4, QPen(Qt::red), QBrush(Qt::red, Qt::SolidPattern));

    //Name der Stadt oben des Punkts schauen
    QGraphicsTextItem* text = new QGraphicsTextItem;
    text -> setPos(x-25, y-30);
    text -> setPlainText(name);
    scene.addItem(text);

    qDebug() << "Die Funktion draw() wird erfolgreich ausgeführt";
    qDebug() << "---------------------------------------------";
}

QString City::getName() const
{
    return name;
}

int City::getX() const
{
    return x;
}

int City::getY() const
{
    return y;
}
