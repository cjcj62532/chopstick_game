#pragma once

#include <optional>
#include <array>
#include <raylib.h>

#include "Match.h"

class GameView {
private:
    std::optional<HandSide> selectedHand;
    bool selectingMode = true;
    Font regularFont{};
    Font boldFont{};
    std::array<Texture2D, 4> leftHandTextures{};
    std::array<Texture2D, 4> rightHandTextures{};

public:
    // 손 카드, 재분배, 다음 라운드 클릭을 처리한다.
    void handleInput(Match& match);

    // 점수, 차례, 손 상태와 라운드 종료 화면을 그린다.
    void render(const Match& match) const;
    void loadAssets();
    void unloadAssets();
};
