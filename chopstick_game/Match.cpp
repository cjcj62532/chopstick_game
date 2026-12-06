#include "Match.h"

// 선택한 규칙을 준비하고 플레이어 1이 선공하는 첫 라운드를 시작한다.
void Match::start(GameMode newMode) {
    if (newMode == GameMode::Modulo) {
        rules = std::make_unique<ModuloRules>();
    }
    else {
        rules = std::make_unique<EliminationRules>();
    }

    mode = newMode;
    player1Wins = 0;
    player2Wins = 0;
    roundNumber = 1;
    result = GameResult::InProgress;
    currentRound.emplace(PlayerId::Player1);
}

GameMode Match::getMode() const {
    return mode;
}

// 성공한 행동으로 라운드가 끝났을 때 승자의 점수를 올린다.
bool Match::play(const Move& move) {
    if (!currentRound || result != GameResult::InProgress) {
        return false;
    }

    // 종료된 라운드나 유효하지 않은 행동은 Round에서 거절한다.
    if (!currentRound->play(move, *rules)) {
        return false;
    }

    const GameResult roundResult = currentRound->getResult();
    if (roundResult == GameResult::InProgress) {
        return true;
    }

    int& winnerWins = roundResult == GameResult::Player1Won
        ? player1Wins
        : player2Wins;

    ++winnerWins;
    if (winnerWins == WinsToFinish) {
        result = roundResult;
    }

    return true;
}

// 새 Round를 생성해 양손과 재분배 기회를 초기화하고 선공을 교대한다.
bool Match::startNextRound() {
    if (!currentRound || result != GameResult::InProgress ||
        currentRound->getResult() == GameResult::InProgress) {
        return false;
    }

    ++roundNumber;

    const PlayerId firstPlayer = roundNumber % 2 == 1
        ? PlayerId::Player1
        : PlayerId::Player2;

    currentRound.emplace(firstPlayer);
    return true;
}

// 두 플레이어 중 지정한 쪽의 승수를 조회한다.
int Match::getWins(PlayerId player) const {
    return player == PlayerId::Player1 ? player1Wins : player2Wins;
}

// 첫 라운드를 1로 세는 현재 라운드 번호를 반환한다.
int Match::getRoundNumber() const {
    return roundNumber;
}

// 2승에 도달한 플레이어가 있으면 그 승리 결과를 반환한다.
GameResult Match::getResult() const {
    return result;
}

// 화면이나 콘솔에서 라운드 상태를 조회할 수 있게 한다.
const Round* Match::getCurrentRound() const {
    return currentRound ? &*currentRound : nullptr;
}
