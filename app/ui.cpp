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

// Speed, chosen in the rules panel: it scales every animation and the dealer's pace
int dealerSpeed = 1;    // 0 slow, 1 normal, 2 fast
const char* speedNames[] = {"SLOW", "NORMAL", "FAST"};
const float speedScale[] = {2.0f, 1.0f, 0.45f};

float speed(float normalSeconds) {
    return normalSeconds * speedScale[dealerSpeed];
}

// Sound, on or off with the button next to "i"
bool soundOn = true;

void setSound(bool on) {
    soundOn = on;
    SetMasterVolume(on ? 1.0f : 0.0f);
}

Settings getSettings() {
    Settings settings;
    settings.speed = dealerSpeed;
    settings.sound = soundOn;
    return settings;
}

void setSettings(const Settings& settings) {
    if (settings.speed >= 0 && settings.speed <= 2) {
        dealerSpeed = settings.speed;
    }
    setSound(settings.sound);
}

// between the dealer's cards
float getDealerDelay() {
    return speed(0.7f);
}

// for a card to reach its place
float slideTime() {
    return speed(0.25f);
}

// between cards dealt together
float dealGap() {
    return speed(0.15f);
}

// to turn the hidden card
float flipTime() {
    return speed(0.3f);
}

// Animations: every card slides in from the shoe, the hidden card turns over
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
    double t = std::max(GetTime(), lastDeal + dealGap());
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
        handTimes.push_back({t - slideTime()});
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
    bool hidden = (game.getState() == State::playerTurn || game.getState() == State::insurance);
    if (dealerTimes.size() > 1 && !hidden && holeFlip < 0) {
        holeFlip = std::max(t, dealerTimes[1] + slideTime());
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
        if (times[i] + slideTime() <= t) {
            visible.add(cards[i]);
        }
    }
    return visible.value();
}

// true while some card is still moving
bool animating() {
    double t = GetTime();
    for (double start : dealerTimes) {
        if (t < start + slideTime()) {
            return true;
        }
    }
    for (const std::vector<double>& times : handTimes) {
        for (double start : times) {
            if (t < start + slideTime()) {
                return true;
            }
        }
    }
    return holeFlip >= 0 && t < holeFlip + flipTime();
}

// where a card is now; false if it has not left the shoe yet
bool cardPosition(double start, Vector2 target, Vector2& pos) {
    double age = GetTime() - start;
    if (age < 0) {
        return false;
    }
    float p = static_cast<float>(std::min(1.0, age / slideTime()));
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
    } else if (t < holeFlip + flipTime()) {
        float f = static_cast<float>((t - holeFlip) / flipTime());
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
    std::string label;
    Action action;
};

// the "i" button on the right of the bar, and the X that closes the rules panel
const Rectangle infoRect = {960, 632, 40, 40};
const Rectangle soundRect = {910, 632, 40, 40};
const Rectangle closeRect = {904, 44, 34, 34};

bool isEnabled(const Game& game, Action action) {
    switch (action) {
        case Action::deal:
        case Action::betDown:
        case Action::betUp:
        case Action::betMin:
        case Action::betMax:     return game.canDeal();
        case Action::hit:
        case Action::stand:      return game.getState() == State::playerTurn;
        case Action::doubleDown: return game.canDouble();
        case Action::split:      return game.canSplit();
        case Action::surrender:  return game.canSurrender();
        case Action::insure:     return game.canInsure();
        case Action::noInsure:   return game.getState() == State::insurance;
        case Action::resetStats: return true;
        case Action::none:       return false;
    }
    return false;
}

