#include "GameView.h"

#include <algorithm>
#include <string>

namespace {

    constexpr float handScale = 0.95f;
    constexpr float selectionRadius = 70.0f;
    constexpr float handCenterY = 67.0f;
    constexpr Rectangle nextRoundButton{ 80.0f, 425.0f, 164.0f, 44.0f };
    constexpr Rectangle playAgainButton{ 40.0f, 150.0f, 164.0f, 40.0f };
    constexpr Rectangle selectModeButton{ 220.0f, 150.0f, 164.0f, 40.0f };
    constexpr Rectangle eliminationButton{ 40.0f, 96.0f, 164.0f, 44.0f };
    constexpr Rectangle moduloButton{ 40.0f, 206.0f, 164.0f, 44.0f };
    constexpr int descriptionFontSize = 22;
    constexpr float textSpacing = 1.0f;
    constexpr int fontAtlasSize = 40;
    const char* const defaultDescription = reinterpret_cast<const char*>(
        u8"기본 모드에서는 공격 후 손가락 수가 5개 이상이 된 손은 0개가 된다");
    const char* const moduloDescription = reinterpret_cast<const char*>(
        u8"공격 후 손가락 수를 5로 나눈 나머지가 남는다.\n"
        u8"예를 들어 6개가 되면 1개가 남는다.");
    
    constexpr std::array<float, 4> leftWristX{ 73.5f, 68.0f, 87.0f, 75.0f };

    void drawCenteredText(Font font, const char* text, Rectangle bounds, float size, Color color) {
        const Vector2 measured = MeasureTextEx(font, text, size, textSpacing);
        DrawTextEx(font, text, { bounds.x + (bounds.width - measured.x) / 2,
            bounds.y + (bounds.height - measured.y) / 2 }, size, textSpacing, color);
    }

    void drawButton(Font font, Rectangle bounds, const char* label) {
        DrawRectangleRec(bounds, DARKBLUE);
        drawCenteredText(font, label, bounds, 20.0f, WHITE);
    }

    void loadGameFonts(const char* applicationDirectory, Font& regular, Font& bold) {
        std::string characters = std::string(defaultDescription) + moduloDescription;
        for (char ascii = ' '; ascii <= '~'; ++ascii) {
            characters += ascii;
        }
        int count = 0;
        int* codepoints = LoadCodepoints(characters.c_str(), &count);
        std::sort(codepoints, codepoints + count);
        int* end = std::unique(codepoints, codepoints + count);
        end = std::remove(codepoints, end, '\n');
        const int glyphCount = static_cast<int>(end - codepoints);
        regular = LoadFontEx(TextFormat("%sassets/fonts/Pretendard-Regular.otf", applicationDirectory),
            fontAtlasSize, codepoints, glyphCount);
        bold = LoadFontEx(TextFormat("%sassets/fonts/Pretendard-Bold.otf", applicationDirectory),
            fontAtlasSize, codepoints, glyphCount);
        UnloadCodepoints(codepoints);
        SetTextureFilter(regular.texture, TEXTURE_FILTER_BILINEAR);
        SetTextureFilter(bold.texture, TEXTURE_FILTER_BILINEAR);
    }

    // 손 이미지의 위치와 클릭 판정 영역을 함께 정한다.
    Rectangle handBounds(PlayerId player, HandSide side) {
        const float playerX = player == PlayerId::Player1 ? 80.0f : 520.0f;
        const float handOffset = side == HandSide::Left ? 0.0f : 170.0f;
        return { playerX + handOffset, 230.0f, 144.0f, 144.0f };
    }

    // 손가락 수에 따라 손 모양을 그린다.
    void drawHand(Rectangle bounds, const Hand& hand, bool selected,
        const std::array<Texture2D, 4>& textures, HandSide side, Font font) {
        const int count = hand.getFingers();

        if (count < 1 || count > 4) {
            drawCenteredText(font, "X", bounds, 40.0f, GRAY);
            return;
        }

        const Vector2 center{ bounds.x + bounds.width / 2, bounds.y + bounds.height / 2 };
        if (selected) {
            DrawCircleV(center, selectionRadius, Fade(SKYBLUE, 0.45f));
        }

        const Texture2D& texture = textures[count - 1];
        const Rectangle source{
            0.0f, 0.0f,
            static_cast<float>(texture.width), static_cast<float>(texture.height)
        };

        const float leftX = leftWristX[count - 1];
        const float wristX = side == HandSide::Left ? leftX : source.width - leftX;
        const Rectangle destination{
            center.x, center.y,
            source.width * handScale, source.height * handScale
        };
        DrawTexturePro(texture, source, destination,
            { wristX * handScale, handCenterY * handScale }, 0.0f, WHITE);
    }

