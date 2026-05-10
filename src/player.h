#pragma once
#include <SFML/Graphics.hpp>

class Player {
private:
    sf::Texture texture;
    sf::Sprite  sprite{texture};
    sf::Vector2f velocity;
    bool onGround;
    int score;

    float moveSpeed = 300.f;
    float jumpForce = -700.f;
    float gravity   = 1800.f;

    void loadSprite();

public:
    Player(float x, float y);
    Player(const Player& other);
    Player& operator=(const Player& other);

    void update(float dt, float groundY);
    void draw(sf::RenderWindow& window);
    void jump();
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    void setOnGround(bool val);
    bool isOnGround() const;
    void setPositionY(float y);
    void stopVertical();
    int getScore() const;
    void addScore(int pts);
    void die();
    float getVelocityY() const;
};