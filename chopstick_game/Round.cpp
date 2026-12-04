#include "Round.h"

// 라운드의 선공 플레이어를 지정한다.
Round::Round(PlayerId firstPlayer)
    : currentTurn(firstPlayer) {
}

// 행동을 적용한 뒤 라운드 승패를 확인하고 다음 차례를 정한다.
bool Round::play(const Move& move, const RuleSet& rules) {
    if (result != GameResult::InProgress) {
        return false;
    }

    const bool isPlayer1Turn = currentTurn == PlayerId::Player1;
    Player& current = isPlayer1Turn ? player1 : player2;
    Player& opponent = isPlayer1Turn ? player2 : player1;

    // 유효하지 않은 행동이면 현재 차례를 유지한다.
    if (!move.execute(current, opponent, rules)) {
        return false;
    }

    // 상대가 패배하면 승자를 기록하고, 진행 중이면 차례를 넘긴다.
    if (opponent.hasLost()) {
        result = isPlayer1Turn ? GameResult::Player1Won
            : GameResult::Player2Won;
    }
    else {
        currentTurn = isPlayer1Turn ? PlayerId::Player2
            : PlayerId::Player1;
    }

    return true;
}

// 현재 차례를 반환한다.
PlayerId Round::getCurrentTurn() const {
    return currentTurn;
}

// 라운드의 진행 상태 또는 승자를 반환한다.
GameResult Round::getResult() const {
    return result;
}

// 지정한 플레이어의 상태를 읽기 전용으로 제공한다.
const Player& Round::getPlayer(PlayerId id) const {
    return id == PlayerId::Player1 ? player1 : player2;
}