#include "Player.h"
#include <iostream>

void Player::loadSprite() {
    if (!texture.loadFromFile("/Users/alihumayun/MarioGame/assets/ali.png"))
        std::cout << "Failed to load ali.png!" << std::endl;
    sprite = sf::Sprite(texture);
    sf::Vector2u ts = texture.getSize();
    if (ts.x > 0 && ts.y > 0)
        sprite.setScale(sf::Vector2f(50.f / ts.x, 60.f / ts.y));
}

Player::Player(float x, float y) : sprite(texture) {
    loadSprite();
    sprite.setPosition(sf::Vector2f(x, y));
    velocity = sf::Vector2f(0.f, 0.f);
    onGround = false;
    score    = 0;
}

Player::Player(const Player& other) : sprite(texture) {
    loadSprite();
    sprite.setPosition(other.sprite.getPosition());
    velocity = other.velocity;
    onGround = other.onGround;
    score    = other.score;
}

Player& Player::operator=(const Player& other) {
    if (this != &other) {
        loadSprite();
        sprite.setPosition(other.sprite.getPosition());
        velocity = other.velocity;
        onGround = other.onGround;
        score    = other.score;
    }
    return *this;
}

void Player::update(float dt, float groundY) {
    velocity.x = 0;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
        velocity.x = moveSpeed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
        velocity.x = -moveSpeed;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && onGround) {
        velocity.y = jumpForce;
        onGround   = false;
    }

    velocity.y += gravity * dt;
    sprite.move(sf::Vector2f(velocity.x * dt, 0));
    sprite.move(sf::Vector2f(0, velocity.y * dt));

    // Left screen lock
    if (sprite.getPosition().x < 0.f)
        sprite.setPosition(sf::Vector2f(0.f, sprite.getPosition().y));
    // Top screen lock
if (sprite.getPosition().y < 0.f)
{
    sprite.setPosition(sf::Vector2f(sprite.getPosition().x, 0.f));
    velocity.y = 0;
}
    if (sprite.getPosition().y + 60.f >= groundY) {
        sprite.setPosition(sf::Vector2f(sprite.getPosition().x, groundY - 60.f));
        velocity.y = 0;
        onGround   = true;
    }
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}

void Player::jump() {
    if (onGround) {
        velocity.y = jumpForce;
        onGround   = false;
    }
}

sf::FloatRect Player::getBounds() const { return sprite.getGlobalBounds(); }
sf::Vector2f  Player::getPosition() const { return sprite.getPosition(); }
void  Player::setOnGround(bool val) { onGround = val; }
bool  Player::isOnGround() const { return onGround; }
void  Player::setPositionY(float y) { sprite.setPosition(sf::Vector2f(sprite.getPosition().x, y)); }
void  Player::stopVertical() { velocity.y = 0; }
int   Player::getScore() const { return score; }
void  Player::addScore(int pts) { score += pts; }
float Player::getVelocityY() const { return velocity.y; }
void  Player::die() { score = 0; velocity = sf::Vector2f(0.f, 0.f); }