#ifndef BODY_H
#define BODY_H

#include <QVector>
#include <QVector3D>

class Body
{
    QVector<QVector3D> mVertex;

public:
    Body();

    const QVector<QVector3D> &getVertex() const;

private:
    void initBody();
};

#endif // BODY_H
