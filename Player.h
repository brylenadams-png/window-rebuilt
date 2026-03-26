#pragma once
#include <string>
#include <cmath>
#include "Keyboard.h"
#include "Mouse.h"
#include <DirectXMath.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include "Graphics.h"
class Player {
public:
    Player();
    ~Player() = default;

    // getters / setters
    int getHealth() const;
    void setHealth(int h);

    int getScore() const;
    void setScore(int s);

    std::string getName() const;
    void setName(const std::string& n);

    float getDrag() const;
    void setDrag(float d);

    float getPositionX() const;
    float getPositionY() const;
    float getPositionZ() const;

    float getPitch() const { return pitch; }
    float getYaw() const { return yaw; }
    float getScreenWidth() const { return (float)width; }
    float getScreenHeight() const { return (float)height; }
	void setScreenWidth(int w) { width = w; }
	void setScreenHeight(int h) { height = h; }

    void setPosition(float x, float y, float z);
    void setSensitivity(float s) { sensitivity = s; mouse->SetSencitivity(s); }
    void setForces(float x, float y, float z, float max);
    void setForces(float x, float y, float z);
    void PlayerMove(float x, float y);

    void ApplyMotion();
    void getInput();

    void setKeyboardMouse(Keyboard* k, Mouse* m);

private:
    int health;
    int score;
    std::string name;
    float drag;

    float position[3];
    float velocity[3];
    float force[3];
	float sensitivity = 1000.0f;
    float pitch, yaw;
	float mx, my;
    int width, height;

    Keyboard* keyboard;
    Mouse* mouse;
};
