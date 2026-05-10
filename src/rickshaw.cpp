#include "Rickshaw.h"
#include <iostream>

void Rickshaw::loadSprite() {
    if (!texture.loadFromFile("/Users/alihumayun/MarioGame/assets/rickshaw.png"))
        std::cout << "Failed to load rickshaw.png!" << std::endl;
    sprite = sf::Sprite(texture);
    sf::Vector2u ts = texture.getSize();
    if (ts.x > 0 && ts.y > 0)
        sprite.setScale(sf::Vector2f(60.f / ts.x, 40.f / ts.y));
}

Rickshaw::Rickshaw(float x, float y) : Enemy(x, y, 60.f, 40.f), sprite(texture) {
    loadSprite();
    sprite.setPosition(sf::Vector2f(x, y));
    moveSpeed = 150.f;
    velocity.x = moveSpeed;
}

void Rickshaw::update(float dt) {
    if (!alive) return;
    velocity.y += 1800.f * dt;
    sprite.move(velocity * dt);
    if (sprite.getPosition().y + 40.f >= groundClamp) {
        sprite.setPosition(sf::Vector2f(sprite.getPosition().x, groundClamp - 40.f));
        velocity.y = 0;
    }
    if (sprite.getPosition().x > startX + patrolDistance) velocity.x = -moveSpeed;
    if (sprite.getPosition().x < startX)                  velocity.x =  moveSpeed;
    shape.setPosition(sprite.getPosition());
}

void Rickshaw::draw(sf::RenderWindow& window) {
    if (!alive) return;
    window.draw(sprite);
}