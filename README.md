Karachi Ka Hero

Karachi Ka Hero is a 2D side-scrolling platformer game built in C++ using the SFML framework.
The game takes inspiration from different areas of Karachi and combines platforming mechanics with local themes, enemies, and environments to create a unique gameplay experience.

Players must jump across platforms, avoid dangerous enemies, collect chai cups, and survive through increasingly difficult Karachi-themed levels.

⸻

Why Karachi Ka Hero?

Most beginner platform games use fantasy worlds or generic environments.
Karachi Ka Hero was created to make the gameplay feel culturally familiar and more connected to real-life surroundings.

The game represents the fast-paced and chaotic energy of Karachi through:

* Rickshaw enemies
* Stray dogs
* Busy environments
* Karachi-based locations
* Local humor and references

The goal was to create something fun while also practicing Object-Oriented Programming and game development concepts.

⸻

Features

* Multiple Karachi-themed levels
* Smooth player movement and jumping
* Gravity and platform physics
* Enemy AI with patrol movement
* Coin collection system using chai cups
* Collision detection system
* Multiple enemy types
* Increasing level difficulty
* SFML graphics and rendering
* Object-Oriented Programming implementation
* Beginner-friendly game structure

⸻

Core Components

Player

Represents the main character controlled by the user.

Responsibilities:

* Movement
* Jumping
* Gravity handling
* Collision detection
* Score management
* Rendering player sprite

Important Variables:

* velocity
* moveSpeed
* jumpForce
* gravity
* score
* onGround

Important Methods:

* update()
* draw()
* jump()
* addScore()
* die()

⸻

Enemy

Base class for all enemy types.

Responsibilities:

* Patrol movement
* Enemy physics
* Rendering
* Collision boundaries

Features:

* Shared movement logic
* Reusable enemy structure
* Easy inheritance for future enemy types

⸻

Rickshaw

Derived from the Enemy class.

Features:

* Rickshaw sprite
* Faster patrol movement
* Platform-based enemy AI

⸻

StrayDog

Another enemy derived from Enemy.

Features:

* Dog sprite
* Faster and wider patrol range
* Increased difficulty for players

⸻

Platform

Represents platforms and surfaces.

Responsibilities:

* Store position and size
* Provide collision boundaries
* Allow player movement across the map

⸻

Coin

Represents collectible chai cups.

Responsibilities:

* Score collection
* Rendering collectibles
* Tracking collected state

⸻

Gameplay

The player must:

* Move through Karachi-themed levels
* Avoid enemies
* Jump across platforms
* Collect chai cups
* Reach the portal/end point

Falling into trenches or colliding with enemies results in losing progress.

⸻

Levels

Saddar

Introductory level with easier jumps and fewer enemies.

Clifton

Introduces larger gaps and trenches.

Korangi

Adds faster enemies and more difficult platforming.

Lyari

Focuses on tighter spaces and reaction-based movement.

Sea View

Final level with the highest difficulty.

⸻

OOP Concepts Used

Encapsulation

Each class stores and manages its own data internally.

Inheritance

Rickshaw and StrayDog inherit from the Enemy base class.

Polymorphism

Enemy classes override update() and draw() functions.

Abstraction

Complex game mechanics are hidden inside class methods.

⸻

Folder Structure

The files listed below contain .cpp and/or .h extensions.

Player        → Player movement and physics
Enemy         → Base enemy class
Rickshaw      → Rickshaw enemy
StrayDog      → Dog enemy
Platform      → Platforms and collision surfaces
Coin          → Collectible chai cups
Level         → Level handling logic
Game          → Main game loop and rendering
Assets        → Sprites, textures, backgrounds
