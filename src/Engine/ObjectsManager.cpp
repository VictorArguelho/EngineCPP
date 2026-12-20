#include "Engine/ObjectsManager.hpp"

void ObjectsManager::start() {
    processPendingDestroy();

    const std::size_t count = m_objects.size();

    for (std::size_t i = 0; i < count; ++i)
        m_objects[i]->start();
}

void ObjectsManager::update() {
    processPendingDestroy();

    const std::size_t count = m_objects.size();

    for (std::size_t i = 0; i < count; ++i)
        m_objects[i]->update();
}

Object* ObjectsManager::createObject() {
    auto object = std::make_unique<Object>();
    Object* ptr = object.get();

    m_objects.push_back(std::move(object));

    return ptr;
}

void ObjectsManager::destroyObject(Object* object) {
    if (object == nullptr)
        return;

    m_pendingDestroy.push_back(object);
}

void ObjectsManager::processPendingDestroy() {
    if (m_pendingDestroy.empty())
        return;

    std::erase_if(m_objects, [](const auto& item) {
        return std::find(
            m_pendingDestroy.begin(),
            m_pendingDestroy.end(),
            item.get()
        ) != m_pendingDestroy.end();
    });

    m_pendingDestroy.clear();
}