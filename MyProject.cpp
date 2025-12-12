// DIU CAMPUS - FINAL: BUILDING -0.10 | LIGHTS ON FULL NIGHT | 45s PHASES
#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <map>
#include <cstdlib>
#include <ctime>
#include <iostream>

const int WINDOW_WIDTH = 1600;
const int WINDOW_HEIGHT = 900;
const float PI = 3.14159f;

// ================= VARIABLES =================
// Animation Timers
float masterTime = 0.0f;
// 45s Day + 45s Night + 45s Rain = 135s Total Cycle
float cycleDuration = 135.0f;

// Movement Variables
float busX1 = -0.85f, busX2 = -1.2f;
float busDir1 = 1.0f, busDir2 = 1.0f;
float boat1X = 0.0f, boat2X = 0.0f;
float cloudX = 0.0f;
float windTime = 0.0f;

// Rain Particles
struct RainDrop {
    float x, y, speed, length;
};
std::vector<RainDrop> rainDrops;

// Birds
std::vector<float> birdX, birdY, birdPhase;

// People
struct Person {
    float x, y, phase, speed, direction;
    float minX = -0.9f, maxX = 0.35f;
};
std::vector<Person> people;

// Font Map
std::map<char, std::vector<std::vector<int>>> charMap;
unsigned int lastTime = 0;

// Helper for smooth color transitions
float lerp(float a, float b, float t) { return a + t * (b - a); }