// the bottom bar: only the buttons you can use now, centered
std::vector<Button> barButtons(const Game& game) {
    const std::pair<const char*, Action> all[] = {
        {"DEAL", Action::deal},
        {"INSURANCE", Action::insure},
        {"NO INSURANCE", Action::noInsure},
        {"HIT", Action::hit},
        {"STAND", Action::stand},
        {"DOUBLE", Action::doubleDown},
        {"SPLIT", Action::split},
        {"SURRENDER", Action::surrender},
    };

    std::vector<Button> bar;
    float total = 0;
    for (const auto& item : all) {
        if (isEnabled(game, item.second)) {
            float w = std::max(96.0f, measureText(uiFont, item.first, 20).x + 36);
            bar.push_back(Button{Rectangle{0, 632, w, 40}, item.first, item.second});
            total += w + 10;
        }
    }

    float x = screenWidth / 2.0f - (total - 10) / 2.0f;
    for (Button& b : bar) {
        b.rect.x = x;
        x += b.rect.width + 10;
    }

    // the bet buttons, while betting
    if (game.canDeal()) {
        bar.push_back(Button{Rectangle{100, 656, 28, 28}, "-", Action::betDown});
        bar.push_back(Button{Rectangle{190, 656, 28, 28}, "+", Action::betUp});
        bar.push_back(Button{Rectangle{232, 656, 48, 28}, "MIN", Action::betMin});
        bar.push_back(Button{Rectangle{288, 656, 48, 28}, "MAX", Action::betMax});
    }
    return bar;
}

void drawButton(const Button& b) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), b.rect);

    DrawRectangleRounded(Rectangle{b.rect.x + 3, b.rect.y + 4, b.rect.width, b.rect.height},
                         0.3f, 8, Fade(BLACK, 0.35f));
    DrawRectangleRounded(b.rect, 0.3f, 8, hover ? goldLight : gold);
    float size = b.rect.height / 2;
    drawTextCentered(uiFont, b.label, b.rect.x + b.rect.width / 2.0f,
                     b.rect.y + (b.rect.height - size) / 2.0f, size, buttonText);
}

// the "i" button
void drawInfoButton() {
    drawButton(Button{infoRect, "i", Action::none});
}

// the sound button: a speaker, with waves when on and a cross when off
void drawSoundButton() {
    drawButton(Button{soundRect, "", Action::none});
    float x = soundRect.x + 10;
    float y = soundRect.y + 20;
    DrawRectangleRec(Rectangle{x, y - 4, 5, 8}, buttonText);
    fillTriangle(Vector2{x + 4, y - 4}, Vector2{x + 11, y - 10}, Vector2{x + 11, y + 10}, buttonText);
    fillTriangle(Vector2{x + 4, y - 4}, Vector2{x + 11, y + 10}, Vector2{x + 4, y + 4}, buttonText);
    if (soundOn) {
        DrawRing(Vector2{x + 11, y}, 4, 6, -50, 50, 12, buttonText);
        DrawRing(Vector2{x + 11, y}, 9, 11, -50, 50, 12, buttonText);
    } else {
        DrawLineEx(Vector2{x + 14, y - 5}, Vector2{x + 22, y + 5}, 2.5f, buttonText);
        DrawLineEx(Vector2{x + 22, y - 5}, Vector2{x + 14, y + 5}, 2.5f, buttonText);
    }
}

// Input
bool helpOpen = false;
bool betting = true;    // the table is cleared to place the next bet

// Settings in the rules panel
bool confirmReset = false;

Rectangle speedRect(int i) {
    return Rectangle{262.0f + i * 88, 602, 80, 30};
}

const Rectangle resetRect = {732, 602, 180, 30};

bool pressed(int key) {
    return IsKeyPressed(key) || IsKeyPressedRepeat(key);
}

