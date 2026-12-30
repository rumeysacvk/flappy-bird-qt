#pragma once

#include <QWidget>
#include <QTimer>
#include <QPixmap>
#include <QRandomGenerator>
#include <vector>

#include "bird.h"
#include "pipe.h"

class QPainter;

// Game window = game canvas. Loop, states, input and rendering live here.
class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;

private slots:
    void tick();            // ~60 FPS game update
    void animateWings();    // wing frame every t_flap ms

private:
    enum class State { Ready, Playing, Paused, GameOver };

    // ---- Game logic ----
    void loadSprites();
    void resetGame();
    void flap();
    void togglePause();
    void spawnPipe();
    void updatePipes();
    void checkCollisions();
    void gameOver();
    double groundY() const;

    // ---- Rendering (layers from back to front) ----
    void drawBackground(QPainter &p);
    void drawPipes(QPainter &p);
    void drawGround(QPainter &p);
    void drawBird(QPainter &p);
    void drawScore(QPainter &p);
    void drawReadyText(QPainter &p);
    void drawPausedText(QPainter &p);
    void drawGameOver(QPainter &p);
    void drawText(QPainter &p, const QRectF &r, const QString &text, int pixelSize,
                  Qt::Alignment align = Qt::AlignCenter);

    State m_state = State::Ready;
    Bird m_bird;
    std::vector<Pipe> m_pipes;

    int m_score = 0;
    int m_bestScore = 0;               // highest score during the session

    double m_bgOffset = 0.0;           // background scroll offset
    double m_groundOffset = 0.0;       // ground scroll offset
    double m_distanceToNextPipe = 0.0; // horizontal distance left until the next pipe
    double m_readyPhase = 0.0;         // hovering on the "Get Ready" screen

    QTimer m_gameTimer;
    QTimer m_wingTimer;
    QRandomGenerator m_rng;

    QPixmap m_bgPix, m_groundPix, m_pipeTopPix, m_pipeBottomPix;
    QPixmap m_birdPix[3];
    QPixmap m_scoreTablePix, m_bronzePix, m_silverPix, m_goldPix;
};