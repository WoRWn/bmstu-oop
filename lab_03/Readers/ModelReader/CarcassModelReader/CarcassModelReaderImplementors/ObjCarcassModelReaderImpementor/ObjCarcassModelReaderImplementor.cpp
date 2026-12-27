#include "ObjCarcassModelReaderImplementor.h"

#include <algorithm>
#include <cctype>
#include <set>
#include <sstream>

ObjCarcassModelReaderImplementor::ObjCarcassModelReaderImplementor(const std::string &filename)
    : CarcassModelReaderImplementor(filename) {}

std::shared_ptr<std::vector<Vertex>> ObjCarcassModelReaderImplementor::readVertices()
{
    file_.clear();
    file_.seekg(0);
    std::string line;
    auto vertices = std::make_shared<std::vector<Vertex>>();
    while (std::getline(file_, line))
    {
        if (!line.starts_with("v "))
            continue;
        std::istringstream is(line.substr(2));
        double x = 0.0, y = 0.0, z = 0.0;
        is >> x >> y >> z;
        vertices->emplace_back(x, y, z);
    }
    return vertices;
}

std::shared_ptr<std::vector<Edge>> ObjCarcassModelReaderImplementor::readEdges()
{
    auto parseVertexIndex = [](const std::string &token) -> long
    {
        if (token.empty())
            return 0;

        const auto slashPos = token.find('/');
        const std::string vertexToken = token.substr(0, slashPos);
        if (vertexToken.empty())
            return 0;

        try
        {
            return std::stol(vertexToken);
        }
        catch (...)
        {
            return 0;
        }
    };

    auto normalizeIndex = [](long index, size_t verticesCount) -> size_t
    {
        if (verticesCount == 0)
            return 0;

        if (index > 0)
            return static_cast<size_t>(index - 1);

        return static_cast<size_t>(static_cast<long>(verticesCount) + index);
    };

    size_t verticesCount = 0;
    {
        file_.clear();
        file_.seekg(0);
        std::string line;
        while (std::getline(file_, line))
        {
            if (line.starts_with("v "))
                ++verticesCount;
        }
    }

    file_.clear();
    file_.seekg(0);
    std::string line;
    auto edges = std::make_shared<std::vector<Edge>>();
    std::set<std::pair<size_t, size_t>> uniqueEdges;
    while (std::getline(file_, line))
    {
        if (line.empty())
            continue;

        if (line.starts_with("l "))
        {
            std::istringstream is(line.substr(2));
            std::vector<size_t> indices;
            std::string token;
            while (is >> token)
            {
                const long rawIndex = parseVertexIndex(token);
                if (rawIndex == 0)
                    continue;
                const size_t index = normalizeIndex(rawIndex, verticesCount);
                if (index < verticesCount)
                    indices.push_back(index);
            }

            for (size_t i = 1; i < indices.size(); ++i)
            {
                size_t a = indices[i - 1];
                size_t b = indices[i];
                if (a == b)
                    continue;
                if (a > b)
                    std::swap(a, b);

                if (uniqueEdges.insert({a, b}).second)
                    edges->emplace_back(a, b);
            }

            continue;
        }

        if (!line.starts_with("f "))
            continue;

        std::istringstream is(line.substr(2));
        std::vector<size_t> faceIndices;
        std::string token;
        while (is >> token)
        {
            const long rawIndex = parseVertexIndex(token);
            if (rawIndex == 0)
                continue;
            const size_t index = normalizeIndex(rawIndex, verticesCount);
            if (index < verticesCount)
                faceIndices.push_back(index);
        }

        if (faceIndices.size() < 2)
            continue;

        for (size_t i = 0; i < faceIndices.size(); ++i)
        {
            size_t a = faceIndices[i];
            size_t b = faceIndices[(i + 1) % faceIndices.size()];
            if (a == b)
                continue;
            if (a > b)
                std::swap(a, b);

            if (uniqueEdges.insert({a, b}).second)
                edges->emplace_back(a, b);
        }
    }
    return edges;
}