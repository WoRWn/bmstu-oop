#pragma once

#include "Vertex.h"
#include "Edge.h"
#include <fstream>
#include <memory>
#include <string>
#include <vector>

class CarcassModelReaderImplementor
{
protected:
    std::ifstream file_;
public:
    CarcassModelReaderImplementor() = delete;
    explicit CarcassModelReaderImplementor(const std::string &filename);
    virtual ~CarcassModelReaderImplementor() = default;

    virtual std::shared_ptr<std::vector<Vertex>> readVertices() = 0;
    virtual std::shared_ptr<std::vector<Edge>> readEdges() = 0;
};