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

        [[nodiscard]] int getLayer() const;
        void setLayer(int layer);

        [[nodiscard]] sf::Vector2f getScale() const;
        void setScale(sf::Vector2f scale);

        [[nodiscard]] sf::Angle getRotation() const;
        void setRotation(sf::Angle rotation);

        [[nodiscard]] sf::Color getColor() const;
        void setColor(sf::Color color);

        [[nodiscard]] const std::string& getTextureId() const;
        void setTexture(const std::string& textureId);

        [[nodiscard]] sf::FloatRect getBounds() const;

    protected:
        void onUpdate() override;

    private:
        Sprite* m_sprite = nullptr;
        std::string m_textureId;
};