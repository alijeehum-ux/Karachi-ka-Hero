#pragma once
#include "Enemy.h"

class Rickshaw : public Enemy {
private:
    sf::Texture texture;
    sf::Sprite  sprite{texture};
    void loadSprite();
public:
    Rickshaw(float x, float y);
    void update(float dt) override;
    void draw(sf::RenderWindow& window) override;
};