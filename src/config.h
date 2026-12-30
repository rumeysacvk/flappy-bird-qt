#pragma once

#include <QString>

// =====================================================================
//  All configurable game constants (Assignment Sections 2.4 / 2.5)
//  Values assume a ~60 FPS game loop.
// =====================================================================
namespace Config {

// ---- Window / canvas (same size as the background sprite) -----------
constexpr int    WINDOW_WIDTH  = 435;      // W
constexpr int    WINDOW_HEIGHT = 778;      // H
constexpr int    GROUND_HEIGHT = 169;      // height of ground.png
constexpr int    FRAME_MS      = 16;       // ~60 FPS

// ---- Physics --------------------------------------------------------
constexpr double GRAVITY        = 0.6;     // g      : vy += g on every tick
constexpr double FLAP_IMPULSE   = -11.0;   // V_flap : vy = V_flap on flap
constexpr double MAX_FALL_SPEED = 12.0;    // terminal falling speed

// ---- Pipes ----------------------------------------------------------
constexpr double PIPE_GAP_HEIGHT  = 210;   // H_gap
constexpr double SCROLL_SPEED     = 4.5;   // V_scroll (pipes + ground)
constexpr int    PIPE_WIDTH       = 79;    // width of toppipe.png / bottompipe.png
constexpr int    PIPE_MIN_SPACING = 200;   // horizontal distance between pipes (min)
constexpr int    PIPE_MAX_SPACING = 300;   // horizontal distance between pipes (max)
constexpr int    PIPE_MIN_MARGIN  = 70;    // min distance of the gap from top / ground

// ---- Animation ------------------------------------------------------
constexpr double BG_SCROLL_SPEED = 1.5;    // V_bg  (must be V_bg < V_scroll)
constexpr int    WING_FLAP_MS    = 100;    // t_flap
constexpr double MAX_TILT_DEG    = 20.0;   // rotation range [-20°, +20°]

// ---- Bird -----------------------------------------------------------
constexpr int    BIRD_WIDTH        = 53;   // size of bird1.png
constexpr int    BIRD_HEIGHT       = 38;
constexpr double BIRD_X            = WINDOW_WIDTH * 0.28;   // fixed horizontal position (center)
constexpr double BIRD_START_Y      = WINDOW_HEIGHT * 0.42;  // starting height (center)
constexpr int    BIRD_HITBOX_INSET = 5;    // hitbox is smaller than the sprite's transparent edges

// ---- Medals (must be in ascending order) ----------------------------
constexpr int BRONZE_THRESHOLD = 5;
constexpr int SILVER_THRESHOLD = 15;
constexpr int GOLD_THRESHOLD   = 30;

// The assignment's rules are checked at compile time.
static_assert(BG_SCROLL_SPEED < SCROLL_SPEED, "V_bg must be less than V_scroll");
static_assert(BRONZE_THRESHOLD < SILVER_THRESHOLD && SILVER_THRESHOLD < GOLD_THRESHOLD,
              "Medal thresholds must be ascending");
static_assert(PIPE_MIN_SPACING <= PIPE_MAX_SPACING, "Invalid pipe spacing bounds");

} // namespace Config

// =====================================================================
//  Sprite paths (same as in resources.qrc)
// =====================================================================
namespace Sprites {
inline const QString BACKGROUND  = QStringLiteral(":/assets/background.png");
inline const QString GROUND      = QStringLiteral(":/assets/ground.png");
inline const QString PIPE_TOP    = QStringLiteral(":/assets/toppipe.png");
inline const QString PIPE_BOTTOM = QStringLiteral(":/assets/bottompipe.png");
inline const QString BIRD[3]     = { QStringLiteral(":/assets/bird1.png"),
                                     QStringLiteral(":/assets/bird2.png"),
                                     QStringLiteral(":/assets/bird3.png") };
inline const QString SCORE_TABLE = QStringLiteral(":/assets/scoretable.png");
inline const QString MEDAL_BRONZE = QStringLiteral(":/assets/bronze.png");
inline const QString MEDAL_SILVER = QStringLiteral(":/assets/silver.png");
inline const QString MEDAL_GOLD   = QStringLiteral(":/assets/gold.png");
} // namespace Sprites

// =====================================================================
//  Pixel positions of the fields inside scoretable.png (344 x 176)
// =====================================================================
namespace ScoreTable {
constexpr int MEDAL_CENTER_X = 73;     // center of the medal slot
constexpr int MEDAL_CENTER_Y = 98;
constexpr int TEXT_RIGHT     = 312;    // right edge of the SCORE / BEST values
constexpr int SCORE_VALUE_Y  = 66;     // vertical center of the SCORE value
constexpr int BEST_VALUE_Y   = 136;    // vertical center of the BEST value
constexpr int VALUE_FONT_PX  = 30;
} // namespace ScoreTable