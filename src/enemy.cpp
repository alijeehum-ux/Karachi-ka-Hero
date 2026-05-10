#include "Enemy.h"

Enemy::Enemy(float x, float y, float width, float height) {
    shape.setSize(sf::Vector2f(width, height));
    shape.setPosition(sf::Vector2f(x, y));
    shape.setFillColor(sf::Color(255, 165, 0));
    velocity = sf::Vector2f(moveSpeed, 0.f);
    alive    = true;
    startX   = x;
}

void Enemy::update(float dt) {
    if (!alive) return;
    velocity.y += 1800.f * dt;
    shape.move(velocity * dt);
    if (shape.getPosition().y + shape.getSize().y >= groundClamp) {
        shape.setPosition(sf::Vector2f(shape.getPosition().x, groundClamp - shape.getSize().y));
        velocity.y = 0;
    }
    if (shape.getPosition().x > startX + patrolDistance) velocity.x = -moveSpeed;
    if (shape.getPosition().x < startX)                  velocity.x =  moveSpeed;
}

void Enemy::draw(sf::RenderWindow& window) {
    if (!alive) return;
    window.draw(shape);
}

sf::FloatRect Enemy::getBounds() const { return shape.getGlobalBounds(); }
bool          Enemy::isAlive()   const { return alive; }
void          Enemy::setAlive(bool val) { alive = val; }
sf::Vector2f  Enemy::getPosition() const { return shape.getPosition(); }