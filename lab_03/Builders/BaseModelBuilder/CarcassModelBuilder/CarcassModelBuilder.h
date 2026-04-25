#pragma once

#include <memory>

#include "BaseModelBuilder.h"
#include "BaseModelStructure.h"

class CarcassModelBuilder : public BaseModelBuilder
{
private:
    std::shared_ptr<BaseModelStructure> structure_;

    std::shared_ptr<Component> buildComponent() override;
public:
    CarcassModelBuilder() = delete;
    explicit CarcassModelBuilder(const std::shared_ptr<CarcassModelReader> &reader, const std::shared_ptr<BaseModelStructure> &structure);

    ~CarcassModelBuilder() override = default;

    bool buildVertices() override;
    bool buildEdges() override;
    bool buildCenter() override;
};