#include "body.h"

#include <TopoDS.hxx>
#include <BRepPrimAPI_MakeBox.hxx>
#include <BRepPrimAPI_MakeCylinder.hxx>
#include <BRepAlgoAPI_Fuse.hxx>
#include <BRepMesh_IncrementalMesh.hxx>
#include <TopExp_Explorer.hxx>

Body::Body()
{
    initBody();
}

const QVector<QVector3D> &Body::getVertex() const
{
    return mVertex;
}

const QVector<QVector3D> &Body::getNormal() const
{
    return mNormal;
}

void Body::initBody()
{
    mVertex.reserve(1000);
    mNormal.reserve(1000);

    const Standard_Real boxSide = 10;
    TopoDS_Shape box = BRepPrimAPI_MakeBox(boxSide, boxSide, boxSide).Shape();
    gp_Trsf boxTranslate;
    boxTranslate.SetTranslation(gp_Vec(-boxSide/2, -boxSide/2, -boxSide/2));
    box.Move(boxTranslate);

    const Standard_Real cylinderRaddius = 4;
    const Standard_Real cylinderHeight = 16;
    TopoDS_Shape cylinder = BRepPrimAPI_MakeCylinder(cylinderRaddius, cylinderHeight).Shape();
    gp_Trsf cylindtTranslate;
    cylindtTranslate.SetTranslation(gp_Vec(0, 0, -cylinderHeight/2));
    cylinder.Move(cylindtTranslate);

    BRepAlgoAPI_Fuse fuse(box, cylinder);
    TopoDS_Shape fuseShape = fuse.Shape();

    const BRepMesh_IncrementalMesh mesh(fuseShape, 0.001);

    TopExp_Explorer explorer(fuseShape, TopAbs_FACE);

    while(explorer.More())
    {
        const TopoDS_Face face = TopoDS::Face(explorer.Current());
        explorer.Next();

        TopLoc_Location location;
        const Handle(Poly_Triangulation) triangulation = BRep_Tool::Triangulation(face, location);

        const gp_Trsf &transformation = location.Transformation();

        const Standard_Integer nbTriangles = triangulation->NbTriangles();
        for(Standard_Integer i = 1; i <= nbTriangles; ++i)
        {
            const Poly_Triangle &triangle = triangulation->Triangle(i);
            Standard_Integer n1, n2, n3;
            triangle.Get(n1, n2, n3);

            const gp_Pnt vertex1 = triangulation->Node(n1).Transformed(transformation);
            const gp_Pnt vertex2 = triangulation->Node(n2).Transformed(transformation);
            const gp_Pnt vertex3 = triangulation->Node(n3).Transformed(transformation);

            const gp_Vec vec1(vertex1, vertex2);
            const gp_Vec vec2(vertex1, vertex3);
            gp_Vec normal = vec1.Crossed(vec2);

            if(normal.Magnitude() == 0)
                continue;

            mVertex.append(QVector3D(vertex1.X(), vertex1.Y(), vertex1.Z()));
            mVertex.append(QVector3D(vertex2.X(), vertex2.Y(), vertex2.Z()));
            mVertex.append(QVector3D(vertex3.X(), vertex3.Y(), vertex3.Z()));

            normal.Normalize();
            mNormal.append(QVector3D(normal.X(), normal.Y(), normal.Z()));
            mNormal.append(QVector3D(normal.X(), normal.Y(), normal.Z()));
            mNormal.append(QVector3D(normal.X(), normal.Y(), normal.Z()));
        }
    }
}
