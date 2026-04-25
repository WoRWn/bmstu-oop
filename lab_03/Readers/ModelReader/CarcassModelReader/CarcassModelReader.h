#pragma once

#include "CarcassModelReaderImplementor.h"
#include "BaseModelReader.h"
#include "Vertex.h"
#include "Edge.h"
#include <memory>
#include <vector>

class CarcassModelReader: public BaseModelReader 
{
private:
    std::shared_ptr<CarcassModelReaderImplementor> implementor_;
    std::vector<Vertex> vertices_;
    std::vector<Edge> edges_;
public:
    CarcassModelReader() = delete;
    explicit CarcassModelReader(std::shared_ptr<CarcassModelReaderImplementor> implementor_);
    ~CarcassModelReader() = default;

    std::shared_ptr<std::vector<Vertex>> readVertices();
    std::shared_ptr<std::vector<Edge>> readEdges();
};