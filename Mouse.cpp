#include "Mouse.h"

std::pair<int, int> Mouse::GetPos() const noexcept
{
	return std::pair<int, int>(x,y);
}

bool Mouse::IsInWindow() const noexcept
{
	return InWindow;
}

bool Mouse::LeftIsPressed() const noexcept
{
	return LeftPressed;
}

bool Mouse::RightIsPressed() const noexcept
{
	return RightPressed;
}

Mouse::Event Mouse::Read() noexcept
{
	if (buffer.size() > 0u)
	{
		Mouse::Event e = buffer.front();
		buffer.pop();
		return e;
	}
	else
	{
		return Mouse::Event();
	}
}

void Mouse::Flush() noexcept
{
	buffer = std::queue<Event>();
}

void Mouse::OnMouseMove(int x, int y) noexcept
{  
	float pi = 3.14159265359;
	Mouse::x -= x-500;
	Mouse::y -= y-500;

	if (Mouse::y >= pi/2.0 * sencitivity) { Mouse::y = pi / 2.0 * sencitivity; }
	if (Mouse::y <= -pi/2.0* sencitivity) { Mouse::y = -pi / 2.0 * sencitivity; }

	SetCursorPos(500, 500);
	buffer.push(Mouse::Event(Mouse::Event::Type::Move, *this));
	TrimBuffer();
}

void Mouse::OnMouseEnter() noexcept
{
	InWindow = true;

	buffer.push(Mouse::Event(Mouse::Event::Type::MouseIn, *this));
	TrimBuffer();
}

void Mouse::OnMouseLeave() noexcept
{
	InWindow = false;

	buffer.push(Mouse::Event(Mouse::Event::Type::MouseOut, *this));
	TrimBuffer();
}

void Mouse::OnLeftPressed(int x, int y) noexcept
{
	LeftPressed = true;

	buffer.push(Mouse::Event(Mouse::Event::Type::LPress, *this));
	TrimBuffer();
}

void Mouse::OnRightPressed(int x, int y) noexcept
{
	RightPressed = true;

	buffer.push(Mouse::Event(Mouse::Event::Type::RPress, *this));
	TrimBuffer();
}

void Mouse::OnLeftReleased(int x, int y) noexcept
{
	LeftPressed = false;

	buffer.push(Mouse::Event(Mouse::Event::Type::LRelease, *this));
	TrimBuffer();
}

void Mouse::OnRightReleased(int x, int y) noexcept
{
	RightPressed = false;

	buffer.push(Mouse::Event(Mouse::Event::Type::RRelease, *this));
	TrimBuffer();
}

void Mouse::OnWheelUp(int x, int y) noexcept
{
	buffer.push(Mouse::Event(Mouse::Event::Type::WheelUp, *this));
	TrimBuffer();
}

void Mouse::OnWheelDown(int x, int y) noexcept
{
	buffer.push(Mouse::Event(Mouse::Event::Type::WheelDown, *this));
	TrimBuffer();
}

bool Mouse::IsEmpty() const noexcept
{
	return buffer.empty();
}

void Mouse::TrimBuffer() noexcept
{
	while (buffer.size() > BufferSize)
	{
		buffer.pop();
	}
}
