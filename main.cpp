
#include <GL/glut.h>
#include <vector>
#include <cmath>
#include <string>
#include <cstdlib>

using namespace std;

struct Bullet
{
    float x, y;
};

vector<Bullet> bullets;

float gunX = 400;
float enemyX = 400;
float enemySpeed = 2.5;

float birdX = 400;
float birdY = 515;

int score = 0;
int cryingTimer = 0;
int frame = 0;

bool gameOver = false;
bool winner = false;
bool crying = false;
bool birdMode = false;

const float PI = 3.14159;

// Circle Function
void circle(float x, float y, float r)
{
    glBegin(GL_POLYGON);

    for (int i = 0; i < 360; i++)
    {
        float a = i * PI / 180;

        glVertex2f(
            x + cos(a) * r,
            y + sin(a) * r
        );
    }

    glEnd();
}

// Text Function
void drawText(float x, float y, string s)
{
    glRasterPos2f(x, y);

    for (char c : s)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, c);
}

// Background
void drawBackground()
{
    // Sky
    glBegin(GL_QUADS);

        glColor3f(0.3, 0.65, 0.9);
        glVertex2f(0, 0);
        glVertex2f(800, 0);

        glColor3f(0.65, 0.85, 1.0);
        glVertex2f(800, 600);
        glVertex2f(0, 600);

    glEnd();

    // Sun
    glColor3f(1, 0.85, 0.1);
    circle(700, 520, 35);

    // Clouds
    glColor3f(1, 1, 1);

    circle(120, 500, 25);
    circle(150, 510, 30);
    circle(180, 500, 25);

    circle(420, 510, 25);
    circle(450, 520, 30);
    circle(480, 510, 25);

    // Ground
    glColor3f(0.2, 0.55, 0.2);

    glBegin(GL_QUADS);

        glVertex2f(0, 0);
        glVertex2f(800, 0);
        glVertex2f(800, 45);
        glVertex2f(0, 45);

    glEnd();

    // Platform
    glColor3f(0.5, 0.4, 0.3);

    glBegin(GL_QUADS);

        glVertex2f(0, 300);
        glVertex2f(800, 300);
        glVertex2f(800, 310);
        glVertex2f(0, 310);

    glEnd();
}

// Draw Gun
void drawGun()
{
    // Gun Body
    glColor3f(0.25, 0.25, 0.3);

    glBegin(GL_QUADS);

        glVertex2f(gunX - 30, 65);
        glVertex2f(gunX + 30, 65);
        glVertex2f(gunX + 30, 115);
        glVertex2f(gunX - 30, 115);

    glEnd();

    // Barrel
    glColor3f(0.1, 0.1, 0.12);

    glBegin(GL_QUADS);

        glVertex2f(gunX - 9, 110);
        glVertex2f(gunX + 9, 110);
        glVertex2f(gunX + 9, 175);
        glVertex2f(gunX - 9, 175);

    glEnd();

    // Handle
    glColor3f(0.45, 0.2, 0.1);

    glBegin(GL_QUADS);

        glVertex2f(gunX - 15, 65);
        glVertex2f(gunX + 15, 65);
        glVertex2f(gunX + 10, 35);
        glVertex2f(gunX - 10, 35);

    glEnd();

    // Barrel Opening
    glColor3f(0.02, 0.02, 0.02);
    circle(gunX, 175, 8);
}

