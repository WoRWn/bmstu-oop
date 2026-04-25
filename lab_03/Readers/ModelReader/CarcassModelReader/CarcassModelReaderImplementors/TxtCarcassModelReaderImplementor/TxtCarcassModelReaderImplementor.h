#pragma once

#include "CarcassModelReaderImplementor.h"

class TxtCarcassModelReaderImplementor: public CarcassModelReaderImplementor
{
public:
    TxtCarcassModelReaderImplementor() = delete;
    explicit TxtCarcassModelReaderImplementor(const std::string& path);
    ~TxtCarcassModelReaderImplementor() override = default;

    std::shared_ptr<std::vector<Vertex>> readVertices() override;
    std::shared_ptr<std::vector<Edge>> readEdges() override;
};