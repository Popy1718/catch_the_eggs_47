#include <GL/glut.h>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>
#include <string>
#include <sstream>
#include <algorithm>
#include <windows.h>

// Enum for egg types
enum EggType { NORMAL, GOLDEN, ROTTEN, FROZEN, BOMB, RAINBOW, BIG, SMALL, HEART };

// Structure for each egg
struct Egg {
    float x, y;
    bool caught;
    EggType type;
};

// Basket properties
float basketX = 0.0f;
float basketWidth = 0.3f;
float basketHeight = 0.05f;
float originalBasketWidth = 0.3f;
float step = 0.05f;

// Game state
std::vector<Egg> eggs;
int score = 0;
int lives = 3;
bool gameOver = false;
bool showIntro = true;
float eggSpeed = 0.02f;

// Highest score variable
int highestScore = 0;


// Timers for effects
int frozenTimer = 0;
int basketSizeTimer = 0;

// Key state
bool moveLeft = false;
bool moveRight = false;

// Egg radius
const float eggRadius = 0.03f;

// Function declarations
void handleKeyPress(int key, int x, int y);
void handleKeyRelease(int key, int x, int y);
void handleNormalKey(unsigned char key, int x, int y);

// Spawn eggs with varied types
void spawnEgg() {
    Egg e;
    e.x = ((rand() % 180) - 90) / 100.0f;
    e.y = 1.0f;
    e.caught = false;

    int r = rand() % 100;
    if (r < 40) e.type = NORMAL;
    else if (r < 50) e.type = GOLDEN;
    else if (r < 55) e.type = ROTTEN;
    else if (r < 65) e.type = FROZEN;
    else if (r < 70) e.type = BOMB;
    else if (r < 75) e.type = RAINBOW;
    else if (r < 85) e.type = BIG;
    else if (r < 90) e.type = SMALL;
    else e.type = HEART;

    eggs.push_back(e);
}

// Draw text
void drawText(float x, float y, std::string text) {
    glRasterPos2f(x, y);
    for (char c : text)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

void drawIceCube(float x, float y) {
    glColor3f(0.5f, 0.8f, 1.0f); // Icy blue

    // Outer cube
    glBegin(GL_QUADS);
        glVertex2f(x - 0.025f, y - 0.025f);
        glVertex2f(x + 0.025f, y - 0.025f);
        glVertex2f(x + 0.025f, y + 0.025f);
        glVertex2f(x - 0.025f, y + 0.025f);
    glEnd();

    // Inner shine
    glColor3f(0.8f, 0.95f, 1.0f); // Lighter blue
    glBegin(GL_QUADS);
        glVertex2f(x - 0.015f, y - 0.015f);
        glVertex2f(x + 0.015f, y - 0.015f);
        glVertex2f(x + 0.015f, y + 0.015f);
        glVertex2f(x - 0.015f, y + 0.015f);
    glEnd();
}

void drawSmallBasketIcon(float x, float y) {
    // Basket base (narrower than BIG)
    glColor3f(0.6f, 0.3f, 0.1f); // Darker brown
    glBegin(GL_QUADS);
        glVertex2f(x - 0.02f, y - 0.015f);
        glVertex2f(x + 0.02f, y - 0.015f);
        glVertex2f(x + 0.02f, y + 0.015f);
        glVertex2f(x - 0.02f, y + 0.015f);
    glEnd();

    // Left inward arrow
    glColor3f(1.0f, 1.0f, 1.0f); // White
    glBegin(GL_LINES);
        glVertex2f(x - 0.07f, y); glVertex2f(x - 0.05f, y); // Shaft
        glVertex2f(x - 0.05f, y); glVertex2f(x - 0.055f, y + 0.01f); // Arrowhead
        glVertex2f(x - 0.05f, y); glVertex2f(x - 0.055f, y - 0.01f);
    glEnd();

    // Right inward arrow
    glBegin(GL_LINES);
        glVertex2f(x + 0.07f, y); glVertex2f(x + 0.05f, y); // Shaft
        glVertex2f(x + 0.05f, y); glVertex2f(x + 0.055f, y + 0.01f); // Arrowhead
        glVertex2f(x + 0.05f, y); glVertex2f(x + 0.055f, y - 0.01f);
    glEnd();
}


void drawBigBasketIcon(float x, float y) {
    // Basket base
    glColor3f(0.8f, 0.5f, 0.2f); // Brown
    glBegin(GL_QUADS);
        glVertex2f(x - 0.03f, y - 0.015f);
        glVertex2f(x + 0.03f, y - 0.015f);
        glVertex2f(x + 0.03f, y + 0.015f);
        glVertex2f(x - 0.03f, y + 0.015f);
    glEnd();

    // Left arrow
    glColor3f(1.0f, 1.0f, 1.0f); // White
    glBegin(GL_LINES);
        glVertex2f(x - 0.05f, y); glVertex2f(x - 0.07f, y); // Shaft
        glVertex2f(x - 0.07f, y); glVertex2f(x - 0.065f, y + 0.01f); // Arrowhead
        glVertex2f(x - 0.07f, y); glVertex2f(x - 0.065f, y - 0.01f);
    glEnd();

    // Right arrow
    glBegin(GL_LINES);
        glVertex2f(x + 0.05f, y); glVertex2f(x + 0.07f, y); // Shaft
        glVertex2f(x + 0.07f, y); glVertex2f(x + 0.065f, y + 0.01f); // Arrowhead
        glVertex2f(x + 0.07f, y); glVertex2f(x + 0.065f, y - 0.01f);
    glEnd();
}

void drawRainbowStar(float x, float y) {
    float radiusOuter = 0.035f;
    float radiusInner = 0.015f;
    int points = 5;

    // Define rainbow colors
    float colors[5][3] = {
        {1.0f, 0.0f, 0.0f}, // Red
        {1.0f, 0.5f, 0.0f}, // Orange
        {1.0f, 1.0f, 0.0f}, // Yellow
        {0.0f, 1.0f, 0.0f}, // Green
        {0.0f, 0.0f, 1.0f}  // Blue
    };

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y); // Center

    for (int i = 0; i <= points * 2; i++) {
        float angle = i * 3.14159f / points;
        float radius = (i % 2 == 0) ? radiusOuter : radiusInner;

        // Cycle through rainbow colors
        int colorIndex = i % 5;
        glColor3f(colors[colorIndex][0], colors[colorIndex][1], colors[colorIndex][2]);

        glVertex2f(x + radius * cos(angle), y + radius * sin(angle));
    }

    glEnd();
}