Action getAction(const Game& game) {
    // rules panel: while it is open the game waits
    bool infoClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                    && CheckCollisionPointRec(GetMousePosition(), infoRect);
    if (IsKeyPressed(KEY_I) || infoClicked) {
        helpOpen = !helpOpen;
        confirmReset = false;
    }

    // sound on or off, at any time
    bool soundClicked = IsMouseButtonPressed(MOUSE_BUTTON_LEFT)
                     && CheckCollisionPointRec(GetMousePosition(), soundRect);
    if (IsKeyPressed(KEY_M) || (soundClicked && !helpOpen)) {
        setSound(!soundOn);
        playChip();
    }

    if (helpOpen) {
        // the settings: dealer speed, and reset stats with a second click to confirm
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 mouse = GetMousePosition();
            if (CheckCollisionPointRec(mouse, closeRect)) {
                helpOpen = false;
                confirmReset = false;
                return Action::none;
            }
            for (int i = 0; i < 3; i++) {
                if (CheckCollisionPointRec(mouse, speedRect(i))) {
                    dealerSpeed = i;
                    playChip();
                }
            }
            if (CheckCollisionPointRec(mouse, resetRect)) {
                playChip();
                if (confirmReset) {
                    confirmReset = false;
                    return Action::resetStats;
                }
                confirmReset = true;
            }
        }
        return Action::none;
    }

    // cards still moving: wait for them, so you never play a card you have not seen
    if (animating()) {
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
    } else if (IsKeyPressed(KEY_R)) {
        wanted = Action::surrender;
    } else if (IsKeyPressed(KEY_Y)) {
        wanted = Action::insure;
    } else if (IsKeyPressed(KEY_N)) {
        wanted = Action::noInsure;
    } else if (pressed(KEY_DOWN)) {
        wanted = Action::betDown;
    } else if (pressed(KEY_UP)) {
        wanted = Action::betUp;
    } else if (GetMouseWheelMove() > 0) {
        wanted = Action::betUp;
    } else if (GetMouseWheelMove() < 0) {
        wanted = Action::betDown;
    }

    // mouse
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        Vector2 mouse = GetMousePosition();
        for (const Button& b : barButtons(game)) {
            if (CheckCollisionPointRec(mouse, b.rect)) {
                wanted = b.action;
            }
        }
    }

    if (!isEnabled(game, wanted)) {
        return Action::none;
    }
    bool bet = wanted == Action::betDown || wanted == Action::betUp
            || wanted == Action::betMin || wanted == Action::betMax;
    if (bet || wanted == Action::insure || wanted == Action::doubleDown || wanted == Action::split) {
        playChip();
    }

    // changing the bet clears the table, dealing shows it again
    if (bet) {
        betting = true;
    } else if (wanted == Action::deal) {
        betting = false;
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
        case Outcome::surrender:       return "YOU SURRENDER";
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
        case Outcome::surrender:       return "SURRENDER";
        case Outcome::none:            return "";
    }
    return "";
}