// ================= DRAWING PRIMITIVES =================
void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b); glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h); glEnd();
}
void drawCircle(float cx, float cy, float radius, float rc, float gc, float bc, int seg = 50) {
    glColor3f(rc, gc, bc); glBegin(GL_TRIANGLE_FAN); glVertex2f(cx, cy);
    for (int i = 0; i <= seg; i++) glVertex2f(cx + radius * cos(2 * PI * i / seg), cy + radius * sin(2 * PI * i / seg)); glEnd();
}
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b) {
    glColor3f(r, g, b); glBegin(GL_TRIANGLES); glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glEnd();
}
void drawLine(float x1, float y1, float x2, float y2, float width, float r, float g, float b, float alpha) {
    glLineWidth(width); glColor4f(r, g, b, alpha); glBegin(GL_LINES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glEnd();
}

// ================= SCENE OBJECTS =================
void drawPerson(float x, float y, float phase) {
    float leg = sin(phase) * 0.3f; float arm = -sin(phase) * 0.3f;
    drawRect(x - 0.015f, y, 0.03f, 0.06f, 0.2f, 0.4f, 0.8f); drawCircle(x, y + 0.07f, 0.015f, 1.0f, 0.85f, 0.7f);
    drawCircle(x - 0.005f, y + 0.075f, 0.005f, 0.0f, 0.0f, 0.0f); drawCircle(x + 0.005f, y + 0.075f, 0.005f, 0.0f, 0.0f, 0.0f);
    drawRect(x - 0.006f, y + 0.065f, 0.012f, 0.003f, 0.0f, 0.0f, 0.0f);
    drawRect(x - 0.015f, y - 0.03f, 0.01f, 0.04f + leg * 0.02f, 0.1f, 0.1f, 0.1f); drawRect(x + 0.005f, y - 0.03f, 0.01f, 0.04f - leg * 0.02f, 0.1f, 0.1f, 0.1f);
    drawRect(x - 0.025f, y + 0.04f - arm * 0.02f, 0.01f, 0.03f, 0.1f, 0.1f, 0.1f); drawRect(x + 0.015f, y + 0.04f + arm * 0.02f, 0.01f, 0.03f, 0.1f, 0.1f, 0.1f);
}
void drawSittingPerson(float x, float y) {
    drawRect(x - 0.015f, y, 0.03f, 0.06f, 0.8f, 0.3f, 0.3f); drawCircle(x, y + 0.07f, 0.015f, 1.0f, 0.85f, 0.7f);
    drawCircle(x - 0.005f, y + 0.075f, 0.005f, 0.0f, 0.0f, 0.0f); drawCircle(x + 0.005f, y + 0.075f, 0.005f, 0.0f, 0.0f, 0.0f);
    drawRect(x - 0.006f, y + 0.065f, 0.012f, 0.003f, 0.0f, 0.0f, 0.0f);
    drawRect(x - 0.025f, y + 0.04f, 0.01f, 0.03f, 0.1f, 0.1f, 0.1f); drawRect(x + 0.015f, y + 0.04f, 0.01f, 0.03f, 0.1f, 0.1f, 0.1f);
}
void drawBench(float x, float y) {
    drawRect(x - 0.1f, y - 0.09f, 0.04f, 0.04f, 0.4f, 0.3f, 0.1f); drawRect(x + 0.06f, y - 0.09f, 0.04f, 0.04f, 0.4f, 0.3f, 0.1f);
    drawRect(x - 0.1f, y - 0.05f, 0.2f, 0.01f, 0.4f, 0.2f, 0.1f); drawRect(x - 0.1f, y - 0.04f, 0.2f, 0.04f, 0.6f, 0.4f, 0.2f);
    drawRect(x - 0.09f, y - 0.02f, 0.18f, 0.01f, 0.4f, 0.2f, 0.1f); drawRect(x - 0.09f, y - 0.01f, 0.18f, 0.02f, 0.5f, 0.3f, 0.1f);
}
void drawText(const char* text, float x, float y, float scale, float r, float g, float b) {
    glColor3f(r, g, b); float curX = x;
    for (int i = 0; text[i]; i++) {
        char c = toupper(text[i]); if (c == ' ') { curX += scale * 6; continue; }
        auto it = charMap.find(c); if (it == charMap.end()) { curX += scale * 6; continue; }
        const auto& bm = it->second;
        for (int row = 0; row < 7; row++) for (int col = 0; col < 5; col++) if (bm[row][col]) drawRect(curX + col * scale, y - row * scale, scale * 0.8f, scale * 0.8f, r, g, b);
        curX += scale * 6;
    }
}
void drawTree(float baseX, float baseY, float time) {
    drawRect(baseX - 0.015f, baseY, 0.005f, 0.14f, 0.28f, 0.13f, 0.05f); drawRect(baseX - 0.01f, baseY, 0.025f, 0.14f, 0.38f, 0.23f, 0.08f);
    drawCircle(baseX, baseY + 0.14f, 0.055f, 0.12f, 0.55f, 0.12f);
}
void drawFlag(float poleX, float baseY, bool isBangladesh, float time) {
    drawRect(poleX - 0.006f, baseY, 0.012f, 0.38f, 0.45f, 0.45f, 0.45f); float wave = sin(time * 0.5f) * 0.01f;
    if (isBangladesh) {
        glBegin(GL_QUADS); glColor3f(0.0f, 0.6f, 0.28f); glVertex2f(poleX, baseY + 0.22f + wave * 0.5f); glVertex2f(poleX + 0.13f + wave, baseY + 0.22f + wave);
        glVertex2f(poleX + 0.13f + wave, baseY + 0.305f + wave); glVertex2f(poleX, baseY + 0.305f + wave * 0.5f); glEnd();
        drawCircle(poleX + 0.065f + wave * 0.5f, baseY + 0.2625f + wave * 0.5f, 0.027f, 0.95f, 0.08f, 0.08f);
    }
    else {
        glBegin(GL_QUADS); glColor3f(0.98f, 0.98f, 0.98f); glVertex2f(poleX, baseY + 0.22f + wave * 0.5f); glVertex2f(poleX + 0.13f + wave, baseY + 0.22f + wave);
        glVertex2f(poleX + 0.13f + wave, baseY + 0.305f + wave); glVertex2f(poleX, baseY + 0.305f + wave * 0.5f); glEnd();
        drawText("DIU", poleX + 0.035f + wave * 0.5f, baseY + 0.27f + wave * 0.5f, 0.0055f, 0.0f, 0.0f, 0.0f);
    }
}
void drawWindows(float r, float g, float b) {
    float frameR = r * 0.7f; float frameG = g * 0.7f; float frameB = b * 0.7f;
    for (int f = 0; f < 8; ++f) {
        for (int c = 0; c < 10; ++c) {
            float xs = -0.36f + c * 0.075f;
            float ys = -0.02f + f * 0.072f; // Building starts at -0.10
            float xe = xs + 0.055f;
            if (!(xe < -0.15f || xs > 0.15f || ys > 0.05f)) continue; // Entrance gap
            drawRect(xs, ys, 0.055f, 0.048f, r, g, b); drawRect(xs, ys - 0.005f, 0.06f, 0.005f, frameR, frameG, frameB); drawRect(xe, ys, 0.005f, 0.048f, frameR, frameG, frameB);
        }
    }
}
void drawBoat(float x, float y, float r1, float g1, float b1, float r2, float g2, float b2) {
    glColor3f(r1, g1, b1); glBegin(GL_QUADS); glVertex2f(x - 0.02f, y); glVertex2f(x + 0.14f, y);
    glVertex2f(x + 0.12f, y - 0.05f); glVertex2f(x + 0.0f, y - 0.05f); glEnd();
    drawRect(x + 0.01f, y + 0.005f, 0.1f, 0.04f, r2, g2, b2); drawRect(x + 0.06f, y + 0.045f, 0.005f, 0.06f, 0.4f, 0.2f, 0.1f);
    drawTriangle(x + 0.065f, y + 0.045f, x + 0.065f, y + 0.105f, x + 0.105f, y + 0.075f, 1.0f, 1.0f, 1.0f);
}
void drawRealisticBus(float x, float y, float length, float height, float depth,
    float mainR, float mainG, float mainB, float roofR, float roofG, float roofB, const char* label) {
    float depthOffset = depth * 0.5f; float depthHeight = depth * 0.3f;
    glColor3f(roofR, roofG, roofB); glBegin(GL_QUADS);
    glVertex2f(x, y + height); glVertex2f(x + length, y + height);
    glVertex2f(x + length + depthOffset, y + height + depthHeight); glVertex2f(x + depthOffset, y + height + depthHeight); glEnd();
    glColor3f(mainR * 0.8f, mainG * 0.8f, mainB * 0.8f); glBegin(GL_QUADS);
    glVertex2f(x + length, y + height); glVertex2f(x + length, y);
    glVertex2f(x + length + depthOffset, y + depthHeight); glVertex2f(x + length + depthOffset, y + height + depthHeight); glEnd();
    drawRect(x, y, length, height, mainR, mainG, mainB);
    float windowY = y + height * 0.65f; float stripeY = y + height * 0.4f; float wheelY = y - height * 0.02f;
    drawRect(x + length * 0.05f, windowY, length * 0.9f, height * 0.25f, 0.25f, 0.25f, 0.35f);
    if (mainR > 0.5f) drawRect(x, stripeY, length, height * 0.15f, 0.08f, 0.25f, 0.75f); else drawRect(x, stripeY, length, height * 0.15f, 0.0f, 0.5f, 0.1f);
    drawCircle(x + length * 0.2f, wheelY, 0.02f, 0.1f, 0.1f, 0.1f); drawCircle(x + length * 0.8f, wheelY, 0.02f, 0.1f, 0.1f, 0.1f);
    drawText(label, x + length * 0.15f, stripeY + 0.01f, 0.003f, 1.0f, 1.0f, 1.0f);
}
void drawRain() {
    for (const auto& r : rainDrops) {
        drawLine(r.x, r.y, r.x - 0.02f, r.y - r.length, 1.5f, 0.7f, 0.7f, 0.8f, 0.6f);
    }
}

// =============== DISPLAY ===============
void display() {
    if (lastTime == 0) lastTime = glutGet(GLUT_ELAPSED_TIME);
    unsigned int now = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = (now - lastTime) / 1000.0f;
    lastTime = now;

    masterTime += deltaTime;
    if (masterTime >= cycleDuration) masterTime = 0.0f;

    int currentPhase = 0; // 0=Day, 1=Night, 2=Rain
    float phaseTime = 0.0f;

    if (masterTime < 45.0f) { currentPhase = 0; phaseTime = masterTime / 45.0f; }
    else if (masterTime < 90.0f) { currentPhase = 1; phaseTime = (masterTime - 45.0f) / 45.0f; }
    else { currentPhase = 2; phaseTime = (masterTime - 90.0f) / 45.0f; }

    bool isMoving = (currentPhase != 2);

    // *** SKY COLOR & LIGHTING ***
    float skyR, skyG, skyB;
    if (currentPhase == 0) { // DAY
        if (phaseTime < 0.2f) { skyR = lerp(0.8f, 0.53f, phaseTime / 0.2f); skyG = lerp(0.4f, 0.81f, phaseTime / 0.2f); skyB = lerp(0.2f, 0.98f, phaseTime / 0.2f); }
        else if (phaseTime > 0.8f) { float t = (phaseTime - 0.8f) / 0.2f; skyR = lerp(0.53f, 0.8f, t); skyG = lerp(0.81f, 0.4f, t); skyB = lerp(0.98f, 0.2f, t); }
        else { skyR = 0.53f; skyG = 0.81f; skyB = 0.98f; }
    }
    else if (currentPhase == 1) { // NIGHT
        if (phaseTime < 0.7f) {
            skyR = 0.02f; skyG = 0.02f; skyB = 0.15f;
        }
        else {
            float t = (phaseTime - 0.7f) / 0.3f;
            skyR = lerp(0.02f, 0.45f, t); skyG = lerp(0.02f, 0.45f, t); skyB = lerp(0.15f, 0.5f, t);
        }
    }
    else { // RAIN
        skyR = 0.45f; skyG = 0.45f; skyB = 0.5f;
    }
    glClearColor(skyR, skyG, skyB, 1.0f); glClear(GL_COLOR_BUFFER_BIT);

    // *** CELESTIAL OBJECTS ***
    if (currentPhase == 0) { // Sun
        float angle = phaseTime * PI;
        float sunX = cos(angle + PI) * 0.9f;
        float sunY = sin(angle) * 0.9f - 0.2f;
        drawCircle(sunX, sunY, 0.1f, 1.0f, 1.0f, 0.0f);
    }
    else if (currentPhase == 1) { // Moon
        float angle = phaseTime * PI;
        float moonX = cos(angle + PI) * 0.9f;
        float moonY = sin(angle) * 0.9f - 0.2f;
        drawCircle(moonX, moonY, 0.09f, 0.9f, 0.9f, 0.95f);
    }

    // *** UPDATES ***
    windTime += deltaTime;
    cloudX += deltaTime * 0.015f; if (cloudX > 2.0f) cloudX = -1.5f;

    if (isMoving) {
        busX1 += busDir1 * 0.12f * deltaTime; if (busX1 > 0.15f) busDir1 = -1.0f; else if (busX1 < -0.85f) busDir1 = 1.0f;
        busX2 += busDir2 * 0.10f * deltaTime; if (busX2 > 0.15f) busDir2 = -1.0f; else if (busX2 < -1.2f) busDir2 = 1.0f;
        boat1X = sin(masterTime * 1.0f) * 0.04f; boat2X = cos(masterTime * 1.2f) * 0.04f;
        for (size_t i = 0; i < birdX.size(); ++i) { birdPhase[i] += deltaTime * 1.5f; birdX[i] += cos(birdPhase[i]) * 0.15f * deltaTime; birdY[i] += sin(birdPhase[i] * 2.0f) * 0.05f * deltaTime; if (birdX[i] > 1.2f) { birdX[i] = -1.2f; birdY[i] = 0.55f + (rand() % 50) / 200.0f; } }
        for (auto& p : people) { p.phase += deltaTime * 8.0f; p.x += p.direction * p.speed * deltaTime; if (p.x <= p.minX || p.x >= p.maxX) p.direction *= -1; p.x = fmax(p.minX, fmin(p.maxX, p.x)); }
    }
    else {
        for (auto& r : rainDrops) {
            r.y -= r.speed * deltaTime;
            r.x -= r.speed * 0.2f * deltaTime;
            if (r.y < -1.0f) { r.y = 1.0f; r.x = -1.5f + (rand() % 300) / 100.0f; }
        }
    }

    // *** DRAW SCENE ***
    float cx = cloudX;
    float cR = (currentPhase == 2) ? 0.6f : 1.0f;
    drawCircle(cx - 0.6f, 0.7f, 0.08f, cR, cR, cR); drawCircle(cx - 0.55f, 0.72f, 0.06f, cR, cR, cR); drawCircle(cx - 0.58f, 0.68f, 0.05f, cR, cR, cR);
    drawCircle(cx + 0.5f, 0.75f, 0.09f, cR, cR, cR); drawCircle(cx + 0.55f, 0.77f, 0.07f, cR, cR, cR); drawCircle(cx + 0.52f, 0.73f, 0.06f, cR, cR, cR);

    if (currentPhase != 2) {
        for (size_t i = 0; i < birdX.size(); ++i) drawTriangle(birdX[i] - 0.015f, birdY[i], birdX[i], birdY[i] + 0.008f, birdX[i] + 0.015f, birdY[i], 0.1f, 0.1f, 0.1f);
    }

    drawRect(-1.0f, -0.9f, 2.0f, 0.8f, 0.25f, 0.65f, 0.25f);
    drawRect(0.4f, -0.6f, 0.6f, 0.5f, 0.18f, 0.45f, 0.75f); drawRect(0.45f, -0.55f, 0.15f, 0.03f, 0.28f, 0.55f, 0.82f); drawRect(0.72f, -0.45f, 0.12f, 0.025f, 0.28f, 0.55f, 0.82f); drawRect(0.5f, -0.3f, 0.18f, 0.03f, 0.28f, 0.55f, 0.82f);
    drawRect(0.4f, -0.1f, 0.6f, 0.02f, 0.2f, 0.5f, 0.2f); drawRect(-1.0f, -0.25f, 1.35f, 0.15f, 0.35f, 0.35f, 0.35f);
    for (int i = 0; i < 7; ++i) drawRect(-0.95f + i * 0.2f, -0.185f, 0.08f, 0.012f, 0.95f, 0.95f, 0.95f);

    drawBench(-0.5f, -0.4f); drawSittingPerson(-0.52f, -0.41f); drawSittingPerson(-0.48f, -0.41f);
    drawBench(0.1f, -0.5f); drawSittingPerson(0.08f, -0.51f); drawSittingPerson(0.12f, -0.51f);

    for (const auto& p : people) drawPerson(p.x, p.y, p.phase);

    // **BUILDING AT -0.10**
    drawRect(-0.41f, -0.11f, 0.01f, 0.69f, 0.7f, 0.7f, 0.7f); // Side
    drawRect(-0.4f, -0.10f, 0.8f, 0.68f, 0.97f, 0.97f, 0.97f); // Main
    drawRect(-0.4f, 0.58f, 0.8f, 0.05f, 0.92f, 0.92f, 0.92f); // Top Band
    glBegin(GL_QUADS); glColor3f(0.85f, 0.85f, 0.85f); glVertex2f(-0.4f, 0.63f); glVertex2f(0.4f, 0.63f); glVertex2f(0.39f, 0.64f); glVertex2f(-0.41f, 0.64f); glEnd(); // Roof

    // **FIXED: Windows light up BRIGHT GOLDEN YELLOW (1.0, 0.9, 0.2) whole Night & Rain phase**
    if (currentPhase == 1 || currentPhase == 2)
        drawWindows(1.0f, 0.9f, 0.2f); // Bright Warm Light
    else
        drawWindows(0.55f, 0.7f, 0.85f); // Cool Day Blue

    drawRect(-0.15f, -0.10f, 0.3f, 0.18f, 0.35f, 0.55f, 0.68f); // Entrance
    drawRect(-0.38f, 0.565f, 0.76f, 0.055f, 0.98f, 0.98f, 0.98f); // Sign
    drawText("DAFFODIL INTERNATIONAL UNIVERSITY", -0.37f, 0.595f, 0.0032f, 0.0f, 0.4f, 0.15f);
    drawFlag(-0.68f, -0.10f, true, windTime); drawFlag(-0.52f, -0.10f, false, windTime);

    drawBoat(0.55f + boat1X, -0.38f, 0.75f, 0.1f, 0.1f, 0.92f, 0.15f, 0.15f);
    drawBoat(0.75f + boat2X, -0.33f, 0.82f, 0.72f, 0.1f, 0.98f, 0.88f, 0.15f);

    float busY = -0.18f; float busL = 0.22f; float busH = 0.09f; float busD = 0.04f;
    drawRealisticBus(busX1, busY, busL, busH, busD, 0.97f, 0.97f, 0.97f, 0.8f, 0.8f, 0.8f, "STUDENT BUS");
    drawRealisticBus(busX2, busY, busL, busH, busD, 0.0f, 0.7f, 0.2f, 0.0f, 0.5f, 0.1f, "DIU BUS");
    float trees[][2] = { {-0.75f,-0.45f},{-0.85f,-0.55f},{-0.7f,-0.65f},{0.3f,-0.7f},{0.32f,-0.45f} }; for (int i = 0; i < 5; ++i) drawTree(trees[i][0], trees[i][1], windTime + i);

    // Night Darkness Logic
    if (currentPhase == 1) {
        float darkness = 0.0f;
        if (phaseTime < 0.5f) darkness = lerp(0.0f, 0.85f, phaseTime / 0.5f);
        else if (phaseTime < 0.7f) darkness = 0.85f;
        else darkness = lerp(0.85f, 0.0f, (phaseTime - 0.7f) / 0.3f);
        glColor4f(0.0f, 0.0f, 0.1f, darkness);
        glBegin(GL_QUADS); glVertex2f(-1.0f, -1.0f); glVertex2f(1.0f, -1.0f); glVertex2f(1.0f, 1.0f); glVertex2f(-1.0f, 1.0f); glEnd();
    }
    // Rain Overlay
    if (currentPhase == 2) {
        drawRain();
    }

    glutSwapBuffers();
}
void timer(int = 0) { glutPostRedisplay(); glutTimerFunc(16, timer, 0); }
void reshape(int w, int h) { glViewport(0, 0, w, h); glMatrixMode(GL_PROJECTION); glLoadIdentity(); glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0); glMatrixMode(GL_MODELVIEW); }
void initCharMap() {
    charMap['A'] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} }; charMap['B'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} };
    charMap['D'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} }; charMap['E'] = { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
    charMap['F'] = { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0} }; charMap['I'] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{1,1,1,1,1} };
    charMap['L'] = { {1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} }; charMap['N'] = { {1,0,0,0,1},{1,1,0,0,1},{1,1,0,0,1},{1,0,1,0,1},{1,0,1,0,1},{1,0,0,1,1},{1,0,0,0,1} };
    charMap['O'] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} }; charMap['R'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1} };
    charMap['S'] = { {0,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,1,0},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,0} }; charMap['T'] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
    charMap['U'] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} }; charMap['V'] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0} };
    charMap['Y'] = { {1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} }; charMap[' '] = { {0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0} };
}
int main(int argc, char** argv) {
    srand(time(0)); glutInit(&argc, argv); glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB); glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT); glutCreateWindow("DIU Campus - FINAL 45s TRANSITIONS");
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Init Rain
    for (int i = 0; i < 200; ++i) {
        rainDrops.push_back({ -1.5f + (rand() % 300) / 100.0f, 1.0f + (rand() % 100) / 100.0f, 1.0f + (rand() % 50) / 100.0f, 0.05f + (rand() % 5) / 100.0f });
    }
    for (int i = 0; i < 8; ++i) { birdX.push_back(-1.0f + (rand() % 200) / 100.0f); birdY.push_back(0.55f + (rand() % 30) / 100.0f); birdPhase.push_back(rand() % 100 / 10.0f); }
    people = { {-0.8f,-0.35f,0,0.04f,1},{-0.6f,-0.20f,1,0.05f,-1},{-0.4f,-0.28f,2,0.045f,1},{-0.2f,-0.15f,3,0.06f,-1}, {0.0f,-0.32f,0,0.04f,1},{0.2f,-0.18f,1,0.05f,-1},{-0.7f,-0.25f,2,0.055f,1},{-0.5f,-0.30f,3,0.045f,-1} };
    initCharMap(); glutDisplayFunc(display); glutReshapeFunc(reshape); glutTimerFunc(0, timer, 0); glutMainLoop();
    return 0;
}