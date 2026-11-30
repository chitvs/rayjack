#include "ui.h"

#include <string>
#include <vector>

#include "raylib.h"

// Look
const Color feltDark   = {8, 52, 30, 255};
const Color feltLight  = {22, 105, 58, 255};
const Color gold       = {212, 175, 55, 255};
const Color goldLight  = {240, 210, 110, 255};
const Color cream      = {250, 245, 230, 255};
const Color cardEdge   = {170, 160, 140, 255};
const Color cardRed    = {178, 28, 38, 255};
const Color cardBlack  = {25, 25, 30, 255};
const Color backRed    = {128, 18, 30, 255};
const Color backLight  = {160, 42, 54, 255};
const Color buttonText = {45, 28, 10, 255};

const float cardW = 100.0f;
const float cardH = 140.0f;
const float cardRound = 0.12f;

const float dealerY = 105.0f;
const float playerY = 420.0f;

// Assets: assets/ next to the executable, or ../share/rayjack/ once installed
std::string assetPath(const std::string& name) {
    std::string dir = GetApplicationDirectory();
    std::string local = dir + "assets/" + name;
    if (FileExists(local.c_str())) {
        return local;
    }
    return dir + "../share/rayjack/" + name;
}

// Fonts
Font uiFont;
Font cardFont;

void initUi() {
    std::string icon = assetPath("icon.png");
    if (FileExists(icon.c_str())) {
        Image image = LoadImage(icon.c_str());
        SetWindowIcon(image);
        UnloadImage(image);
    }

    uiFont = GetFontDefault();
    cardFont = GetFontDefault();
    std::string font = assetPath("card.ttf");
    if (FileExists(font.c_str())) {
        cardFont = LoadFontEx(font.c_str(), 96, nullptr, 0);
    }
}

void closeUi() {
    if (cardFont.texture.id != uiFont.texture.id) {
        UnloadFont(cardFont);
    }
}

// Text helpers
Vector2 measureText(Font font, const std::string& text, float size) {
    return MeasureTextEx(font, text.c_str(), size, size / 10.0f);
}

// x is the center of the text, y is the top
void drawTextCentered(Font font, const std::string& text, float x, float y, float size, Color color) {
    Vector2 m = measureText(font, text, size);
    DrawTextEx(font, text.c_str(), Vector2{x - m.x / 2.0f, y}, size, size / 10.0f, color);
}

// Suits drawn with shapes
void fillTriangle(Vector2 a, Vector2 b, Vector2 c, Color color) {
    DrawTriangle(a, b, c, color);
    DrawTriangle(a, c, b, color);
}

// (cx, cy) is the center, size is the total height
void drawSuit(Suit suit, float cx, float cy, float size, Color color) {
    float s = size;

    switch (suit) {
        case Suit::Hearts:
            DrawCircleV(Vector2{cx - s * 0.24f, cy - s * 0.12f}, s * 0.27f, color);
            DrawCircleV(Vector2{cx + s * 0.24f, cy - s * 0.12f}, s * 0.27f, color);
            fillTriangle(Vector2{cx - s * 0.50f, cy - s * 0.02f},
                         Vector2{cx, cy + s * 0.50f},
                         Vector2{cx + s * 0.50f, cy - s * 0.02f}, color);
            break;

        case Suit::Diamonds:
            fillTriangle(Vector2{cx, cy - s * 0.50f},
                         Vector2{cx - s * 0.36f, cy},
                         Vector2{cx, cy + s * 0.50f}, color);
            fillTriangle(Vector2{cx, cy - s * 0.50f},
                         Vector2{cx, cy + s * 0.50f},
                         Vector2{cx + s * 0.36f, cy}, color);
            break;

        case Suit::Spades:
            DrawCircleV(Vector2{cx - s * 0.24f, cy + s * 0.08f}, s * 0.27f, color);
            DrawCircleV(Vector2{cx + s * 0.24f, cy + s * 0.08f}, s * 0.27f, color);
            fillTriangle(Vector2{cx, cy - s * 0.50f},
                         Vector2{cx - s * 0.50f, cy + s * 0.06f},
                         Vector2{cx + s * 0.50f, cy + s * 0.06f}, color);
            fillTriangle(Vector2{cx, cy},
                         Vector2{cx - s * 0.15f, cy + s * 0.50f},
                         Vector2{cx + s * 0.15f, cy + s * 0.50f}, color);
            break;

        case Suit::Clubs:
            DrawCircleV(Vector2{cx, cy - s * 0.22f}, s * 0.21f, color);
            DrawCircleV(Vector2{cx - s * 0.23f, cy + s * 0.08f}, s * 0.21f, color);
            DrawCircleV(Vector2{cx + s * 0.23f, cy + s * 0.08f}, s * 0.21f, color);
            DrawCircleV(Vector2{cx, cy}, s * 0.12f, color);
            fillTriangle(Vector2{cx, cy},
                         Vector2{cx - s * 0.15f, cy + s * 0.50f},
                         Vector2{cx + s * 0.15f, cy + s * 0.50f}, color);
            break;
    }
}

