#include <iostream>
#include <sstream>
#include <string>

#include "Match.h"
#include "Player.h"

// 플레이어 번호를 화면 표시용 숫자로 바꾼다.
int playerNumber(PlayerId id) {
    return id == PlayerId::Player1 ? 1 : 2;
}

// 플레이어의 양손과 이번 라운드의 재분배 사용 여부를 출력한다.
void printHands(const Round& round, PlayerId id) {
    const Player& player = round.getPlayer(id);

    std::cout << "P" << playerNumber(id)
        << "  L: " << player.getHand(HandSide::Left).getFingers()
        << "  R: " << player.getHand(HandSide::Right).getFingers()
        << "  | Redistribute: "
        << (player.hasUsedRedistribution() ? "Used" : "Unused")
        << '\n';
}

// 입력을 행동 객체로 바꿔 Match에 전달한다.
bool playCommand(Match& match, const std::string& line) {
    std::istringstream input(line);
    char command = '\0';

    if (!(input >> command)) {
        return false;
    }

    if (command == 'a') {
        char source = '\0';
        char target = '\0';

        if (!(input >> source >> target)
            || (source != 'l' && source != 'r')
            || (target != 'l' && target != 'r')
            || !(input >> std::ws).eof()) {
            return false;
        }

        const AttackMove attack(
            source == 'l' ? HandSide::Left : HandSide::Right,
            target == 'l' ? HandSide::Left : HandSide::Right
        );
        return match.play(attack);
    }

    if (command == 'r') {
        int left = 0;
        int right = 0;

        if (!(input >> left >> right) || !(input >> std::ws).eof()) {
            return false;
        }

        const RedistributeMove split(left, right);
        return match.play(split);
    }

    return false;
}

// 매치가 끝날 때까지 상태를 보여주고 플레이어 입력을 처리한다.
void playMatch(Match& match) {
    std::string line;

    while (true) {
        const Round& round = *match.getCurrentRound();

        std::cout << "\nRound " << match.getRoundNumber()
            << " | Score "
            << match.getWins(PlayerId::Player1) << ':'
            << match.getWins(PlayerId::Player2) << '\n';
        printHands(round, PlayerId::Player1);
        printHands(round, PlayerId::Player2);

        if (round.getResult() != GameResult::InProgress) {
            const int winner =
                round.getResult() == GameResult::Player1Won ? 1 : 2;
            std::cout << "Player " << winner << " wins the round.\n";

            if (match.getResult() != GameResult::InProgress) {
                std::cout << "Player " << winner << " wins the match!\n";
                return;
            }

            // n을 입력할 때만 다음 라운드를 시작한다.
            do {
                std::cout << "Next round [n] / Quit [q]: ";
                if (!std::getline(std::cin, line) || line == "q") {
                    return;
                }
            } while (line != "n");

            match.startNextRound();
            continue;
        }

        std::cout << "Player " << playerNumber(round.getCurrentTurn())
            << "'s turn\n"
            << "Attack [a l r] / Redistribute [r 2 2] / Quit [q]: ";

        if (!std::getline(std::cin, line) || line == "q") {
            return;
        }

        if (!playCommand(match, line)) {
            std::cout << "Invalid move. Try again.\n";
        }
    }
}

// 모드를 선택하면 새 매치를 시작한다. 매치가 끝나면 메뉴로 돌아간다.
int main() {
    std::string line;

    while (true) {
        std::cout << "\nChopstick Game\n"
            << "1. Default\n"
            << "2. Modulo\n"
            << "q. Quit\n"
            << "Select mode: ";

        if (!std::getline(std::cin, line) || line == "q") {
            return 0;
        }

        if (line != "1" && line != "2") {
            std::cout << "Choose 1 or 2.\n";
            continue;
        }

        Match match;
        match.start(line == "1" ? GameMode::Elimination : GameMode::Modulo);
        playMatch(match);
    }
}