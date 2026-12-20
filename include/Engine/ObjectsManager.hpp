#pragma once

#include <memory>
#include <vector>

#include "Object.hpp"

class ObjectsManager {
public:
    static void start();
    static void update();

    static Object* createObject();
    static void destroyObject(Object* object);

private:
    static void processPendingDestroy();

    inline static std::vector<std::unique_ptr<Object>> m_objects;
    inline static std::vector<Object*> m_pendingDestroy;
};