void drawBombShape(float x, float y) {
    // Bomb body (black circle)
    glColor3f(0.1f, 0.1f, 0.1f); // Dark gray/black
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x, y);
        for (int i = 0; i <= 20; i++) {
            float angle = i * 3.14159f / 10;
            glVertex2f(x + 0.03f * cos(angle), y + 0.03f * sin(angle));
        }
    glEnd();

    // Fuse (red line)
    glColor3f(1.0f, 0.0f, 0.0f); // Red
    glBegin(GL_LINES);
        glVertex2f(x, y + 0.03f);         // Top center of bomb
        glVertex2f(x + 0.015f, y + 0.05f); // Fuse tip
    glEnd();
}

void drawHeartShape(float x, float y) {
    glColor3f(1.0f, 0.4f, 0.6f); // Heart pink

    // Bottom triangle
    glBegin(GL_TRIANGLES);
        glVertex2f(x, y - 0.03f); // Bottom point
        glVertex2f(x - 0.025f, y); // Left
        glVertex2f(x + 0.025f, y); // Right
    glEnd();

    // Left lobe
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x - 0.015f, y + 0.015f); // Center of left circle
        for (int i = 0; i <= 20; i++) {
            float angle = i * 3.14159f / 10;
            glVertex2f(x - 0.015f + 0.015f * cos(angle), y + 0.015f + 0.015f * sin(angle));
        }
    glEnd();

    // Right lobe
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(x + 0.015f, y + 0.015f); // Center of right circle
        for (int i = 0; i <= 20; i++) {
            float angle = i * 3.14159f / 10;
            glVertex2f(x + 0.015f + 0.015f * cos(angle), y + 0.015f + 0.015f * sin(angle));
        }
    glEnd();
}


// Draw egg
void drawEgg(const Egg& e) {
    if (e.caught) return;

    switch (e.type) {
        case HEART:
            drawHeartShape(e.x, e.y);
            break;

        case BOMB:
            drawBombShape(e.x, e.y);
            break;

        case FROZEN:
            drawIceCube(e.x, e.y);
            break;

        case RAINBOW:
            drawRainbowStar(e.x, e.y);
            break;

        case BIG:
            drawBigBasketIcon(e.x, e.y);
            break;

        case SMALL:
            drawSmallBasketIcon(e.x, e.y);
            break;

        default:
            // Default oval shape for NORMAL, GOLDEN, ROTTEN
            switch (e.type) {
                case NORMAL: glColor3f(1.0f, 1.0f, 1.0f); break;
                case GOLDEN: glColor3f(1.0f, 0.84f, 0.0f); break;
                case ROTTEN: glColor3f(0.5f, 0.5f, 0.5f); break;
                default:     glColor3f(1.0f, 1.0f, 1.0f); break;
            }

            glBegin(GL_TRIANGLE_FAN);
            glVertex2f(e.x, e.y);
            for (int i = 0; i <= 20; i++) {
                float angle = i * 3.14159f / 10;
                glVertex2f(e.x + eggRadius * cos(angle), e.y + eggRadius * 1.3f * sin(angle));
            }
            glEnd();
            break;
    }
}

