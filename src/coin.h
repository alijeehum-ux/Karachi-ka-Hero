#pragma once
#include <SFML/Graphics.hpp>

class Coin {
private:
    sf::Texture texture;
    sf::Sprite  sprite{texture};
    bool collected;

public:
    Coin(float x, float y);
    Coin(const Coin& other);
    Coin& operator=(const Coin& other);
    void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool isCollected() const;
    void collect();
};