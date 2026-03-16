#ifndef BASE_ITERATOR_H
#define BASE_ITERATOR_H

class BaseIterator
{
public:
    BaseIterator() = default;
    explicit BaseIterator(const BaseIterator &other) = default;
    explicit BaseIterator(BaseIterator &&other) = default;
    BaseIterator& operator=(const BaseIterator&) = default;
    BaseIterator& operator=(BaseIterator&&) = default;

    virtual ~BaseIterator() = 0;
protected:
    int container_index;
    int container_size;
};

BaseIterator::~BaseIterator() = default;

#endif
