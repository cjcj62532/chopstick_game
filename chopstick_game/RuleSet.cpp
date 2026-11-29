#include "RuleSet.h"

RuleSet::~RuleSet() = default;

// 게임모드 규칙에 따라 공격 받는 손의 새 값을 계산한다.

// 제거 모드(기본 모드)
int EliminationRules::attackResult(int attackerFingers, int targetFingers) const {

    const int sum = attackerFingers + targetFingers;
    return sum >= 5 ? 0 : sum;
}

// modulo 모드 (합을 5로 나눈 나머지를 반환)
int ModuloRules::attackResult(int attackerFingers, int targetFingers) const {

    return (attackerFingers + targetFingers) % 5;
}