void drawEggIcon(float x, float y, EggType type) {
    switch (type) {
        case NORMAL: glColor3f(1.0f, 1.0f, 1.0f); break;
        case GOLDEN: glColor3f(1.0f, 0.84f, 0.0f); break;
        case ROTTEN: glColor3f(0.5f, 0.5f, 0.5f); break;
        case FROZEN: glColor3f(0.5f, 0.8f, 1.0f); break;
        case BOMB: glColor3f(1.0f, 0.0f, 0.0f); break;
        case RAINBOW: glColor3f(1.0f, 0.0f, 1.0f); break;
        case BIG: glColor3f(0.0f, 1.0f, 0.0f); break;
        case SMALL: glColor3f(0.0f, 0.0f, 1.0f); break;
        case HEART: glColor3f(1.0f, 0.4f, 0.6f); break;
    }

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 20; i++) {
        float angle = i * 3.14159f / 10;
        glVertex2f(x + 0.02f * cos(angle), y + 0.025f * sin(angle)); // Smaller than gameplay eggs
    }
    glEnd();
}

// Display everything
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw basket
    glColor3f(0.8f, 0.5f, 0.2f);
    glBegin(GL_QUADS);
        glVertex2f(basketX - basketWidth/2, -0.9f);
        glVertex2f(basketX + basketWidth/2, -0.9f);
        glVertex2f(basketX + basketWidth/2, -0.9f + basketHeight);
        glVertex2f(basketX - basketWidth/2, -0.9f + basketHeight);
    glEnd();

    // Draw eggs
    for (auto& e : eggs)
        drawEgg(e);

    // Score, lives, and highest score
    glColor3f(1.0f, 1.0f, 1.0f);
    std::stringstream ss;
    ss << "Score: " << score << "  Lives: " << lives << "  High Score: " << highestScore;
    drawText(-0.95f, 0.9f, ss.str());

    // Game over
    if (gameOver)
        drawText(-0.5f, 0.0f, "Game Over! Press R to Restart");

    // Intro popup
    if (showIntro) {
        float introX = -0.45f;
        float iconX = -0.65f;
        float y = 0.3f;

        drawText(introX, y, "Welcome to Egg Catcher!");
        y -= 0.12f;

        drawEggIcon(iconX, y, NORMAL);
        drawText(introX, y, "Normal: +1 Point");
        y -= 0.07f;

        drawEggIcon(iconX, y, GOLDEN);
        drawText(introX, y, "Golden: +5 Points");
        y -= 0.07f;

        drawEggIcon(iconX, y, ROTTEN);
        drawText(introX, y, "Rotten: -3 Points");
        y -= 0.07f;

        drawIceCube(iconX, y); // Frozen icon
        drawText(introX, y, "Frozen: Slows Time");
        y -= 0.07f;

        drawBombShape(iconX, y); // Bomb icon
        drawText(introX, y, "Bomb: -1 Life");
        y -= 0.07f;

        drawRainbowStar(iconX, y); // Rainbow icon
        drawText(introX, y, "Rainbow: Random Effect");
        y -= 0.07f;

        drawBigBasketIcon(iconX, y); // BIG icon
        drawText(introX, y, "Big: Wider Basket");
        y -= 0.07f;

        drawSmallBasketIcon(iconX, y); // SMALL icon
        drawText(introX, y, "Small: Narrower Basket");
        y -= 0.07f;

        drawHeartShape(iconX, y); // Heart icon
        drawText(introX, y, "Heart: +1 Life");
        y -= 0.07f;

        glColor3f(1.0f, 1.0f, 1.0f); // White
        drawText(introX, y, "Press SPACE to start");
    }

    glutSwapBuffers();
}