// Cards
void drawCardBase(float x, float y) {
    DrawRectangleRounded(Rectangle{x + 4, y + 5, cardW, cardH}, cardRound, 8, Fade(BLACK, 0.35f));
    DrawRectangleRounded(Rectangle{x, y, cardW, cardH}, cardRound, 8, cardEdge);
    DrawRectangleRounded(Rectangle{x + 2, y + 2, cardW - 4, cardH - 4}, cardRound, 8, cream);
}

void drawCardFace(const Card& card, float x, float y) {
    drawCardBase(x, y);

    Suit suit = card.getSuit();
    Rank rank = card.getRank();
    Color color = (suit == Suit::Hearts || suit == Suit::Diamonds) ? cardRed : cardBlack;
    std::string r = rankToString(rank);

    // corners, small enough for "10"
    const float cornerSize = 16.0f;
    drawTextCentered(cardFont, r, x + 20, y + 20 - cornerSize / 2, cornerSize, color);
    drawSuit(suit, x + 20, y + 46, 16, color);
    drawTextCentered(cardFont, r, x + cardW - 20, y + cardH - 20 - cornerSize / 2, cornerSize, color);
    drawSuit(suit, x + cardW - 20, y + cardH - 44, 16, color);

    // center
    float cx = x + cardW / 2.0f;
    float cy = y + cardH / 2.0f;
    if (rank == Rank::Jack || rank == Rank::Queen || rank == Rank::King) {
        drawTextCentered(cardFont, r, cx, cy - 28, 36, color);
        drawSuit(suit, cx, cy + 24, 26, color);
    } else if (rank == Rank::Ace) {
        drawSuit(suit, cx, cy, 56, color);
    } else {
        drawSuit(suit, cx, cy, 40, color);
    }
}

void drawCardBack(float x, float y) {
    drawCardBase(x, y);

    DrawRectangleRounded(Rectangle{x + 7, y + 7, cardW - 14, cardH - 14}, 0.08f, 8, backRed);

    // small diamond pattern
    for (float py = y + 18; py < y + cardH - 12; py += 13) {
        for (float px = x + 18; px < x + cardW - 12; px += 13) {
            drawSuit(Suit::Diamonds, px, py, 8, backLight);
        }
    }

    DrawRectangleLinesEx(Rectangle{x + 11, y + 11, cardW - 22, cardH - 22}, 1.5f, gold);
}

// draws a hand centered on the screen
void drawHand(const Hand& hand, float y, bool hideSecond) {
    const std::vector<Card>& cards = hand.getCards();
    int n = static_cast<int>(cards.size());
    if (n == 0) {
        return;
    }

    // cards overlap when there are too many
    const float maxWidth = 760.0f;
    float step = cardW + 16.0f;
    if (n > 1 && cardW + step * (n - 1) > maxWidth) {
        step = (maxWidth - cardW) / (n - 1);
    }

    float total = cardW + step * (n - 1);
    float x0 = screenWidth / 2.0f - total / 2.0f;

    for (int i = 0; i < n; i++) {
        float x = x0 + step * i;
        if (hideSecond && i == 1) {
            drawCardBack(x, y);
        } else {
            drawCardFace(cards[i], x, y);
        }
    }
}

// Buttons
struct Button {
    Rectangle rect;
    const char* label;
    Action action;
};

const Button buttons[] = {
    {Rectangle{screenWidth / 2.0f - 230, 625, 140, 50}, "DEAL",  Action::deal},
    {Rectangle{screenWidth / 2.0f - 70,  625, 140, 50}, "HIT",   Action::hit},
    {Rectangle{screenWidth / 2.0f + 90,  625, 140, 50}, "STAND", Action::stand},
};

bool isEnabled(const Game& game, Action action) {
    State state = game.getState();
    if (action == Action::deal) {
        return state == State::ready || state == State::finished;
    }
    return state == State::playerTurn;
}

void drawButton(const Button& b, bool enabled) {
    bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), b.rect);
    Color fill = !enabled ? Fade(gold, 0.25f) : (hover ? goldLight : gold);
    Color text = enabled ? buttonText : Fade(buttonText, 0.5f);

    DrawRectangleRounded(Rectangle{b.rect.x + 3, b.rect.y + 4, b.rect.width, b.rect.height},
                         0.3f, 8, Fade(BLACK, enabled ? 0.35f : 0.1f));
    DrawRectangleRounded(b.rect, 0.3f, 8, fill);
    drawTextCentered(uiFont, b.label, b.rect.x + b.rect.width / 2.0f,
                     b.rect.y + (b.rect.height - 24) / 2.0f, 24, text);
}

