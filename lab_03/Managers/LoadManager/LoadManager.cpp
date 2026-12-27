#include "LoadManager.h"
#include "SceneManager.h"
#include "ManagersContainer.h"
#include "SceneManagerExceptions.h"
#include "ManagerCreatorsExceptions.h"
#include "DirectorExceptions.h"

std::shared_ptr<LoadManager> LoadManager::getInstance()
{
    class Proxy : public LoadManager {};
    static std::shared_ptr<LoadManager> instance = std::make_shared<Proxy>();
    return instance;
}

LoadManager::LoadManager()
{
    readerSolution = std::make_shared<ReaderSolution>();

    readerSolution->registrateCreator("txt", ComponentType::MODEL, ReaderCreatorMaker::createCreator<TxtCarcassModelReaderCreator>);
    
    readerSolution->registrateCreator("obj", ComponentType::MODEL, ReaderCreatorMaker::createCreator<ObjCarcassModelReaderCreator>);

    readerSolution->registrateCreator("txt", ComponentType::CAMERA, ReaderCreatorMaker::createCreator<TxtDefaultCameraReaderCreator>);

    readerSolution->registrateCreator("obj", ComponentType::CAMERA, ReaderCreatorMaker::createCreator<ObjDefaultCameraReaderCreator>);

    directorSolution = std::make_shared<DirectorSolution>();

    directorSolution->registrateCreator(ComponentType::MODEL, DirectorCreatorMaker::createCreator<CarcassDirectorCreator>);

    directorSolution->registrateCreator(ComponentType::CAMERA, DirectorCreatorMaker::createCreator<CameraDirectorCreator>);
}

void LoadManager::loadComponent(size_t id, const LoadRequest &request)
{
    (void)id;
    auto readerCreator = readerSolution->createCreator(request.filename, request.componentType);

    if (!readerCreator)
        throw ReaderCreatorNotFoundException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    std::shared_ptr<BaseReader> reader = readerCreator->create(request.filename);

    auto directorCreator = directorSolution->createCreator(request.componentType);

    if (!directorCreator)
        throw DirectorCreatorNotFoundException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    auto director = directorCreator->create(reader, request.structureType);

    auto component = director->create();

    if (!component)
        throw DirectorCreationFailedException(__FILE__, typeid(*this).name(), __func__, __LINE__);

    auto sceneManager = ManagersContainer::getInstance()->getManager<SceneManager>(ManagerId::SCENE);
    if (sceneManager)
        (void)sceneManager->addComponent(component);
    else
        throw SceneManagerNotAvailableException(__FILE__, typeid(*this).name(), __func__, __LINE__);
}