    // 왼손 값 후보를 순서대로 방문한다. 오른손 값은 합을 유지하도록 계산한다.
    template <typename Visit>
    void forEachRedistribution(const Player& player, Visit visit) {
        const int currentLeft = player.getHand(HandSide::Left).getFingers();
        const int currentRight = player.getHand(HandSide::Right).getFingers();
        const int total = currentLeft + currentRight;
        int index = 0;

        for (int left = 0; left <= 4; ++left) {
            const int right = total - left;

            if (right < 0 || right > 4 || left == currentLeft) {
                continue;
            }

            const Rectangle button{
                80.0f + index * 100.0f, 425.0f, 88.0f, 40.0f
            };
            visit(button, left, right);
            ++index;
        }
    }

    // 현재 플레이어의 재분배 기회와 선택 가능한 조합을 그린다.
    void drawRedistribution(const Player& player, Font regular) {
        DrawTextEx(regular, "Redistribute (Left / Right)", { 80, 390 }, 20, textSpacing, DARKGRAY);

        forEachRedistribution(player, [regular](Rectangle button, int left, int right) {
            DrawRectangleRec(button, LIGHTGRAY);
            drawCenteredText(regular, TextFormat("%d / %d", left, right), button, 20.0f, DARKGRAY);
            });
    }

}

// Match와 Round에서 읽은 상태를 화면에 표시한다.
void GameView::render(const Match& match) const {
    if (selectingMode) {
        DrawTextEx(boldFont, "Select Mode", { 40, 32 }, 32, textSpacing, DARKGRAY);
        drawButton(boldFont, eliminationButton, "Default");
        DrawTextEx(regularFont, defaultDescription,
            { eliminationButton.x, eliminationButton.y + eliminationButton.height + 12.0f },
            descriptionFontSize, textSpacing, DARKGRAY);
        drawButton(boldFont, moduloButton, "Modulo");
        DrawTextEx(regularFont, moduloDescription,
            { moduloButton.x, moduloButton.y + moduloButton.height + 12.0f },
            descriptionFontSize, textSpacing, DARKGRAY);
        return;
    }

    const Round* round = match.getCurrentRound();
    if (!round) {
        return;
    }

    const PlayerId current = round->getCurrentTurn();
    const GameResult roundResult = round->getResult();
    const GameResult matchResult = match.getResult();
    const bool inProgress = roundResult == GameResult::InProgress;
    const int turn = current == PlayerId::Player1 ? 1 : 2;

    DrawTextEx(regularFont, TextFormat("Round %d", match.getRoundNumber()), { 40, 32 }, 32, textSpacing, DARKGRAY);
    DrawTextEx(regularFont, TextFormat("Score  %d : %d", match.getWins(PlayerId::Player1), match.getWins(PlayerId::Player2)),
        { 40, 76 }, 24, textSpacing, DARKGRAY);
    if (matchResult != GameResult::InProgress) {
        const int winner = matchResult == GameResult::Player1Won ? 1 : 2;
        DrawTextEx(boldFont, TextFormat("Player %d wins the match", winner), { 40, 112 }, 24, textSpacing, DARKBLUE);
        drawButton(boldFont, playAgainButton, "Play Again");
        drawButton(boldFont, selectModeButton, "Select Mode");
    }
    else if (!inProgress) {
        const int winner = roundResult == GameResult::Player1Won ? 1 : 2;
        DrawTextEx(boldFont, TextFormat("Player %d wins the round", winner), { 40, 112 }, 24, textSpacing, DARKBLUE);
        drawButton(boldFont, nextRoundButton, "Next Round");
    }
    else {
        DrawTextEx(regularFont, TextFormat("Player %d's turn", turn), { 40, 112 }, 24, textSpacing, DARKBLUE);
    }

    for (const PlayerId id : {PlayerId::Player1, PlayerId::Player2}) {
        const Player& player = round->getPlayer(id);
        const Rectangle leftBounds = handBounds(id, HandSide::Left);
        const Color nameColor = inProgress && id == current ? DARKBLUE : DARKGRAY;
        DrawTextEx(boldFont, id == PlayerId::Player1 ? "Player 1" : "Player 2",
            { leftBounds.x, 195 }, 26, textSpacing, nameColor);

        for (const HandSide side : {HandSide::Left, HandSide::Right}) {
            const bool selected = inProgress && id == current && selectedHand == side;
            const auto& textures = (side == HandSide::Left) ? leftHandTextures : rightHandTextures;

            drawHand(handBounds(id, side), player.getHand(side), selected, textures, side, regularFont);
        }
    }

    if (inProgress) {
        drawRedistribution(round->getPlayer(current), regularFont);
    }
}

