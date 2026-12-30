#include "mainwindow.h"
#include "config.h"

#include <QPainter>
#include <QKeyEvent>
#include <QMouseEvent>
#include <algorithm>
#include <cmath>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
    , m_rng(QRandomGenerator::securelySeeded())
{
    // The window consists solely of the game canvas (no headers/side panels).
    setWindowTitle(QStringLiteral("Flappy Bird"));
    setFixedSize(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT);
    setFocusPolicy(Qt::StrongFocus);

    loadSprites();

    m_gameTimer.setTimerType(Qt::PreciseTimer);
    m_gameTimer.setInterval(Config::FRAME_MS);
    connect(&m_gameTimer, &QTimer::timeout, this, &MainWindow::tick);

    m_wingTimer.setInterval(Config::WING_FLAP_MS);
    connect(&m_wingTimer, &QTimer::timeout, this, &MainWindow::animateWings);

    resetGame();
}

void MainWindow::loadSprites()
{
    m_bgPix         = QPixmap(Sprites::BACKGROUND);
    m_groundPix     = QPixmap(Sprites::GROUND);
    m_pipeTopPix    = QPixmap(Sprites::PIPE_TOP);
    m_pipeBottomPix = QPixmap(Sprites::PIPE_BOTTOM);
    for (int i = 0; i < 3; ++i)
        m_birdPix[i] = QPixmap(Sprites::BIRD[i]);
    m_scoreTablePix = QPixmap(Sprites::SCORE_TABLE);
    m_bronzePix     = QPixmap(Sprites::MEDAL_BRONZE);
    m_silverPix     = QPixmap(Sprites::MEDAL_SILVER);
    m_goldPix       = QPixmap(Sprites::MEDAL_GOLD);
}

double MainWindow::groundY() const
{
    return Config::WINDOW_HEIGHT - Config::GROUND_HEIGHT;
}

// =====================================================================
//  State management
// =====================================================================

void MainWindow::resetGame()
{
    m_pipes.clear();
    m_score = 0;
    m_bird.reset();
    m_readyPhase = 0.0;
    // The first pipe arrives from the right edge shortly after the game starts.
    m_distanceToNextPipe = Config::WINDOW_WIDTH * 0.5;
    m_state = State::Ready;

    m_gameTimer.start();   // background and ground also scroll on the "Get Ready" screen
    m_wingTimer.start();
    update();
}

void MainWindow::flap()
{
    if (m_state == State::Ready) {          // the first flap starts the game
        m_state = State::Playing;
        m_bird.setVelocity(0.0);
    }
    if (m_state == State::Playing)
        m_bird.flap();
    // Flaps are ignored in the Paused and GameOver states.
}

void MainWindow::togglePause()
{
    if (m_state == State::Playing) {
        m_state = State::Paused;
        m_gameTimer.stop();                 // bird and pipes freeze in place
        m_wingTimer.stop();
    } else if (m_state == State::Paused) {
        m_state = State::Playing;
        m_gameTimer.start();
        m_wingTimer.start();
    }
    update();
}

void MainWindow::gameOver()
{
    m_state = State::GameOver;
    m_wingTimer.stop();
    m_bestScore = std::max(m_bestScore, m_score);
    // m_gameTimer keeps running: the bird falls to the ground, then it stops.
}

// =====================================================================
//  Game loop
// =====================================================================

void MainWindow::tick()
{
    switch (m_state) {
    case State::Ready:
        // The bird hovers in place while the background and ground scroll.
        m_readyPhase += 0.08;
        m_bird.setY(Config::BIRD_START_Y + std::sin(m_readyPhase) * 6.0);
        m_bgOffset += Config::BG_SCROLL_SPEED;
        m_groundOffset += Config::SCROLL_SPEED;
        break;

    case State::Playing:
        m_bgOffset += Config::BG_SCROLL_SPEED;
        m_groundOffset += Config::SCROLL_SPEED;
        m_bird.update();
        m_bird.clampToTop();               // touching the top is not a collision
        updatePipes();
        checkCollisions();
        break;

    case State::GameOver: {
        // The world is frozen; the bird falls to the ground, then the loop stops.
        const double bottom = groundY() - Config::BIRD_HEIGHT / 2.0;
        if (m_bird.y() < bottom) {
            m_bird.update();
            m_bird.setY(std::min(m_bird.y(), bottom));
        } else {
            m_gameTimer.stop();
        }
        break;
    }

    case State::Paused:
        break;
    }

    // Wrap the scroll offsets around the sprite widths.
    m_bgOffset = std::fmod(m_bgOffset, m_bgPix.width());
    m_groundOffset = std::fmod(m_groundOffset, m_groundPix.width());

    update();   // triggers paintEvent
}

