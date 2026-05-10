#include "Platform.h"

Platform::Platform(float x, float y, float width, float height) {
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(sf::Vector2f(x, y));
    shape.setFillColor(sf::Color(139, 90, 43)); // brown like a building rooftop
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color(100, 60, 20));
}

void Platform::draw(sf::RenderWindow& window) {
    window.draw(shape);
}

sf::FloatRect Platform::getBounds() const {
    return shape.getGlobalBounds();
}