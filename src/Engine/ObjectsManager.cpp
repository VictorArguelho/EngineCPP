#include "Engine/ObjectsManager.hpp"

void ObjectsManager::start() {
    processPendingDestroy();

    std::vector<Object*> objects;

    for (const auto& object : m_objects)
        objects.push_back(object.get());

    for (Object* object : objects)
        object->start();
}

void ObjectsManager::update() {
    processPendingDestroy();

    std::vector<Object*> objects;

    for (const auto& object : m_objects)
        objects.push_back(object.get());

    for (Object* object : objects)
        object->update();
}

Object* ObjectsManager::createObject() {
    auto object = std::make_unique<Object>();
    Object* ptr = object.get();

    m_objects.push_back(std::move(object));

    return ptr;
}

void ObjectsManager::destroyObject(Object* object) {
    m_pendingDestroy.push_back(object);
}

void ObjectsManager::processPendingDestroy() {
    for (Object* object : m_pendingDestroy) {
        std::erase_if(m_objects, [object](const auto& item) {
            return item.get() == object;
        });
    }

    m_pendingDestroy.clear();
}