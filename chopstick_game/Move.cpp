#include "Move.h"

// 내 공격 손과 상대의 대상 손을 저장한다.
AttackMove::AttackMove(HandSide source, HandSide target)
    : sourceHand(source), targetHand(target) {
}

// 두 손이 모두 활성 상태면 모드 규칙에 따라 상대 손의 값을 갱신한다.
bool AttackMove::execute(Player& current, Player& opponent,
    const RuleSet& rules) const {
    const Hand& attackingHand = current.getHand(sourceHand);
    Hand& defendingHand = opponent.getHand(targetHand);

    if (!attackingHand.isActive() || !defendingHand.isActive()) {
        return false;
    }

    const int result = rules.attackResult(attackingHand.getFingers(),
        defendingHand.getFingers());
    return defendingHand.setFingers(result);
}

// 재분배할 왼손과 오른손의 새 값을 저장한다.
RedistributeMove::RedistributeMove(int left, int right)
    : newLeft(left), newRight(right) {
}

// 현재 플레이어에게 재분배의 검증과 적용을 맡긴다.
bool RedistributeMove::execute(Player& current, Player&,
    const RuleSet&) const {
    return current.redistribute(newLeft, newRight);
}