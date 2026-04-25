#pragma once

#include <memory>

#include "BaseModel.h"
#include "BaseModelStructure.h"
#include "Memento.h"

class CarcassModel : public BaseModel
{
private:
    std::shared_ptr<BaseModelStructure> structure_;
public:
    CarcassModel() = default;
    explicit CarcassModel(std::shared_ptr<BaseModelStructure> structure) noexcept : structure_(structure) {}
    explicit CarcassModel(const CarcassModel &other);
    CarcassModel(CarcassModel &&other);

    CarcassModel &operator=(const CarcassModel &other);
    CarcassModel &operator=(CarcassModel &&other);

    ~CarcassModel() override = default;

    std::optional<Vertex> getCenter() const override;

    void accept(std::shared_ptr<BaseVisitor> visitor) override;

    std::unique_ptr<BaseMemento> createMemento() const override;
    void restoreMemento(std::unique_ptr<BaseMemento> memento) override;

    std::shared_ptr<Component> clone() const override;
};
