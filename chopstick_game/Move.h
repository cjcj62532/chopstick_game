#pragma once

#include "Player.h"
#include "RuleSet.h"

class Move {
public:
    virtual ~Move() = default;

    // 행동을 적용하고, 성공하면 true를 반환한다.
    virtual bool execute(Player& current, Player& opponent,
        const RuleSet& rules) const = 0;
};

class AttackMove : public Move {
private:
    HandSide sourceHand;
    HandSide targetHand;

public:
    // 공격에 사용할 내 손과 대상이 될 상대 손을 지정한다.
    AttackMove(HandSide source, HandSide target);

    // 두 손이 모두 활성 상태일 때 상대 손에 공격 결과를 반영한다.
    bool execute(Player& current, Player& opponent,
        const RuleSet& rules) const override;
};

class RedistributeMove : public Move {
private:
    int newLeft;
    int newRight;

public:
    // 재분배 후 왼손과 오른손에 배정할 값을 지정한다.
    RedistributeMove(int left, int right);

    // 현재 플레이어에게 두 손의 재분배를 요청한다.
    bool execute(Player& current, Player& opponent,
        const RuleSet& rules) const override;
};