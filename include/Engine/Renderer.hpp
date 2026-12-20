#pragma once

#include <string>

#include <SFML/System/Vector2.hpp>
#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Angle.hpp>

#include "Engine/Component.hpp"
#include "Graphics/Sprite.hpp"

class Renderer : public Component {
public:
    explicit Renderer(Object* object);

    int getLayer() const;
    void setLayer(int layer);

    sf::Vector2f getScale() const;
    void setScale(sf::Vector2f scale);

    sf::Angle getRotation() const;
    void setRotation(sf::Angle rotation);

    sf::Color getColor() const;
    void setColor(sf::Color color);

    const std::string& getTextureId() const;
    void setTexture(const std::string& textureId);

    sf::FloatRect getBounds() const;

protected:
    void onUpdate() override;

private:
    Sprite* m_sprite = nullptr;
    std::string m_textureId;
};