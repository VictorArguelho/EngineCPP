#pragma once

class Object;

class Component {
public:
    explicit Component(Object* object);

    void start();
    void update();

    [[nodiscard]] bool isActive() const;
    void setActive(bool active);

    [[nodiscard]] Object* getObject() const;

    virtual ~Component() = default;

protected:
    virtual void onStart() {}
    virtual void onUpdate() {}

private:
    Object* m_object;

    bool m_started = false;
    bool m_isActive = true;
};