#include "CarcassModel.h"
#include "CarcassModelMemento.h"

CarcassModel::CarcassModel(const CarcassModel &other)
{
    if (other.structure_)
    {
        structure_ = other.structure_->clone();
    }
}

CarcassModel::CarcassModel(CarcassModel &&other)
{
    if (other.structure_)
    {
        structure_ = std::move(other.structure_);
    }
}

CarcassModel &CarcassModel::operator=(const CarcassModel &other)
{
    if (this != &other)
    {
        if (other.structure_)
        {
            structure_ = other.structure_->clone();
        }
    }
    return *this;
}


CarcassModel &CarcassModel::operator=(CarcassModel &&other)
{
    if (this != &other)
    {
        if (other.structure_)
        {
            structure_ = std::move(other.structure_);
        }
    }
    return *this;
}

std::optional<Vertex> CarcassModel::getCenter() const
{
    return structure_ ? std::optional<Vertex>(structure_->getCenter()) : std::nullopt;
}

void CarcassModel::accept(std::shared_ptr<BaseVisitor> visitor)
{
    visitor->visit(structure_);
}

std::unique_ptr<BaseMemento> CarcassModel::createMemento() const
{
    auto memento = std::make_unique<CarcassModelMemento>();
    memento->set(std::make_unique<CarcassModel>(structure_->clone()));
    return memento;
}

void CarcassModel::restoreMemento(std::unique_ptr<BaseMemento> memento)
{
    if (!memento)
        return;

    auto carcassModelMemento = static_cast<CarcassModelMemento *>(memento.get());
    auto componentPtr = carcassModelMemento->get();

    if (!componentPtr)
        return;

    auto restoredModel = std::unique_ptr<CarcassModel>(static_cast<CarcassModel *>(componentPtr.release()));
    *this = *restoredModel;
}

std::shared_ptr<Component> CarcassModel::clone() const
{
    if (!structure_)
        return std::make_shared<CarcassModel>(nullptr);
    return std::make_shared<CarcassModel>(structure_->clone());
}
