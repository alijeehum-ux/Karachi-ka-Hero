#include "StrayDog.h"
#include <iostream>

void StrayDog::loadSprite() {
    if (!texture.loadFromFile("/Users/alihumayun/MarioGame/assets/dog.png"))
        std::cout << "Failed to load dog.png!" << std::endl;
    sprite = sf::Sprite(texture);
    sf::Vector2u ts = texture.getSize();
    if (ts.x > 0 && ts.y > 0)
        sprite.setScale(sf::Vector2f(45.f / ts.x, 35.f / ts.y));
}

StrayDog::StrayDog(float x, float y) : Enemy(x, y, 45.f, 35.f), sprite(texture) {
    loadSprite();
    sprite.setPosition(sf::Vector2f(x, y));
    moveSpeed      = 200.f;
    patrolDistance = 300.f;
    velocity.x     = moveSpeed;
}

void StrayDog::update(float dt) {
    if (!alive) return;
    velocity.y += 1800.f * dt;
    sprite.move(velocity * dt);
    if (sprite.getPosition().y + 35.f >= groundClamp) {
        sprite.setPosition(sf::Vector2f(sprite.getPosition().x, groundClamp - 35.f));
        velocity.y = 0;
    }
    if (sprite.getPosition().x > startX + patrolDistance) velocity.x = -moveSpeed;
    if (sprite.getPosition().x < startX)                  velocity.x =  moveSpeed;
    shape.setPosition(sprite.getPosition());
}

void StrayDog::draw(sf::RenderWindow& window) {
    if (!alive) return;
    window.draw(sprite);
}