void MainWindow::animateWings()
{
    m_bird.nextFrame();
}

void MainWindow::spawnPipe()
{
    // The gap center is chosen randomly within playable bounds.
    const double half = Config::PIPE_GAP_HEIGHT / 2.0;
    const double minCenter = Config::PIPE_MIN_MARGIN + half;
    const double maxCenter = groundY() - Config::PIPE_MIN_MARGIN - half;

    Pipe pipe;
    pipe.x = Config::WINDOW_WIDTH;          // spawns at the right edge
    pipe.gapCenter = minCenter + m_rng.generateDouble() * (maxCenter - minCenter);
    m_pipes.push_back(pipe);

    // Random horizontal distance until the next pipe.
    const int spacing = m_rng.bounded(Config::PIPE_MIN_SPACING, Config::PIPE_MAX_SPACING + 1);
    m_distanceToNextPipe = Config::PIPE_WIDTH + spacing;
}

void MainWindow::updatePipes()
{
    m_distanceToNextPipe -= Config::SCROLL_SPEED;
    if (m_distanceToNextPipe <= 0)
        spawnPipe();

    for (Pipe &pipe : m_pipes) {
        pipe.x -= Config::SCROLL_SPEED;
        // Score +1 once the bird passes the pipe's right edge.
        if (!pipe.scored && m_bird.x() > pipe.right()) {
            pipe.scored = true;
            ++m_score;
        }
    }

    // Remove pipes that left the screen on the left.
    while (!m_pipes.empty() && m_pipes.front().right() < 0)
        m_pipes.erase(m_pipes.begin());
}

void MainWindow::checkCollisions()
{
    const QRectF hitbox = m_bird.hitbox();

    if (hitbox.bottom() >= groundY()) {     // hit the ground
        m_bird.setY(groundY() - Config::BIRD_HEIGHT / 2.0);
        gameOver();
        return;
    }
    for (const Pipe &pipe : m_pipes) {      // hit one of the pipes
        if (pipe.intersects(hitbox)) {
            gameOver();
            return;
        }
    }
}

// =====================================================================
//  Input
// =====================================================================

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    switch (event->key()) {
    case Qt::Key_Space:
    case Qt::Key_Up:
    case Qt::Key_W:
        if (!event->isAutoRepeat())         // holding the key does not flap again
            flap();
        break;
    case Qt::Key_P:
        if (!event->isAutoRepeat())
            togglePause();
        break;
    case Qt::Key_R:
        resetGame();
        break;
    default:
        QWidget::keyPressEvent(event);
    }
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton)
        flap();
    else
        QWidget::mousePressEvent(event);
}

// =====================================================================
//  Rendering: Background -> Pipes -> Ground -> Bird -> Texts
// =====================================================================

void MainWindow::paintEvent(QPaintEvent *)
{
    QPainter p(this);
    p.setRenderHint(QPainter::SmoothPixmapTransform);
    p.setRenderHint(QPainter::Antialiasing);

    // Back layer
    drawBackground(p);
    // Front layer
    drawPipes(p);
    drawGround(p);
    drawBird(p);

    // Status texts are always drawn on top of all gameplay layers.
    switch (m_state) {
    case State::Ready:
        drawReadyText(p);
        break;
    case State::Playing:
        drawScore(p);
        break;
    case State::Paused:
        drawScore(p);
        drawPausedText(p);
        break;
    case State::GameOver:
        drawGameOver(p);
        break;
    }
}

void MainWindow::drawBackground(QPainter &p)
{
    // Drawing the same sprite side by side gives an endlessly scrolling background.
    const int w = m_bgPix.width();
    for (int x = -qRound(m_bgOffset); x < width(); x += w)
        p.drawPixmap(x, 0, w + 1, height(), m_bgPix);
}

void MainWindow::drawPipes(QPainter &p)
{
    for (const Pipe &pipe : m_pipes) {
        const QRectF top = pipe.topRect();
        const QRectF bottom = pipe.bottomRect();

        // The top pipe's cap sits above the gap, the bottom pipe's cap below it.
        const double topH = std::max<double>(m_pipeTopPix.height(), top.height());
        p.drawPixmap(QRectF(pipe.x, top.bottom() - topH, Config::PIPE_WIDTH, topH),
                     m_pipeTopPix, m_pipeTopPix.rect());

        const double botH = std::max<double>(m_pipeBottomPix.height(), bottom.height());
        p.drawPixmap(QRectF(pipe.x, bottom.top(), Config::PIPE_WIDTH, botH),
                     m_pipeBottomPix, m_pipeBottomPix.rect());
    }
}

