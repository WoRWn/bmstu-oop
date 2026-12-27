#include "CarcassModelReaderImplementor.h"
#include "ReadersExceptions.h"

CarcassModelReaderImplementor::CarcassModelReaderImplementor(const std::string &filename) : file_(filename, std::ios::binary)
{
    if (!file_.is_open())
        throw ReaderInvalidFileFormatException(__FILE__, typeid(*this).name(), __func__, __LINE__);
}