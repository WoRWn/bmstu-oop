#include "ReaderCreators.h"

#include "CarcassModelReader.h"
#include "TxtCarcassModelReaderImplementor.h"
#include "ObjCarcassModelReaderImplementor.h"
#include "DefaultCameraReader.h"
#include "TxtDefaultCameraReaderImplementor.h"
#include "ObjDefaultCameraReaderImplementor.h"

std::unique_ptr<BaseReader> TxtCarcassModelReaderCreator::create(const std::string &filename) const
{
    return std::make_unique<CarcassModelReader>(std::make_shared<TxtCarcassModelReaderImplementor>(filename));
}

std::unique_ptr<BaseReader> ObjCarcassModelReaderCreator::create(const std::string &filename) const
{
    return std::make_unique<CarcassModelReader>(std::make_shared<ObjCarcassModelReaderImplementor>(filename));
}

std::unique_ptr<BaseReader> TxtDefaultCameraReaderCreator::create(const std::string &filename) const
{
    return std::make_unique<DefaultCameraReader>(std::make_shared<TxtDefaultCameraReaderImplementor>(filename));
}

std::unique_ptr<BaseReader> ObjDefaultCameraReaderCreator::create(const std::string &filename) const
{
    return std::make_unique<DefaultCameraReader>(std::make_shared<ObjDefaultCameraReaderImplementor>(filename));
}