// Update game state
void update(int value) {
    if (gameOver || showIntro) {
        glutTimerFunc(30, update, 0);
        return;
    }

    // Handle frozen effect
    if (frozenTimer > 0) {
        frozenTimer--;
        eggSpeed = 0.01f;
    } else {
        eggSpeed = std::min(0.05f, 0.02f + score * 0.001f);
    }

    // Handle basket size timer
    if (basketSizeTimer > 0) {
        basketSizeTimer--;
        if (basketSizeTimer == 0)
            basketWidth = originalBasketWidth;
    }

    for (auto& e : eggs) {
        e.y -= eggSpeed;

        float dx = e.x - basketX;
        float dy = e.y - (-0.9f + basketHeight / 2);
        float distance = sqrt(dx * dx + dy * dy);
        float catchRadius = eggRadius + basketWidth / 2;

        if (!e.caught && distance < catchRadius) {
            e.caught = true;

            // Handle egg effects
            switch (e.type) {
                case NORMAL: score++;  Beep(1000,100); break;
                case GOLDEN: score += 5; Beep(1500,200); break;
                case ROTTEN: score = std::max(0, score - 3); Beep(600,200); break;
                case FROZEN: frozenTimer = 150;  Beep(800,150); break;
                case BOMB:
                    lives--;
                    Beep(400,400);
                    if (lives <= 0) gameOver = true;
                    break;
                case RAINBOW: {
                    EggType randomType;
                    int r = rand() % 8;
                    switch (r) {
                        case 0: randomType = NORMAL; break;
                        case 1: randomType = GOLDEN; break;
                        case 2: randomType = ROTTEN; break;
                        case 3: randomType = FROZEN; break;
                        case 4: randomType = BOMB; break;
                        case 5: randomType = BIG; break;
                        case 6: randomType = SMALL; break;
                        case 7: randomType = HEART; break;
                    }





                    switch (randomType) {
                        case NORMAL: score++; Beep(1000,100); break;
                        case GOLDEN: score += 5; Beep(1500,200); break;
                        case ROTTEN: score = std::max(0, score - 3); Beep(600,200); break;
                        case FROZEN: frozenTimer = 150;  Beep(800,150); break;
                        case BOMB:
                            lives--;
                            Beep(400,400);
                            if (lives <= 0) gameOver = true;
                            break;
                        case BIG:
                            basketWidth = originalBasketWidth * 1.5f;
                            basketSizeTimer = 300;
                            Beep(1200,200);
                            break;
                        case SMALL:
                            basketWidth = originalBasketWidth * 0.6f;
                            basketSizeTimer = 300;
                            Beep(800,200);
                            break;
                        case HEART:
                            lives++;
                            Beep(1600,150);
                            break;
                    }
                    break;
                }
                case BIG:
                    basketWidth = originalBasketWidth * 1.5f;
                    basketSizeTimer = 300;
                    Beep(1200,200);
                    break;
                case SMALL:
                    basketWidth = originalBasketWidth * 0.6f;
                    basketSizeTimer = 300;
                    Beep(800,200);
                    break;
                case HEART:
                    lives++;
                    Beep(1600,150);
                    break;
            }
            // Update highest score
            if (score > highestScore) highestScore = score;
            break;
        }

        // Missed egg logic
            if (!e.caught && e.y < -1.0f) {
                e.caught = true;
                if (e.type != ROTTEN && e.type != BOMB && e.type != RAINBOW && e.type != HEART && e.type != FROZEN && e.type != SMALL && e.type != BIG) {
                    lives--;
                    if (lives <= 0) gameOver = true;
                }
            }
    }

    // Remove processed eggs
    eggs.erase(std::remove_if(eggs.begin(), eggs.end(),
                [](Egg& e){ return e.caught; }),
                eggs.end());

    // Spawn new egg occasionally
    if (rand() % 50 == 0) spawnEgg();

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

// Basket movement
void moveBasket(int value) {
    if (gameOver || showIntro) return;

    if (moveLeft) basketX -= step;
    if (moveRight) basketX += step;

    // Clamp basket within screen bounds
    if (basketX < -1.0f + basketWidth / 2) basketX = -1.0f + basketWidth / 2;
    if (basketX > 1.0f - basketWidth / 2) basketX = 1.0f - basketWidth / 2;

    glutPostRedisplay();
    glutTimerFunc(30, moveBasket, 0);
}

// Handle arrow key press
void handleKeyPress(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT) moveLeft = true;
    if (key == GLUT_KEY_RIGHT) moveRight = true;
}

// Handle arrow key release
void handleKeyRelease(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT) moveLeft = false;
    if (key == GLUT_KEY_RIGHT) moveRight = false;
}

// Handle normal key press
void handleNormalKey(unsigned char key, int x, int y) {
    if (gameOver && (key == 'r' || key == 'R')) {
        // Reset game state
        eggs.clear();
        score = 0;
        lives = 3;
        gameOver = false;
        showIntro = true;
        moveLeft = false;
        moveRight = false;
        basketWidth = originalBasketWidth;
        frozenTimer = 0;
        basketSizeTimer = 0;
        glutPostRedisplay();
    }

    // Start game from intro
    if (showIntro && key == ' ') {
        showIntro = false;
        glutTimerFunc(30, moveBasket, 0);
    }
}

// Main function
int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Egg Catcher Game");

    glutDisplayFunc(display);
    glutSpecialFunc(handleKeyPress);
    glutSpecialUpFunc(handleKeyRelease);
    glutKeyboardFunc(handleNormalKey);
    glutTimerFunc(30, update, 0);
    glutTimerFunc(30, moveBasket, 0);

    glutMainLoop();
    return 0;
}
