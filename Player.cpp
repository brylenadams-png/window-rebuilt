#include "Player.h"

// Constructor
Player::Player()
    : health(100),
    score(0),
    name("jimm"),
    drag(0.01f),
    position{ 0.0f, 0.0f, 5.0f },
    velocity{ 0.0f, 0.0f, 0.0f },
    force{ 0.0f, 0.0f, 0.0f },
    mx(0.0f),
    my(0.0f),
    width(100),
    height(100),
    keyboard(nullptr),
    mouse(nullptr)
{
    int i = 0;
}

int Player::getHealth() const { return health; }
void Player::setHealth(int h) { health = h; }

int Player::getScore() const { return score; }
void Player::setScore(int s) { score = s; }

std::string Player::getName() const { return name; }
void Player::setName(const std::string& n) { name = n; }

float Player::getDrag() const { return drag; }
void Player::setDrag(float d) { drag = d; }

float Player::getPositionX() const { return position[0]; }
float Player::getPositionY() const { return position[1]; }
float Player::getPositionZ() const { return position[2]; }

void Player::setPosition(float x, float y, float z) {
    position[0] = x;
    position[1] = y;
    position[2] = z;
}

void Player::setForces(float x, float y, float z, float max) {
    force[0] += x;
    force[1] += y;
    force[2] += z;

    // Clamp force magnitude
    float mag = std::sqrt(force[0] * force[0] + force[1] * force[1] + force[2] * force[2]);
    if (mag > max) {
        float factor = max / mag;
        force[0] *= factor;
        force[1] *= factor;
        force[2] *= factor;
    }
}

void Player::setForces(float x, float y, float z) {
    force[0] += x;
    force[1] += y;
    force[2] += z;
}
void Player::PlayerMove(float forward, float right) {
    force[0] += sin(yaw) * cos(pitch) * forward + sin(yaw+ 3.14159265359f / 2.0f) * right;
    force[1] += - sin(pitch) * forward;
    force[2] += - cos(yaw) * cos(pitch) * forward - cos(yaw + 3.14159265359f / 2.0f) * right;
}

void Player::ApplyMotion() {
    getInput();

    // Convert angles to radians
    yaw = mx / sensitivity;
    pitch = my / sensitivity;


    // Apply rotated force to velocity
	velocity[0] += force[0];
    velocity[1] += force[1];
    velocity[2] += force[2];

    // Apply drag
    velocity[0] *= (1.0f - drag);
    velocity[1] *= (1.0f - drag);
    velocity[2] *= (1.0f - drag);

    // Update position
    position[0] += velocity[0];
    position[1] += velocity[1];
    position[2] += velocity[2];

    // Reset force
    force[0] = force[1] = force[2] = 0.0f;
}

void Player::getInput() {
    mx = mouse ? mouse->x : 0.0f;
    my = mouse ? mouse->y : 0.0f;

    if (keyboard) {
        if (keyboard->KeyIsPressed('W')) PlayerMove(0.001f, 0.0f);
        if (keyboard->KeyIsPressed('A')) PlayerMove(0.0f, 0.001f);
        if (keyboard->KeyIsPressed('S')) PlayerMove(-0.001f, 0.0f);
        if (keyboard->KeyIsPressed('D')) PlayerMove(0.0f, -0.001f);
    }
}

void Player::setKeyboardMouse(Keyboard* k, Mouse* m) {
    keyboard = k;
    mouse = m;
}
