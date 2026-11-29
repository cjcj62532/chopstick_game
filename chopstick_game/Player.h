#pragma once

#include "Hand.h"

enum class HandSide {
	Left,
	Right
};

class Player {
private:
	Hand leftHand;
	Hand rightHand;
	bool redistributionUsed = false;

public:
	Hand& getHand(HandSide side);
	const Hand& getHand(HandSide side) const;

	bool redistribute(int left, int right);
	bool hasLost() const;
};