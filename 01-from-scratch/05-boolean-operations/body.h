#ifndef BODY_H
#define BODY_H

#include <QVector>
#include <QVector3D>

class Body
{
    QVector<QVector3D> mVertex;
    QVector<QVector3D> mNormal;

public:
    Body();

    const QVector<QVector3D> &getVertex() const;
    const QVector<QVector3D> &getNormal() const;

private:
    void initBody();
};

#endif // BODY_H
