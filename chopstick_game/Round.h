#pragma once

#include "Move.h"

enum class PlayerId {
    Player1,
    Player2
};

enum class GameResult {
    InProgress,
    Player1Won,
    Player2Won
};

class Round {
private:
    Player player1;
    Player player2;
    PlayerId currentTurn;
    GameResult result = GameResult::InProgress;

public:
    // 두 플레이어를 초기화하고 선공 플레이어를 지정한다.
    explicit Round(PlayerId firstPlayer = PlayerId::Player1);

    // 현재 플레이어의 행동을 실행하고, 적용에 성공하면 true를 반환한다.
    bool play(const Move& move, const RuleSet& rules);

    // 현재 차례인 플레이어를 반환한다. 종료 후에는 마지막 행동자의 값이 남는다.
    PlayerId getCurrentTurn() const;

    // 라운드가 진행 중인지, 어느 플레이어가 이겼는지 반환한다.
    GameResult getResult() const;

    // 지정한 플레이어의 상태를 읽을 수 있게 반환한다.
    const Player& getPlayer(PlayerId id) const;
};