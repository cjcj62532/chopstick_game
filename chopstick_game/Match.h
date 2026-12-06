#pragma once

#include <memory>
#include <optional>

#include "Round.h"

enum class GameMode {
    Elimination,        // 제거 모드
    Modulo              // 나눗셈 모드
};

class Match {
private:
    static constexpr int WinsToFinish = 2;

    int player1Wins = 0;
    int player2Wins = 0;
    int roundNumber = 0;
    GameResult result = GameResult::InProgress;
    GameMode mode = GameMode::Elimination;

    std::optional<Round> currentRound;
    std::unique_ptr<RuleSet> rules;

public:
    // 선택한 게임 모드로 새 매치를 시작하고 점수를 초기화한다.
    void start(GameMode mode);
    GameMode getMode() const;

    // 현재 라운드에 행동을 적용하고, 라운드가 끝났으면 승수를 반영한다.
    bool play(const Move& move);

    // 라운드가 끝났고 매치가 진행 중이면 다음 라운드를 시작한다.
    bool startNextRound();

    // 지정한 플레이어의 누적 승수를 반환한다.
    int getWins(PlayerId player) const;

    // 현재 라운드 번호를 반환한다. 매치 시작 전에는 0이다.
    int getRoundNumber() const;

    // 매치의 진행 상태 또는 최종 승자를 반환한다.
    GameResult getResult() const;

    // 현재 라운드를 읽기 전용으로 제공한다. 매치 시작 전에는 nullptr이다.
    const Round* getCurrentRound() const;
};
