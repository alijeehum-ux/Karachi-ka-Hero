#include "Coin.h"
#include <iostream>

void loadCoinSprite(sf::Texture& texture, sf::Sprite& sprite) {
    if (!texture.loadFromFile("/Users/alihumayun/MarioGame/assets/chai.png"))
        std::cout << "Failed to load chai.png!" << std::endl;
    sprite = sf::Sprite(texture);
    sf::Vector2u ts = texture.getSize();
    if (ts.x > 0 && ts.y > 0)
        sprite.setScale(sf::Vector2f(30.f / ts.x, 30.f / ts.y));
}

Coin::Coin(float x, float y) : sprite(texture) {
    loadCoinSprite(texture, sprite);
    sprite.setPosition(sf::Vector2f(x, y));
    collected = false;
}

Coin::Coin(const Coin& other) : sprite(texture) {
    loadCoinSprite(texture, sprite);
    sprite.setPosition(other.sprite.getPosition());
    collected = other.collected;
}

Coin& Coin::operator=(const Coin& other) {
    if (this != &other) {
        loadCoinSprite(texture, sprite);
        sprite.setPosition(other.sprite.getPosition());
        collected = other.collected;
    }
    return *this;
}

void Coin::draw(sf::RenderWindow& window) {
    if (!collected)
        window.draw(sprite);
}

sf::FloatRect Coin::getBounds() const {
    return sprite.getGlobalBounds();
}

bool Coin::isCollected() const {
    return collected;
}

void Coin::collect() {
    collected = true;
}