// 라운드 상태에 맞게 다음 라운드 또는 손 입력을 처리한다.
void GameView::handleInput(Match& match) {
    if (!IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        return;
    }

    const Vector2 mouse = GetMousePosition();
    if (selectingMode) {
        const bool elimination = CheckCollisionPointRec(mouse, eliminationButton);
        if (elimination || CheckCollisionPointRec(mouse, moduloButton)) {
            match.start(elimination ? GameMode::Elimination : GameMode::Modulo);
            selectedHand.reset();
            selectingMode = false;
        }
        return;
    }

    if (match.getResult() != GameResult::InProgress) {
        if (CheckCollisionPointRec(mouse, playAgainButton)) {
            match.start(match.getMode());
            selectedHand.reset();
        }
        else if (CheckCollisionPointRec(mouse, selectModeButton)) {
            selectingMode = true;
        }
        return;
    }

    const Round* round = match.getCurrentRound();
    if (!round) {
        return;
    }

    if (round->getResult() != GameResult::InProgress) {
        if (CheckCollisionPointRec(mouse, nextRoundButton) && match.startNextRound()) {
            selectedHand.reset();
        }
        return;
    }

    const PlayerId current = round->getCurrentTurn();
    const PlayerId opponent = (current == PlayerId::Player1) ? PlayerId::Player2 : PlayerId::Player1;
    const Player& currentPlayer = round->getPlayer(current);


    bool clickedRedistribution = false;

    forEachRedistribution(
        currentPlayer,
        [&](Rectangle button, int left, int right) {
            if (!CheckCollisionPointRec(mouse, button)) {
                return;
            }

            clickedRedistribution = true;
            const RedistributeMove move(left, right);
            if (match.play(move)) {
                selectedHand.reset();
            }
        });

    if (clickedRedistribution) {
        return;
    }


    for (const HandSide side : {HandSide::Left, HandSide::Right}) {
        if (CheckCollisionPointRec(mouse, handBounds(current, side))
            && round->getPlayer(current).getHand(side).isActive()) {
            selectedHand = side;
            return;
        }

        if (selectedHand && CheckCollisionPointRec(mouse, handBounds(opponent, side))) {
            const AttackMove attack(*selectedHand, side);

            // 공격에 성공하면 다음 플레이어가 손을 새로 선택한다.
            if (match.play(attack)) {
                selectedHand.reset();
            }
            return;
        }
    }
}

void GameView::loadAssets() {
    const char* applicationDirectory = GetApplicationDirectory();
    loadGameFonts(applicationDirectory, regularFont, boldFont);
    for (int index = 0; index < 4; ++index) {
        leftHandTextures[index] =
            LoadTexture(TextFormat("%sassets/hands/hand_left_%d.png", applicationDirectory, index + 1));
        rightHandTextures[index] =
            LoadTexture(TextFormat("%sassets/hands/hand_right_%d.png", applicationDirectory, index + 1));
    }
}

void GameView::unloadAssets() {
    UnloadFont(regularFont);
    UnloadFont(boldFont);
    for (const Texture2D& texture : leftHandTextures) {
        if (texture.id != 0) {
            UnloadTexture(texture);
        }
    }

    for (const Texture2D& texture : rightHandTextures) {
        if (texture.id != 0) {
            UnloadTexture(texture);
        }
    }
}
