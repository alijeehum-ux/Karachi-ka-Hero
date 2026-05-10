#pragma once
#include <SFML/Graphics.hpp>

class Enemy {
protected:
    sf::RectangleShape shape;
    sf::Vector2f velocity;
    bool alive;
    float moveSpeed     = 100.f;
    float startX        = 0.f;
    float patrolDistance = 200.f;
    float groundClamp   = 650.f; // each enemy clamps to its own ground

public:
    Enemy(float x, float y, float width, float height);
    virtual void update(float dt);
    virtual void draw(sf::RenderWindow& window);
    sf::FloatRect getBounds() const;
    bool isAlive() const;
    void setAlive(bool val);
    sf::Vector2f getPosition() const;
    void setPatrol(float start, float distance) {
        startX = start;
        patrolDistance = distance;
    }
    void setGroundClamp(float y) { groundClamp = y; }
};