// showRules false when a banner covers the middle of the table
void drawFelt(bool showRules) {
    ClearBackground(feltDark);
    // raylib 6 takes the center as a Vector2
#if RAYLIB_VERSION_MAJOR >= 6
    DrawCircleGradient(Vector2{screenWidth / 2.0f, screenHeight / 2.0f - 40}, 640.0f, feltLight, feltDark);
#else
    DrawCircleGradient(screenWidth / 2, screenHeight / 2 - 40, 640.0f, feltLight, feltDark);
#endif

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
    float w = std::max(m.x, measureText(uiFont, subtext, 18).x) + 60;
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

// Rules panel, laid out like the rules card of a casino table
const float helpWidth = 360;

void helpTitle(const char* text, float x, float y) {
    drawText(uiFont, text, x, y, 20, goldLight);
    DrawLineEx(Vector2{x, y + 26}, Vector2{x + helpWidth, y + 26}, 1, Fade(gold, 0.6f));
}

void helpLine(const char* text, float x, float y) {
    drawText(uiFont, text, x, y, 16, cream);
}

// a name on the left and its value on the right, like a pay table
void helpRow(const char* name, const char* value, float x, float y) {
    drawText(uiFont, name, x, y, 16, cream);
    float w = measureText(uiFont, value, 16).x;
    drawText(uiFont, value, x + helpWidth - w, y, 16, goldLight);
}

// one of a group of choices, the chosen one in gold
void drawToggle(Rectangle rect, const char* label, bool selected) {
    bool hover = CheckCollisionPointRec(GetMousePosition(), rect);
    Color fill = selected ? gold : Fade(gold, hover ? 0.5f : 0.25f);
    DrawRectangleRounded(rect, 0.3f, 8, fill);
    drawTextCentered(uiFont, label, rect.x + rect.width / 2, rect.y + (rect.height - 15) / 2, 15,
                     selected ? buttonText : cream);
}

// a key in gold and what it does
void helpKey(const char* key, const char* action, float x, float y) {
    drawText(uiFont, key, x, y, 16, goldLight);
    drawText(uiFont, action, x + 85, y, 16, cream);
}

void drawHelp(const Game& game) {
    // the shadow is bigger than the table, to cover the sides of a wider window too
    DrawRectangle(-screenWidth, -screenHeight, screenWidth * 3, screenHeight * 3, Fade(BLACK, 0.6f));

    Rectangle r = {72, 30, 880, 660};
    DrawRectangleRounded(Rectangle{r.x - 2, r.y - 2, r.width + 4, r.height + 4}, 0.05f, 8, gold);
    DrawRectangleRounded(r, 0.05f, 8, Color{12, 30, 20, 250});
    drawTextCentered(uiFont, "HOW TO PLAY", screenWidth / 2.0f, r.y + 22, 32, goldLight);
    drawButton(Button{closeRect, "X", Action::none});

    float left = r.x + 40;
    float right = r.x + 480;
    float top = r.y + 80;
    const float row = 22;

    // left column
    helpTitle("GOAL", left, top);
    helpLine("GET CLOSER TO 21 THAN THE DEALER", left, top + 36);
    helpLine("WITHOUT GOING OVER", left, top + 36 + row);

    helpTitle("CARD VALUES", left, top + 100);
    helpRow("2 TO 10", "FACE VALUE", left, top + 136);
    helpRow("J  Q  K", "10", left, top + 136 + row);
    helpRow("ACE", "1 OR 11", left, top + 136 + 2 * row);

    helpTitle("PAYOUTS", left, top + 230);
    helpRow("WIN", "1 TO 1", left, top + 266);
    helpRow("BLACKJACK", "3 TO 2", left, top + 266 + row);
    helpRow("INSURANCE", "2 TO 1", left, top + 266 + 2 * row);
    helpRow("PUSH", "BET BACK", left, top + 266 + 3 * row);
    helpRow("SURRENDER", "HALF BACK", left, top + 266 + 4 * row);

    // right column
    const char* rules[] = {
        "6 DECKS, RESHUFFLED AT THE CUT CARD",
        "DEALER STANDS ON ALL 17S",
        "DEALER PEEKS FOR BLACKJACK",
        "DOUBLE ON ANY TWO CARDS",
        "SPLIT A PAIR ONCE",
        "SPLIT ACES GET ONE CARD EACH",
        "INSURANCE WHEN AN ACE SHOWS",
        "SURRENDER ON THE FIRST TWO CARDS",
    };
    helpTitle("TABLE RULES", right, top);
    for (int i = 0; i < 8; i++) {
        helpLine(rules[i], right, top + 36 + i * row);
    }

    helpTitle("KEYS", right, top + 230);
    helpKey("D", "DEAL", right, top + 266);
    helpKey("H", "HIT", right + 205, top + 266);
    helpKey("S", "STAND", right, top + 266 + row);
    helpKey("X", "DOUBLE", right + 205, top + 266 + row);
    helpKey("P", "SPLIT", right, top + 266 + 2 * row);
    helpKey("R", "SURRENDER", right + 205, top + 266 + 2 * row);
    helpKey("Y  N", "INSURANCE", right, top + 266 + 3 * row);
    helpKey("UP DOWN", "BET", right + 205, top + 266 + 3 * row);
    helpKey("I", "RULES", right, top + 266 + 4 * row);
    helpKey("Q", "QUIT", right + 205, top + 266 + 4 * row);
    helpKey("M", "SOUND", right, top + 266 + 5 * row);

    DrawLineEx(Vector2{r.x + 440, top}, Vector2{r.x + 440, top + 370}, 1, Fade(gold, 0.3f));

    // stats, over all the games played
    const Stats& st = game.getStats();
    std::string stats = "HANDS " + std::to_string(st.hands)
                      + "     WON " + std::to_string(st.won)
                      + "     LOST " + std::to_string(st.lost)
                      + "     PUSHES " + std::to_string(st.pushed)
                      + "     BLACKJACKS " + std::to_string(st.blackjacks)
                      + "     BEST " + std::to_string(st.best);
    DrawLineEx(Vector2{left, top + 410}, Vector2{right + helpWidth, top + 410}, 1, Fade(gold, 0.6f));
    drawTextCentered(uiFont, "YOUR STATS", screenWidth / 2.0f, top + 428, 20, goldLight);
    drawTextCentered(uiFont, stats, screenWidth / 2.0f, top + 464, 16, cream);

    // settings
    drawText(uiFont, "DEALER SPEED", left, 609, 16, goldLight);
    for (int i = 0; i < 3; i++) {
        drawToggle(speedRect(i), speedNames[i], i == dealerSpeed);
    }
    drawButton(Button{resetRect, confirmReset ? "SURE? CLICK AGAIN" : "RESET STATS", Action::resetStats});

    drawTextCentered(uiFont, "PRESS I TO CLOSE", screenWidth / 2.0f, r.y + r.height - 40, 16, gold);
}

// the dealer, the player's hands and their bets
void drawCards(const Game& game) {
    State state = game.getState();
    const Hand& dealer = game.getDealer();
    const std::vector<Hand>& hands = game.getHands();
    const std::vector<int>& stakes = game.getStakes();
    const std::vector<Outcome>& outcomes = game.getOutcomes();

    // dealer
    bool shown = holeFlip >= 0 && GetTime() >= holeFlip + flipTime();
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

    // the insurance bet, on the right of the table
    if (game.getInsuranceBet() > 0) {
        drawChipStack(840, 350, game.getInsuranceBet());
    }
}

void drawTable(const Game& game) {
    State state = game.getState();
    const Hand& dealer = game.getDealer();
    const std::vector<Hand>& hands = game.getHands();
    const std::vector<int>& stakes = game.getStakes();
    const std::vector<Outcome>& outcomes = game.getOutcomes();

    trackCards(game);
    bool busy = animating();

    bool split = (hands.size() > 1);

    // placing the bet: before the first round, or after a round when the bet changes
    bool placing = (state == State::ready || (state == State::finished && betting));

    bool insurance = (state == State::insurance && !busy);
    bool banner = (placing || insurance || (state == State::finished && !busy));
    drawFelt(!banner);
    drawShoe();
    drawMoney(game);

    if (!placing) {
        drawCards(game);
    }

    // messages
    if (placing) {
        // the bet waiting for the next round
        drawChipStack(screenWidth / 2.0f, playerY + cardH / 2, game.getBet());
        drawBanner("PLACE YOUR BET", game.wasRefilled()
                   ? "A NEW BANKROLL OF " + std::to_string(startBalance) + ".  THEN DEAL"
                   : "THEN DEAL.  PRESS I FOR RULES AND KEYS");
    } else if (insurance) {
        std::string cost = std::to_string(stakes[0] / 2);
        drawBanner("INSURANCE?", game.canInsure()
                   ? "IT COSTS " + cost + " AND PAYS 2 TO 1 IF THE DEALER HAS BLACKJACK"
                   : "NOT ENOUGH CHIPS FOR INSURANCE");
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
        } else if (outcomes[0] == Outcome::dealerWin && dealer.isBlackjack()) {
            text = "DEALER BLACKJACK";
        } else {
            text = outcomeMessage(outcomes[0]);
        }
        if (net != 0) {
            text += "   " + signedAmount(net);
        }

        std::string subtext;
        if (game.wasRefilled()) {
            subtext = "OUT OF CHIPS: A NEW BANKROLL OF " + std::to_string(startBalance) + ".  PLACE YOUR BET";
        } else if (game.getInsuranceBet() > 0) {
            subtext = dealer.isBlackjack() ? "INSURANCE PAYS 2 TO 1" : "INSURANCE LOST";
        }
        drawBanner(text, subtext);
    }

    // buttons
    for (const Button& b : barButtons(game)) {
        drawButton(b);
    }
    drawSoundButton();
    drawInfoButton();

    if (helpOpen) {
        drawHelp(game);
    }
}
