#include "TxtCarcassModelReaderImplementor.h"
#include "ModelExceptions.h"
#include <typeinfo>

TxtCarcassModelReaderImplementor::TxtCarcassModelReaderImplementor(const std::string& filename)
    : CarcassModelReaderImplementor(filename) {}

std::shared_ptr<std::vector<Vertex>> TxtCarcassModelReaderImplementor::readVertices()
{
    file_.clear();
    file_.seekg(0);
    size_t n = 0;
    if (!(file_ >> n))
        throw CarcassModelInvalidStructureException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    if (n == 0)
        throw CarcassModelInvalidVerticesCountException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    auto vertices = std::make_shared<std::vector<Vertex>>();
    vertices->reserve(n);
    for (size_t i = 0; i < n; ++i)
    {
        double x = 0.0, y = 0.0, z = 0.0;

        if (!(file_ >> x >> y >> z))
            throw CarcassModelInvalidVertexException(__FILE__, typeid(*this).name(), __func__, __LINE__);

        vertices->emplace_back(x, y, z);
    }
    return vertices;
}

std::shared_ptr<std::vector<Edge>> TxtCarcassModelReaderImplementor::readEdges()
{
    file_.clear();
    file_.seekg(0);
    size_t n = 0;

    if (!(file_ >> n))
        throw CarcassModelInvalidStructureException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    if (n == 0)
        throw CarcassModelInvalidVerticesCountException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    for (size_t i = 0; i < n; ++i)
    {
        double x = 0.0, y = 0.0, z = 0.0;
        
        if (!(file_ >> x >> y >> z))
            throw CarcassModelInvalidVertexException(__FILE__, typeid(*this).name(), __func__, __LINE__);
    }
    size_t m = 0;

    if (!(file_ >> m))
        throw CarcassModelInvalidStructureException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    auto edges = std::make_shared<std::vector<Edge>>();
    edges->reserve(m);
    for (size_t i = 0; i < m; ++i)
    {
        size_t a = 0, b = 0;

        if (!(file_ >> a >> b))
            throw CarcassModelInvalidEdgeException(__FILE__, typeid(*this).name(), __func__, __LINE__);

        edges->emplace_back(a, b);
    }
    return edges;
}