// Draw Human
void drawEnemy()
{
    // Legs
    glColor3f(0.1, 0.1, 0.4);

    glLineWidth(10);

    glBegin(GL_LINES);

        glVertex2f(enemyX - 8, 425);
        glVertex2f(enemyX - 20, 390);

        glVertex2f(enemyX + 8, 425);
        glVertex2f(enemyX + 20, 390);

    glEnd();

    // Shoes
    glColor3f(0.1, 0.1, 0.1);

    glLineWidth(9);

    glBegin(GL_LINES);

        glVertex2f(enemyX - 20, 390);
        glVertex2f(enemyX - 32, 390);

        glVertex2f(enemyX + 20, 390);
        glVertex2f(enemyX + 32, 390);

    glEnd();

    // Body
    glColor3f(0.95, 0.2, 0.15);

    glBegin(GL_QUADS);

        glVertex2f(enemyX - 22, 425);
        glVertex2f(enemyX + 22, 425);
        glVertex2f(enemyX + 22, 480);
        glVertex2f(enemyX - 22, 480);

    glEnd();

    // Arms
    glColor3f(1.0, 0.75, 0.55);

    glLineWidth(9);

    glBegin(GL_LINES);

        glVertex2f(enemyX - 20, 470);
        glVertex2f(enemyX - 40, 445);

        glVertex2f(enemyX + 20, 470);
        glVertex2f(enemyX + 40, 445);

    glEnd();

    // Neck
    glColor3f(1.0, 0.75, 0.55);

    glBegin(GL_QUADS);

        glVertex2f(enemyX - 7, 475);
        glVertex2f(enemyX + 7, 475);
        glVertex2f(enemyX + 7, 495);
        glVertex2f(enemyX - 7, 495);

    glEnd();

    // Head
    glColor3f(1.0, 0.75, 0.55);
    circle(enemyX, 515, 22);

    // Hair
    glColor3f(0.12, 0.08, 0.05);

    glBegin(GL_POLYGON);

        glVertex2f(enemyX - 22, 515);
        glVertex2f(enemyX - 20, 535);
        glVertex2f(enemyX - 5, 542);
        glVertex2f(enemyX + 15, 537);
        glVertex2f(enemyX + 23, 520);
        glVertex2f(enemyX + 10, 526);
        glVertex2f(enemyX - 5, 530);

    glEnd();

    // Eyes
    glColor3f(0, 0, 0);

    circle(enemyX - 8, 515, 2);
    circle(enemyX + 8, 515, 2);

    if (crying)
    {
        // Tears
        glColor3f(0, 0.5, 1);

        circle(enemyX - 12, 505, 4);
        circle(enemyX + 12, 505, 4);

        glLineWidth(4);

        glBegin(GL_LINES);

            glVertex2f(enemyX - 12, 500);
            glVertex2f(enemyX - 12, 488);

            glVertex2f(enemyX + 12, 500);
            glVertex2f(enemyX + 12, 488);

        glEnd();

        // Sad Mouth
        glColor3f(0, 0, 0);

        glBegin(GL_LINE_STRIP);

            for (int i = 0; i <= 20; i++)
            {
                float x = -7 + i * 0.7;
                float y = 498 - 0.06 * (x * x);

                glVertex2f(enemyX + x, y);
            }

        glEnd();
    }
    else
    {
        // Normal Mouth
        glColor3f(0, 0, 0);

        glBegin(GL_LINES);

            glVertex2f(enemyX - 5, 504);
            glVertex2f(enemyX + 5, 504);

        glEnd();
    }

    glLineWidth(1);
}

// Draw Crying Bird
void drawBird()
{
    // Bird Body
    glColor3f(0.15, 0.55, 0.95);
    circle(birdX, birdY, 25);

    // Bird Head
    glColor3f(0.2, 0.65, 1.0);
    circle(birdX + 18, birdY + 15, 18);

    // Wing Animation
    float wing = sin(frame * 0.3) * 15;

    glColor3f(0.05, 0.35, 0.8);

    glBegin(GL_TRIANGLES);

        glVertex2f(birdX - 5, birdY + 5);
        glVertex2f(birdX - 35, birdY + 20 + wing);
        glVertex2f(birdX - 20, birdY - 15);

    glEnd();

    // Tail
    glColor3f(0.1, 0.4, 0.8);

    glBegin(GL_TRIANGLES);

        glVertex2f(birdX - 20, birdY);
        glVertex2f(birdX - 45, birdY + 12);
        glVertex2f(birdX - 40, birdY - 12);

    glEnd();

    // Beak
    glColor3f(1.0, 0.65, 0.0);

    glBegin(GL_TRIANGLES);

        glVertex2f(birdX + 30, birdY + 15);
        glVertex2f(birdX + 48, birdY + 10);
        glVertex2f(birdX + 30, birdY + 5);

    glEnd();

    // Eye
    glColor3f(0, 0, 0);
    circle(birdX + 24, birdY + 20, 3);

    // Tears
    glColor3f(0, 0.6, 1.0);

    circle(birdX + 20, birdY + 5, 4);

    glLineWidth(3);

    glBegin(GL_LINES);

        glVertex2f(birdX + 20, birdY);
        glVertex2f(birdX + 20, birdY - 12);

    glEnd();

    // Sad Mouth
    glColor3f(0, 0, 0);

    glBegin(GL_LINES);

        glVertex2f(birdX + 27, birdY - 3);
        glVertex2f(birdX + 35, birdY - 3);

    glEnd();

    glLineWidth(1);
}

// Draw Bullets
void drawBullets()
{
    for (int i = 0; i < bullets.size(); i++)
    {
        // Bullet
        glColor3f(1, 0.1, 0);

        circle(bullets[i].x, bullets[i].y, 7);

        // Highlight
        glColor3f(1, 0.8, 0.1);

        circle(bullets[i].x, bullets[i].y, 3);
    }
}

