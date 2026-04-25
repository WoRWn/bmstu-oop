#pragma once

#include "CarcassModelReaderImplementor.h"

class ObjCarcassModelReaderImplementor: public CarcassModelReaderImplementor 
{
public:
    ObjCarcassModelReaderImplementor() = delete;
    explicit ObjCarcassModelReaderImplementor(const std::string &filename);
    ~ObjCarcassModelReaderImplementor() override = default;

    std::shared_ptr<std::vector<Vertex>> readVertices() override;
    std::shared_ptr<std::vector<Edge>> readEdges() override;
};