void MainWindow::drawGround(QPainter &p)
{
    const int w = m_groundPix.width();
    const int y = int(groundY());
    for (int x = -qRound(m_groundOffset); x < width(); x += w)
        p.drawPixmap(x, y, w + 1, Config::GROUND_HEIGHT, m_groundPix);
}

void MainWindow::drawBird(QPainter &p)
{
    const QPixmap &pix = m_birdPix[m_bird.frame()];
    const double angle = (m_state == State::Ready) ? 0.0 : m_bird.angle();

    p.save();
    p.translate(m_bird.x(), m_bird.y());    // rotate around the center
    p.rotate(angle);
    p.drawPixmap(QPointF(-pix.width() / 2.0, -pix.height() / 2.0), pix);
    p.restore();
}

void MainWindow::drawText(QPainter &p, const QRectF &r, const QString &text, int pixelSize,
                          Qt::Alignment align)
{
    QFont font(QStringLiteral("Arial"));
    font.setBold(true);
    font.setPixelSize(pixelSize);
    p.setFont(font);

    // Light shadow for readability, white text on top.
    p.setPen(QColor(0, 0, 0, 130));
    p.drawText(r.translated(2, 2), align, text);
    p.setPen(Qt::white);
    p.drawText(r, align, text);
}

void MainWindow::drawScore(QPainter &p)
{
    drawText(p, QRectF(0, 25, width(), 70), QString::number(m_score), 52);
}

void MainWindow::drawReadyText(QPainter &p)
{
    const double cy = height() * 0.53;
    drawText(p, QRectF(0, cy - 30, width(), 50), QStringLiteral("GET READY!"), 34);
    drawText(p, QRectF(0, cy + 20, width(), 24),
             QStringLiteral("Press SPACE, W, Up, or Click to Flap"), 15);
    drawText(p, QRectF(0, cy + 44, width(), 24),
             QStringLiteral("P: Pause    R: Restart"), 14);
}

void MainWindow::drawPausedText(QPainter &p)
{
    p.fillRect(rect(), QColor(0, 0, 0, 90));  // dim the game slightly
    const double cy = height() * 0.45;
    drawText(p, QRectF(0, cy - 30, width(), 50), QStringLiteral("PAUSED"), 40);
    drawText(p, QRectF(0, cy + 22, width(), 26), QStringLiteral("Press P to Resume"), 16);
}

void MainWindow::drawGameOver(QPainter &p)
{
    // The score table is centered, with "GAME OVER" right above it.
    const QPointF board((width() - m_scoreTablePix.width()) / 2.0, height() * 0.36);
    drawText(p, QRectF(0, board.y() - 70, width(), 60), QStringLiteral("GAME OVER"), 44);
    p.drawPixmap(board, m_scoreTablePix);

    // SCORE and BEST values as plain text on the right side of the table.
    QFont font(QStringLiteral("Arial"));
    font.setBold(true);
    font.setPixelSize(ScoreTable::VALUE_FONT_PX);
    p.setFont(font);
    p.setPen(QColor(40, 30, 30));
    const int h = ScoreTable::VALUE_FONT_PX + 10;
    const QRectF scoreRect(board.x(), board.y() + ScoreTable::SCORE_VALUE_Y - h / 2.0,
                           ScoreTable::TEXT_RIGHT, h);
    const QRectF bestRect(board.x(), board.y() + ScoreTable::BEST_VALUE_Y - h / 2.0,
                          ScoreTable::TEXT_RIGHT, h);
    p.drawText(scoreRect, Qt::AlignRight | Qt::AlignVCenter, QString::number(m_score));
    p.drawText(bestRect, Qt::AlignRight | Qt::AlignVCenter, QString::number(m_bestScore));

    // Medal: the slot stays empty below the minimum threshold.
    const QPixmap *medal = nullptr;
    if (m_score >= Config::GOLD_THRESHOLD)        medal = &m_goldPix;
    else if (m_score >= Config::SILVER_THRESHOLD) medal = &m_silverPix;
    else if (m_score >= Config::BRONZE_THRESHOLD) medal = &m_bronzePix;
    if (medal) {
        const QPointF c(board.x() + ScoreTable::MEDAL_CENTER_X,
                        board.y() + ScoreTable::MEDAL_CENTER_Y);
        p.drawPixmap(QPointF(c.x() - medal->width() / 2.0, c.y() - medal->height() / 2.0), *medal);
    }

    // Restart prompt
    drawText(p, QRectF(0, board.y() + m_scoreTablePix.height() + 15, width(), 30),
             QStringLiteral("Press R to Restart"), 18);
}