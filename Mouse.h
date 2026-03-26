#pragma once

#include "win.h"
#include <iostream>
#include <queue>
#include <bitset>

class Mouse {
	friend class NibWin;
	friend class Player;
public:
	class Event {
	public:
		enum class Type {
			LPress,
			LRelease,
			RPress,
			RRelease,
			WheelUp,
			WheelDown,
			MouseIn,
			MouseOut,
			Move,
			Invalid
		};
	private:
		Type type;
		bool LeftPressed;
		bool RightPressed;
		int x;
		int y;
	public:
		Event()
			:
			type(Type::Invalid),
			LeftPressed(false),
			RightPressed(false),
			x(0),
			y(0)
		{}
		Event(Type type, const Mouse& parent)
			:
			type(type),
			LeftPressed(parent.LeftPressed),
			RightPressed(parent.RightPressed),
			x(parent.x),
			y(parent.y)
		{}
		
		bool IsValid() const noexcept
		{
			return type != Type::Invalid;
		}
		Type GetType()
		{
			return type;
		}
		std::pair<int, int> GetPos() const noexcept
		{
			return { x, y };
		}
		int GetPosx() const noexcept
		{
			return x;
		}
		int GetPosy() const noexcept
		{
			return y;
		}
		bool LeftIsPressed() const noexcept
		{
			return LeftPressed;
		}
		bool RightIsPressed() const noexcept
		{
			return RightPressed;
		}

		


	};

public:

	Mouse() = default;
	std::pair<int, int> GetPos() const noexcept;
	bool IsInWindow() const noexcept;
	bool LeftIsPressed() const noexcept;
	bool RightIsPressed() const noexcept;
	Mouse::Event Read() noexcept;
	void SetSencitivity(float s) { sencitivity = s; }
	bool IsEmpty() const noexcept;
	void Flush() noexcept;	
	int x = 0;
	int y = 0;
private:

	void OnMouseMove(int x, int y) noexcept;
	void OnMouseEnter() noexcept;
	void OnMouseLeave() noexcept;
	void OnLeftPressed(int x, int y) noexcept;
	void OnRightPressed(int x, int y) noexcept;
	void OnLeftReleased(int x, int y) noexcept;
	void OnRightReleased(int x, int y) noexcept;
	void OnWheelUp(int x, int y) noexcept;
	void OnWheelDown(int x, int y) noexcept;
	void TrimBuffer() noexcept;

private:
	static constexpr unsigned int BufferSize = 16u;

	bool LeftPressed;
	bool RightPressed;
	float sencitivity = 1000.0f;
	bool InWindow;
	std::queue<Event> buffer;


};

