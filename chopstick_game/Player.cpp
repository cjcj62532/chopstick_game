#include "Player.h"

// 지정한 손을 반환한다.
Hand& Player::getHand(HandSide side) {
	return side == HandSide::Left ? leftHand : rightHand;
}

// 읽기 버전
const Hand& Player::getHand(HandSide side) const {
	return side == HandSide::Left ? leftHand : rightHand;
}

// 손가락 수의 합을 유지하며 두 손을 left, right로 재분배한다. 성공시 라운드의 재분배 기회를 소모한다.
bool Player::redistribute(int left, int right) {
	if (redistributionUsed || hasLost()) {
		return false;
	}

	if (left < 0 || left > 4 || right < 0 || right > 4) {
		return false;
	}

	const int previousLeft = leftHand.getFingers();
	const int previousRight = rightHand.getFingers();

	if (left + right != previousLeft + previousRight) {
		return false;
	}

	if (left == previousLeft && right == previousRight) {
		return false;
	}

	leftHand.setFingers(left);
	rightHand.setFingers(right);
	redistributionUsed = true;
	return true;
}

// 양손이 모두 비활성상태인지 확인
bool Player::hasLost() const {
	return !leftHand.isActive() && !rightHand.isActive();
}

// 성공한 재분배가 있었는지 확인한다.
bool Player::hasUsedRedistribution() const {
	return redistributionUsed;
}