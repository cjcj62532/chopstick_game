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
	bool hasUsedRedistribution() const;			// 이번 라운드에서 재분배를 사용했는지 반환한다. redistributionUsed의 getter

	bool redistribute(int left, int right);
	bool hasLost() const;
};