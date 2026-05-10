#pragma once
#include "Enemy.h"

class StrayDog : public Enemy {
private:
    sf::Texture texture;
    sf::Sprite  sprite{texture};
    void loadSprite();
public:
    StrayDog(float x, float y);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};