// Restart Game
void restartGame()
{
    bullets.clear();

    gunX = 400;
    enemyX = 400;

    enemySpeed = 2.5;

    birdX = 400;
    birdY = 515;

    score = 0;
    frame = 0;
    cryingTimer = 0;

    gameOver = false;
    winner = false;
    crying = false;
    birdMode = false;
}

// Display
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawBackground();

    // Show Human or Bird
    if (birdMode)
    {
        drawBird();
    }
    else
    {
        drawEnemy();
    }

    drawGun();

    drawBullets();

    // Title
    glColor3f(0.05, 0.05, 0.1);

    drawText(20, 570, "2D SHOOTING GAME");

    drawText(650, 570, "Score: " + to_string(score));

    drawText(20, 20, "LEFT / RIGHT: MOVE GUN");

    drawText(20, 45, "SPACE: SHOOT");

    // Winner
    if (winner)
    {
        glColor3f(0, 0.5, 0);

        drawText(350, 350, "YOU WIN!");

        glColor3f(0, 0, 0);

        drawText(310, 315, "Press R to Restart");
    }

    // Game Over
    if (gameOver)
    {
        glColor3f(0.8, 0, 0);

        drawText(345, 350, "GAME OVER!");

        glColor3f(0, 0, 0);

        drawText(315, 320, "Final Score: " + to_string(score));

        drawText(310, 285, "Press R to Restart");
    }

    glutSwapBuffers();
}

// Update Function
void update(int value)
{
    frame++;

    if (!gameOver && !winner)
    {
        // Bird Flying Animation
        if (birdMode)
        {
            birdX += 2.5;
            birdY += 3.5;

            // Keep Crying While Flying
            crying = true;

            // Bird escapes screen
            if (birdY > 650 || birdX > 850)
            {
                winner = true;
            }
        }
        else
        {
            // Human Movement
            enemyX += enemySpeed;

            if (enemyX > 750)
            {
                enemyX = 750;
                enemySpeed = -2.5;
            }

            if (enemyX < 50)
            {
                enemyX = 50;
                enemySpeed = 2.5;
            }

            // AI Bullet Detection
            for (int i = 0; i < bullets.size(); i++)
            {
                if (bullets[i].y > 350 &&
                    bullets[i].y < 480 &&
                    abs(bullets[i].x - enemyX) < 100)
                {
                    if (bullets[i].x < enemyX)
                        enemySpeed = 4.5;
                    else
                        enemySpeed = -4.5;
                }
            }

            // Bullet Movement and Collision
            for (int i = 0; i < bullets.size(); i++)
            {
                bullets[i].y += 9;

                // Hit Detection
                if (abs(bullets[i].x - enemyX) < 24 &&
                    bullets[i].y >= 390 &&
                    bullets[i].y <= 540)
                {
                    bullets.erase(bullets.begin() + i);

                    score++;

                    crying = true;
                    cryingTimer = 100;

                    i--;

                    enemySpeed =
                        (enemySpeed > 0) ? 2.5 : -2.5;

                    // Transform Human into Bird
                    if (score >= 10)
                    {
                        birdMode = true;

                        birdX = enemyX;
                        birdY = 515;

                        crying = true;

                        bullets.clear();

                        break;
                    }

                    continue;
                }

                // Remove old bullets
                if (bullets[i].y > 600)
                {
                    bullets.erase(bullets.begin() + i);
                    i--;
                }
            }

            // Crying Timer
            if (crying && !birdMode)
            {
                cryingTimer--;

                if (cryingTimer <= 0)
                {
                    crying = false;
                }
            }
        }
    }

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// Keyboard Function
void keyboard(unsigned char key, int x, int y)
{
    // Shoot
    if (key == ' ')
    {
        if (!gameOver && !winner && !birdMode)
        {
            Bullet b;

            b.x = gunX;
            b.y = 180;

            bullets.push_back(b);
        }
    }

    // Restart
    if (key == 'r' || key == 'R')
    {
        restartGame();
    }
}

// Special Keys
void specialKeys(int key, int x, int y)
{
    if (!gameOver && !winner && !birdMode)
    {
        if (key == GLUT_KEY_LEFT)
            gunX -= 25;

        if (key == GLUT_KEY_RIGHT)
            gunX += 25;

        if (gunX < 20)
            gunX = 20;

        if (gunX > 780)
            gunX = 780;
    }
}

// Initialization
void init()
{
    glClearColor(1, 1, 1, 1);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluOrtho2D(0, 800, 0, 600);
}

// Main Function
int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(800, 600);

    glutInitWindowPosition(100, 50);

    glutCreateWindow("2D Shooting vs AI Dodge Game");

    init();

    glutDisplayFunc(display);

    glutKeyboardFunc(keyboard);

    glutSpecialFunc(specialKeys);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