// Input
Action getAction(const Game& game) {
    // keyboard
    if (IsKeyPressed(KEY_H) && isEnabled(game, Action::hit)) {
        return Action::hit;
    }
    if (IsKeyPressed(KEY_S) && isEnabled(game, Action::stand)) {
        return Action::stand;
    }
    if ((IsKeyPressed(KEY_D) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE))
        && isEnabled(game, Action::deal)) {
        return Action::deal;
    }

    // mouse
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        for (const Button& b : buttons) {
            if (isEnabled(game, b.action) && CheckCollisionPointRec(mouse, b.rect)) {
                return b.action;
            }
        }
    }

    return Action::none;
}

// Table
std::string outcomeMessage(Outcome outcome) {
    switch (outcome) {
        case Outcome::playerBlackjack: return "BLACKJACK! YOU WIN";
        case Outcome::playerWin:       return "YOU WIN";
        case Outcome::dealerWin:       return "DEALER WINS";
        case Outcome::playerBust:      return "BUST - YOU LOSE";
        case Outcome::dealerBust:      return "DEALER BUSTS - YOU WIN";
        case Outcome::push:            return "PUSH";
        case Outcome::none:            return "";
    }
    return "";
}

// showRules false when a banner covers the middle of the table
void drawFelt(bool showRules) {
    ClearBackground(feltDark);
    DrawCircleGradient(screenWidth / 2, screenHeight / 2 - 40, 640.0f, feltLight, feltDark);

    // the gold arc and the rules printed on the table
    Vector2 arcCenter = {screenWidth / 2.0f, -260.0f};
    DrawRing(arcCenter, 560.0f, 563.0f, 0.0f, 180.0f, 128, gold);
    DrawRing(arcCenter, 571.0f, 572.0f, 0.0f, 180.0f, 128, Fade(gold, 0.6f));

    if (showRules) {
        drawTextCentered(uiFont, "BLACKJACK PAYS 3 TO 2", screenWidth / 2.0f, 322, 26, gold);
        drawTextCentered(uiFont, "DEALER MUST STAND ON 17", screenWidth / 2.0f, 356, 18, Fade(gold, 0.8f));
    }
}

// the shoe in the top right corner
void drawShoe() {
    for (int i = 0; i < 3; i++) {
        drawCardBack(892.0f - i * 3, 22.0f + i * 3);
    }
}

void drawBanner(const std::string& text) {
    float size = 36.0f;
    Vector2 m = measureText(uiFont, text, size);
    float w = m.x + 60;
    float h = m.y + 28;
    Rectangle r = {screenWidth / 2.0f - w / 2.0f, 300, w, h};

    DrawRectangleRounded(Rectangle{r.x - 2, r.y - 2, r.width + 4, r.height + 4}, 0.3f, 8, gold);
    DrawRectangleRounded(r, 0.3f, 8, Color{12, 30, 20, 240});
    drawTextCentered(uiFont, text, screenWidth / 2.0f, r.y + 14, size, goldLight);
}

void drawTable(const Game& game) {
    State state = game.getState();
    const Hand& player = game.getPlayer();
    const Hand& dealer = game.getDealer();

    bool banner = (state == State::ready || state == State::finished);
    drawFelt(!banner);
    drawShoe();

    // dealer
    bool hide = (state == State::playerTurn);
    if (!dealer.getCards().empty()) {
        std::string label = hide ? "DEALER" : "DEALER   " + std::to_string(dealer.value());
        drawTextCentered(uiFont, label, screenWidth / 2.0f, dealerY - 34, 22, cream);
    }
    drawHand(dealer, dealerY, hide);

    // player
    drawHand(player, playerY, false);
    if (!player.getCards().empty()) {
        std::string label = "YOU   " + std::to_string(player.value());
        drawTextCentered(uiFont, label, screenWidth / 2.0f, playerY + cardH + 14, 22, cream);
    }

    // messages
    if (state == State::ready) {
        drawBanner("PRESS DEAL TO START");
    } else if (state == State::finished) {
        drawBanner(outcomeMessage(game.getOutcome()));
    }

    // buttons and keys
    for (const Button& b : buttons) {
        drawButton(b, isEnabled(game, b.action));
    }
    drawTextCentered(uiFont, "D  DEAL      H  HIT      S  STAND      Q  QUIT",
                     screenWidth / 2.0f, 690, 15, Fade(cream, 0.6f));
}
