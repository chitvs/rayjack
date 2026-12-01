#include "ui.h"

#include <algorithm>
#include <string>
#include <vector>

#include "raylib.h"
#include "rlgl.h"

#include "faces.h"
#include "sound.h"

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

    initSound();

    uiFont = GetFontDefault();
    cardFont = GetFontDefault();
    std::string font = assetPath("card.ttf");
    if (FileExists(font.c_str())) {
        cardFont = LoadFontEx(font.c_str(), 96, nullptr, 0);
    }
}

void closeUi() {
    closeSound();
    if (cardFont.texture.id != uiFont.texture.id) {
        UnloadFont(cardFont);
    }
}

// Text helpers
Vector2 measureText(Font font, const std::string& text, float size) {
    return MeasureTextEx(font, text.c_str(), size, size / 10.0f);
}

// x is the left of the text, y is the top
void drawText(Font font, const std::string& text, float x, float y, float size, Color color) {
    DrawTextEx(font, text.c_str(), Vector2{x, y}, size, size / 10.0f, color);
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
    bool red = (suit == Suit::Hearts || suit == Suit::Diamonds);
    Color color = red ? cardRed : cardBlack;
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
        drawFace(rank, red, cx, cy, 3);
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

// Animations: every card slides in from the shoe, the hidden card turns over
const float slideTime = 0.25f;  // seconds for a card to reach its place
const float dealGap = 0.15f;    // pause between cards dealt together
const float flipTime = 0.3f;    // seconds to turn the hidden card
const Vector2 shoePos = {892, 22};

int seenRound = -1;
std::size_t seenHands = 1;
std::vector<double> dealerTimes;             // when each dealer card left the shoe
std::vector<std::vector<double>> handTimes;  // the same, for each player hand
std::vector<double> soundTimes;              // card sounds still to play
double lastDeal = 0;
double holeFlip = -1;                        // when the hidden card turns, -1 if not yet
bool flipHeard = false;
bool resultShown = false;

// when the next card leaves the shoe
double nextDeal() {
    double t = std::max(GetTime(), lastDeal + dealGap);
    lastDeal = t;
    soundTimes.push_back(t);
    return t;
}

// notices the new cards and gives each one its start time
void trackCards(const Game& game) {
    double t = GetTime();
    const std::vector<Hand>& hands = game.getHands();
    std::size_t dealerCards = game.getDealer().getCards().size();

    // a new round: forget the old cards
    if (game.getRound() != seenRound) {
        seenRound = game.getRound();
        dealerTimes.clear();
        handTimes.clear();
        seenHands = 1;
        holeFlip = -1;
        flipHeard = false;
        resultShown = false;
    }

    // a split: the second card moves to the new hand, already on the table
    if (hands.size() != seenHands) {
        seenHands = hands.size();
        handTimes.resize(1);
        if (!handTimes[0].empty()) {
            handTimes[0].resize(1);
        }
        handTimes.push_back({t - slideTime});
    }
    handTimes.resize(hands.size());

    // new cards in dealing order: player, dealer, player, dealer...
    std::size_t most = dealerCards;
    for (const Hand& h : hands) {
        most = std::max(most, h.getCards().size());
    }
    for (std::size_t k = 0; k < most; k++) {
        for (std::size_t i = 0; i < hands.size(); i++) {
            if (k < hands[i].getCards().size() && k >= handTimes[i].size()) {
                handTimes[i].push_back(nextDeal());
            }
        }
        if (k < dealerCards && k >= dealerTimes.size()) {
            dealerTimes.push_back(nextDeal());
        }
    }

    // the hidden card turns when the player's turn is over, once it is on the table
    if (dealerTimes.size() > 1 && game.getState() != State::playerTurn && holeFlip < 0) {
        holeFlip = std::max(t, dealerTimes[1] + slideTime);
    }

    // sounds
    bool cardHeard = false;
    for (std::size_t i = 0; i < soundTimes.size();) {
        if (soundTimes[i] <= t) {
            cardHeard = true;
            soundTimes.erase(soundTimes.begin() + i);
        } else {
            i++;
        }
    }
    if (holeFlip >= 0 && t >= holeFlip && !flipHeard) {
        cardHeard = true;
        flipHeard = true;
    }
    if (cardHeard) {
        playCard();
    }
}

// the value of the cards that already left the shoe
int visibleValue(const Hand& hand, const std::vector<double>& times) {
    Hand visible;
    double t = GetTime();
    const std::vector<Card>& cards = hand.getCards();
    for (std::size_t i = 0; i < cards.size() && i < times.size(); i++) {
        if (times[i] + slideTime <= t) {
            visible.add(cards[i]);
        }
    }
    return visible.value();
}

// true while some card is still moving
bool animating() {
    double t = GetTime();
    for (double start : dealerTimes) {
        if (t < start + slideTime) {
            return true;
        }
    }
    for (const std::vector<double>& times : handTimes) {
        for (double start : times) {
            if (t < start + slideTime) {
                return true;
            }
        }
    }
    return holeFlip >= 0 && t < holeFlip + flipTime;
}

// where a card is now; false if it has not left the shoe yet
bool cardPosition(double start, Vector2 target, Vector2& pos) {
    double age = GetTime() - start;
    if (age < 0) {
        return false;
    }
    float p = static_cast<float>(std::min(1.0, age / slideTime));
    float e = 1 - (1 - p) * (1 - p) * (1 - p);  // fast start, soft landing
    pos = Vector2{shoePos.x + (target.x - shoePos.x) * e, shoePos.y + (target.y - shoePos.y) * e};
    return true;
}

// a card squeezed horizontally around its center, for the flip
void drawCardSqueezed(const Card& card, bool faceUp, float x, float y, float scaleX) {
    float cx = x + cardW / 2;
    rlPushMatrix();
    rlTranslatef(cx, 0, 0);
    rlScalef(scaleX, 1, 1);
    rlTranslatef(-cx, 0, 0);
    if (faceUp) {
        drawCardFace(card, x, y);
    } else {
        drawCardBack(x, y);
    }
    rlPopMatrix();
}

// the dealer's second card: face down, turning, or face up
void drawHoleCard(const Card& card, float x, float y) {
    double t = GetTime();
    if (holeFlip < 0 || t < holeFlip) {
        drawCardBack(x, y);
    } else if (t < holeFlip + flipTime) {
        float f = static_cast<float>((t - holeFlip) / flipTime);
        if (f < 0.5f) {
            drawCardSqueezed(card, false, x, y, 1 - 2 * f);
        } else {
            drawCardSqueezed(card, true, x, y, 2 * f - 1);
        }
    } else {
        drawCardFace(card, x, y);
    }
}

// draws a hand centered on centerX, every card where its animation is
void drawHand(const Hand& hand, const std::vector<double>& times, float centerX, float y,
              float maxWidth, bool dealer) {
    const std::vector<Card>& cards = hand.getCards();
    int n = static_cast<int>(cards.size());
    if (n == 0) {
        return;
    }

    // cards overlap when there are too many
    float step = cardW + 16.0f;
    if (n > 1 && cardW + step * (n - 1) > maxWidth) {
        step = (maxWidth - cardW) / (n - 1);
    }

    float total = cardW + step * (n - 1);
    float x0 = centerX - total / 2.0f;

    for (int i = 0; i < n && i < static_cast<int>(times.size()); i++) {
        Vector2 pos;
        if (!cardPosition(times[i], Vector2{x0 + step * i, y}, pos)) {
            continue;
        }
        if (dealer && i == 1) {
            drawHoleCard(cards[i], pos.x, pos.y);
        } else {
            drawCardFace(cards[i], pos.x, pos.y);
        }
    }
}

// Chips: the classic casino colors, one for each value
struct ChipType {
    int value;
    Color color;
    Color stripes;
};

const ChipType chipTypes[] = {
    {1000, {230, 190, 40, 255},  {110, 60, 20, 255}},   // yellow
    {500,  {120, 50, 140, 255},  {250, 245, 230, 255}}, // purple
    {100,  {30, 30, 35, 255},    {250, 245, 230, 255}}, // black
    {25,   {30, 120, 60, 255},   {250, 245, 230, 255}}, // green
    {5,    {178, 28, 38, 255},   {250, 245, 230, 255}}, // red
    {1,    {235, 235, 235, 255}, {40, 70, 150, 255}},   // white
};

// one chip seen from above, with its value in the middle
void drawChip(float x, float y, const ChipType& type) {
    Vector2 c = {x, y};
    DrawCircleV(Vector2{x, y + 1.5f}, 24.5f, Fade(BLACK, 0.5f));
    DrawCircleV(c, 24, type.color);
    for (int k = 0; k < 8; k++) {
        float a = k * 45.0f;
        DrawRing(c, 17, 24, a, a + 20, 4, type.stripes);
    }
    DrawCircleV(c, 15, cream);
    drawTextCentered(uiFont, std::to_string(type.value), x, y - 5, 10, cardBlack);
}

// the fewest chips that make the amount, stacked, with the amount under them
void drawChipStack(float x, float y, int amount) {
    std::vector<const ChipType*> stack;
    int left = amount;
    for (const ChipType& type : chipTypes) {
        while (left >= type.value && stack.size() < 12) {
            stack.push_back(&type);
            left -= type.value;
        }
    }

    // the biggest chip on top, where its value can be read
    DrawCircleV(Vector2{x + 2, y + 3}, 24, Fade(BLACK, 0.35f));
    for (std::size_t k = 0; k < stack.size(); k++) {
        drawChip(x, y - k * 5.0f, *stack[stack.size() - 1 - k]);
    }
    drawTextCentered(uiFont, std::to_string(amount), x, y + 32, 16, cream);
}

// Buttons
struct Button {
    Rectangle rect;
    const char* label;
    Action action;
};

// the bottom bar: money on the left, actions in the middle, info on the right
const Button buttons[] = {
    {Rectangle{256, 632, 96, 40}, "DEAL",   Action::deal},
    {Rectangle{360, 632, 96, 40}, "HIT",    Action::hit},
    {Rectangle{464, 632, 96, 40}, "STAND",  Action::stand},
    {Rectangle{568, 632, 96, 40}, "DOUBLE", Action::doubleDown},
    {Rectangle{672, 632, 96, 40}, "SPLIT",  Action::split},
    {Rectangle{100, 656, 28, 28}, "-",      Action::betDown},
    {Rectangle{190, 656, 28, 28}, "+",      Action::betUp},
};

const Vector2 infoCenter = {980, 652};
const float infoRadius = 20;

bool isEnabled(const Game& game, Action action) {
    switch (action) {
        case Action::deal:
        case Action::betDown:
        case Action::betUp:      return game.canDeal();
        case Action::hit:
        case Action::stand:      return game.getState() == State::playerTurn;
        case Action::doubleDown: return game.canDouble();
        case Action::split:      return game.canSplit();
        case Action::none:       return false;
    }
    return false;
}

void drawButton(const Button& b, bool enabled) {
    bool hover = enabled && CheckCollisionPointRec(GetMousePosition(), b.rect);
    Color fill = !enabled ? Fade(gold, 0.25f) : (hover ? goldLight : gold);
    Color text = enabled ? buttonText : Fade(buttonText, 0.5f);

    DrawRectangleRounded(Rectangle{b.rect.x + 3, b.rect.y + 4, b.rect.width, b.rect.height},
                         0.3f, 8, Fade(BLACK, enabled ? 0.35f : 0.1f));
    DrawRectangleRounded(b.rect, 0.3f, 8, fill);
    float size = b.rect.height / 2;
    drawTextCentered(uiFont, b.label, b.rect.x + b.rect.width / 2.0f,
                     b.rect.y + (b.rect.height - size) / 2.0f, size, text);
}

// the round "i" button
void drawInfoButton() {
    bool hover = CheckCollisionPointCircle(GetMousePosition(), infoCenter, infoRadius);
    DrawCircleV(Vector2{infoCenter.x + 2, infoCenter.y + 3}, infoRadius, Fade(BLACK, 0.35f));
    DrawCircleV(infoCenter, infoRadius, hover ? goldLight : gold);
    drawTextCentered(uiFont, "i", infoCenter.x, infoCenter.y - 10, 20, buttonText);
}

// Input
bool helpOpen = false;

bool pressed(int key) {
    return IsKeyPressed(key) || IsKeyPressedRepeat(key);
}

Action getAction(const Game& game) {
    // rules panel: while it is open the game waits
    bool infoClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    && CheckCollisionPointCircle(GetMousePosition(), infoCenter, infoRadius);
    if (IsKeyPressed(KEY_I) || infoClicked) {
        helpOpen = !helpOpen;
    }
    if (helpOpen) {
        return Action::none;
    }

    // keyboard
    Action wanted = Action::none;
    if (IsKeyPressed(KEY_D) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
        wanted = Action::deal;
    } else if (IsKeyPressed(KEY_H)) {
        wanted = Action::hit;
    } else if (IsKeyPressed(KEY_S)) {
        wanted = Action::stand;
    } else if (IsKeyPressed(KEY_X)) {
        wanted = Action::doubleDown;
    } else if (IsKeyPressed(KEY_P)) {
        wanted = Action::split;
    } else if (pressed(KEY_DOWN)) {
        wanted = Action::betDown;
    } else if (pressed(KEY_UP)) {
        wanted = Action::betUp;
    }

    // mouse
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        for (const Button& b : buttons) {
            if (CheckCollisionPointRec(mouse, b.rect)) {
                wanted = b.action;
            }
        }
    }

    if (!isEnabled(game, wanted)) {
        return Action::none;
    }
    if (wanted == Action::betDown || wanted == Action::betUp
        || wanted == Action::doubleDown || wanted == Action::split) {
        playChip();
    }
    return wanted;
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

// short version, under each hand after a split
std::string outcomeTag(Outcome outcome) {
    switch (outcome) {
        case Outcome::playerBlackjack:
        case Outcome::playerWin:
        case Outcome::dealerBust:      return "WIN";
        case Outcome::dealerWin:       return "LOSE";
        case Outcome::playerBust:      return "BUST";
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

// balance and bet in the bottom left corner
void drawMoney(const Game& game) {
    drawText(uiFont, "BALANCE", 24, 629, 14, cream);
    drawText(uiFont, std::to_string(game.getBalance()), 100, 624, 24, goldLight);

    // the bet between its - and + buttons
    drawText(uiFont, "BET", 24, 665, 14, cream);
    drawTextCentered(uiFont, std::to_string(game.getBet()), 159, 661, 22, goldLight);
}

void drawBanner(const std::string& text, const std::string& subtext) {
    float size = 36.0f;
    Vector2 m = measureText(uiFont, text, size);
    float w = m.x + 60;
    float h = m.y + 28 + (subtext.empty() ? 0 : 30);
    Rectangle r = {screenWidth / 2.0f - w / 2.0f, 300, w, h};

    DrawRectangleRounded(Rectangle{r.x - 2, r.y - 2, r.width + 4, r.height + 4}, 0.3f, 8, gold);
    DrawRectangleRounded(r, 0.3f, 8, Color{12, 30, 20, 240});
    drawTextCentered(uiFont, text, screenWidth / 2.0f, r.y + 14, size, goldLight);
    if (!subtext.empty()) {
        drawTextCentered(uiFont, subtext, screenWidth / 2.0f, r.y + 58, 18, gold);
    }
}

// signed amount, like +15 or -10
std::string signedAmount(int amount) {
    return (amount > 0 ? "+" : "") + std::to_string(amount);
}

void drawHelp() {
    const char* rules[] = {
        "GET CLOSER TO 21 THAN THE DEALER WITHOUT GOING OVER",
        "",
        "2 TO 10 ARE WORTH THEIR NUMBER, J Q K ARE WORTH 10",
        "AN ACE IS WORTH 1 OR 11",
        "",
        "HIT TAKES ANOTHER CARD, STAND KEEPS YOUR HAND",
        "OVER 21 YOU BUST AND LOSE",
        "DOUBLE: TWICE THE BET AND EXACTLY ONE MORE CARD",
        "SPLIT: A PAIR BECOMES TWO HANDS, ONE BET EACH",
        "",
        "THE DEALER DRAWS UNTIL 17 OR MORE",
        "THE SAME TOTAL IS A PUSH: YOU GET YOUR BET BACK",
        "A WIN PAYS 1 TO 1, A BLACKJACK PAYS 3 TO 2",
    };
    const char* keys[] = {
        "D DEAL    H HIT    S STAND    X DOUBLE    P SPLIT",
        "UP DOWN BET    I INFO    Q QUIT",
    };

    DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.6f));

    Rectangle r = {screenWidth / 2.0f - 380, 40, 760, 640};
    DrawRectangleRounded(Rectangle{r.x - 2, r.y - 2, r.width + 4, r.height + 4}, 0.06f, 8, gold);
    DrawRectangleRounded(r, 0.06f, 8, Color{12, 30, 20, 250});

    drawTextCentered(uiFont, "HOW TO PLAY", screenWidth / 2.0f, r.y + 28, 32, goldLight);
    float y = r.y + 85;
    for (const char* line : rules) {
        drawTextCentered(uiFont, line, screenWidth / 2.0f, y, 18, cream);
        y += 27;
    }

    y += 20;
    drawTextCentered(uiFont, "KEYS", screenWidth / 2.0f, y, 24, goldLight);
    y += 40;
    for (const char* line : keys) {
        drawTextCentered(uiFont, line, screenWidth / 2.0f, y, 18, cream);
        y += 27;
    }

    drawTextCentered(uiFont, "PRESS I TO CLOSE", screenWidth / 2.0f, r.y + r.height - 40, 18, gold);
}

void drawTable(const Game& game) {
    State state = game.getState();
    const Hand& dealer = game.getDealer();
    const std::vector<Hand>& hands = game.getHands();
    const std::vector<int>& stakes = game.getStakes();
    const std::vector<Outcome>& outcomes = game.getOutcomes();

    trackCards(game);
    bool busy = animating();

    bool banner = (state == State::ready || (state == State::finished && !busy));
    drawFelt(!banner);
    drawShoe();
    drawMoney(game);

    // dealer
    bool shown = holeFlip >= 0 && GetTime() >= holeFlip + flipTime;
    if (!dealer.getCards().empty()) {
        std::string label = shown ? "DEALER   " + std::to_string(dealer.value()) : "DEALER";
        drawTextCentered(uiFont, label, screenWidth / 2.0f, dealerY - 34, 22, cream);
    }
    drawHand(dealer, dealerTimes, screenWidth / 2.0f, dealerY, 760, true);

    // player: one hand in the middle, or two side by side after a split
    bool split = (hands.size() > 1);
    float slot = screenWidth / static_cast<float>(hands.size());
    for (std::size_t i = 0; i < hands.size(); i++) {
        const Hand& hand = hands[i];
        if (hand.getCards().empty()) {
            continue;
        }
        float centerX = slot * (i + 0.5f);
        float maxWidth = split ? 340 : 760;
        drawHand(hand, handTimes[i], centerX, playerY, maxWidth, false);

        // the chip with the bet, on the left of the hand
        float handWidth = cardW + (cardW + 16) * (hand.getCards().size() - 1);
        if (handWidth > maxWidth) {
            handWidth = maxWidth;
        }
        drawChipStack(centerX - handWidth / 2 - 50, playerY + cardH / 2, stakes[i]);

        std::string label = split ? "HAND " + std::to_string(i + 1) : "YOU";
        label += "   " + std::to_string(visibleValue(hand, handTimes[i]));
        if (split && state == State::finished) {
            label += "   " + outcomeTag(outcomes[i]);
        }
        bool playing = (state == State::playerTurn && i == game.getCurrent());
        drawTextCentered(uiFont, label, centerX, playerY + cardH + 14, 22, playing && split ? goldLight : cream);
    }

    // the bet waiting for the next round
    if (state == State::ready) {
        drawChipStack(screenWidth / 2.0f, playerY + cardH / 2, game.getBet());
    }

    // messages
    if (state == State::ready) {
        drawBanner("PRESS DEAL TO START", "PRESS I FOR RULES AND KEYS");
    } else if (state == State::finished && !busy) {
        int net = game.getLastNet();
        if (!resultShown) {
            resultShown = true;
            if (net > 0) {
                playWin();
            } else if (net < 0) {
                playLose();
            } else {
                playChip();
            }
        }
        std::string text;
        if (split) {
            text = net > 0 ? "YOU WIN" : (net < 0 ? "YOU LOSE" : "EVEN");
        } else {
            text = outcomeMessage(outcomes[0]);
        }
        if (net != 0) {
            text += "   " + signedAmount(net);
        }
        std::string subtext = game.getBalance() < minBet ? "OUT OF CHIPS: DEAL FOR A NEW BANKROLL" : "";
        drawBanner(text, subtext);
    }

    // buttons
    for (const Button& b : buttons) {
        drawButton(b, isEnabled(game, b.action));
    }
    drawInfoButton();

    if (helpOpen) {
        drawHelp();
    }
}
