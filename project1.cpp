// DIU CAMPUS - FINAL PERFECT VERSION WITH VISIBLE FACES
// Added simple facial features to rider & people | Rider in front of building
#include <GL/freeglut.h>
#include <cmath>
#include <vector>
#include <map>
#include <cstdlib>
#include <ctime>
const int WINDOW_WIDTH = 1600;
const int WINDOW_HEIGHT = 900;
const float PI = 3.14159f;
// Animation
float busX1 = -0.85f, busX2 = -1.2f;
float busDir1 = 1.0f, busDir2 = 1.0f;
float boat1X = 0.0f, boat2X = 0.0f;
float cloudX = 0.0f;
float windTime = 0.0f;
float sunAngle = 0.0f;
// Bicycle rider - SAFE PATH in front of building only!
float bikeX = -0.35f;
float bikeY = -0.12f; // Fixed Y - rides on grass in front of building
float bikeDir = 1.0f;
const float BIKE_MIN_X = -0.35f;
const float BIKE_MAX_X = 0.35f;
std::vector<float> birdX, birdY, birdPhase;
struct Person {
    float x, y, phase, speed, direction;
    float minX = -0.9f, maxX = 0.35f;
};
std::vector<Person> people;
std::map<char, std::vector<std::vector<int>>> charMap;
unsigned int lastTime = 0;
// =============== DRAWING FUNCTIONS ===============
void drawRect(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y); glVertex2f(x + w, y); glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}
void drawCircle(float cx, float cy, float radius, float rc, float gc, float bc, int seg = 50) {
    glColor3f(rc, gc, bc);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; i++)
        glVertex2f(cx + radius * cos(2 * PI * i / seg), cy + radius * sin(2 * PI * i / seg));
    glEnd();
}
void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}
void drawPerson(float x, float y, float phase) {
    float leg = sin(phase) * 0.3f;
    drawRect(x - 0.015f, y, 0.03f, 0.06f, 0.2f, 0.4f, 0.8f); // Body
    drawCircle(x, y + 0.07f, 0.015f, 1.0f, 0.85f, 0.7f); // Head
    // Facial features - NOW VISIBLE!
    drawCircle(x - 0.005f, y + 0.075f, 0.003f, 0.0f, 0.0f, 0.0f); // Left eye
    drawCircle(x + 0.005f, y + 0.075f, 0.003f, 0.0f, 0.0f, 0.0f); // Right eye
    drawRect(x - 0.005f, y + 0.065f, 0.01f, 0.002f, 0.0f, 0.0f, 0.0f); // Mouth
    drawRect(x - 0.015f, y - 0.03f, 0.01f, 0.04f + leg * 0.02f, 0.1f, 0.1f, 0.1f); // Legs
    drawRect(x + 0.005f, y - 0.03f, 0.01f, 0.04f - leg * 0.02f, 0.1f, 0.1f, 0.1f);
}
void drawSittingPerson(float x, float y) {
    drawRect(x - 0.015f, y, 0.03f, 0.06f, 0.8f, 0.3f, 0.3f); // Body
    drawCircle(x, y + 0.07f, 0.015f, 1.0f, 0.85f, 0.7f); // Head
    // Facial features - NOW VISIBLE!
    drawCircle(x - 0.005f, y + 0.075f, 0.003f, 0.0f, 0.0f, 0.0f); // Left eye
    drawCircle(x + 0.005f, y + 0.075f, 0.003f, 0.0f, 0.0f, 0.0f); // Right eye
    drawRect(x - 0.005f, y + 0.065f, 0.01f, 0.002f, 0.0f, 0.0f, 0.0f); // Mouth
}
void drawBicycle(float x, float y, float time) {
    float wheelPhase = time * 12.0f;
    drawCircle(x - 0.04f, y - 0.05f, 0.025f, 0.1f, 0.1f, 0.1f);
    drawCircle(x + 0.04f, y - 0.05f, 0.025f, 0.1f, 0.1f, 0.1f);
    drawRect(x - 0.05f, y - 0.03f, 0.1f, 0.06f, 0.7f, 0.2f, 0.8f);
    drawPerson(x, y + 0.02f, wheelPhase);
}
void drawBench(float x, float y) {
    drawRect(x - 0.1f, y - 0.05f, 0.2f, 0.04f, 0.6f, 0.4f, 0.2f);
    drawRect(x - 0.1f, y - 0.09f, 0.04f, 0.04f, 0.4f, 0.3f, 0.1f);
    drawRect(x + 0.06f, y - 0.09f, 0.04f, 0.04f, 0.4f, 0.3f, 0.1f);
    drawRect(x - 0.09f, y - 0.02f, 0.18f, 0.02f, 0.5f, 0.3f, 0.1f);
}
void drawText(const char* text, float x, float y, float scale, float r, float g, float b) {
    glColor3f(r, g, b);
    float curX = x;
    for (int i = 0; text[i]; i++) {
        char c = toupper(text[i]);
        if (c == ' ') { curX += scale * 6; continue; }
        auto it = charMap.find(c);
        if (it == charMap.end()) { curX += scale * 6; continue; }
        const auto& bm = it->second;
        for (int row = 0; row < 7; row++)
            for (int col = 0; col < 5; col++)
                if (bm[row][col])
                    drawRect(curX + col * scale, y - row * scale, scale * 0.8f, scale * 0.8f, r, g, b);
        curX += scale * 6;
    }
}
void drawTree(float baseX, float baseY, float time) {
    float sway = sin(time * 3.0f) * 0.03f;
    drawRect(baseX - 0.0125f, baseY, 0.025f, 0.14f, 0.38f, 0.23f, 0.08f);
    drawCircle(baseX + sway, baseY + 0.14f, 0.055f, 0.12f, 0.55f, 0.12f);
}
void drawStaticFlag(float poleX, float baseY, bool isBangladesh) {
    drawRect(poleX - 0.006f, baseY, 0.012f, 0.38f, 0.45f, 0.45f, 0.45f);
    if (isBangladesh) {
        drawRect(poleX, baseY + 0.22f, 0.13f, 0.085f, 0.0f, 0.6f, 0.28f);
        drawCircle(poleX + 0.065f, baseY + 0.2625f, 0.027f, 0.95f, 0.08f, 0.08f);
    }
    else {
        drawRect(poleX, baseY + 0.22f, 0.13f, 0.085f, 0.98f, 0.98f, 0.98f);
        drawRect(poleX + 0.015f, baseY + 0.235f, 0.10f, 0.055f, 0.0f, 0.5f, 0.25f);
        drawCircle(poleX + 0.065f, baseY + 0.2625f, 0.018f, 1.0f, 0.75f, 0.0f);
        drawText("DIU", poleX + 0.035f, baseY + 0.27f, 0.0055f, 1.0f, 1.0f, 1.0f);
    }
}
void drawWindows(float r, float g, float b) {
    for (int f = 0; f < 8; ++f)
        for (int c = 0; c < 10; ++c)
            drawRect(-0.36f + c * 0.075f, 0.0f + f * 0.072f, 0.055f, 0.048f, r, g, b);
}
// =============== DISPLAY ===============
void display() {
    if (lastTime == 0) lastTime = glutGet(GLUT_ELAPSED_TIME);
    unsigned int now = glutGet(GLUT_ELAPSED_TIME);
    float deltaTime = (now - lastTime) / 1000.0f;
    lastTime = now;
    windTime += deltaTime;
    sunAngle += deltaTime * 0.1f;
    float sinVal = sin(sunAngle);
    float dayFactor = (sinVal + 1.0f) / 2.0f;
    float sunX = cos(sunAngle) * 0.8f;
    float sunY = sinVal * 0.5f + 0.3f;
    float moonX = cos(sunAngle + PI) * 0.8f;
    float moonY = sin(sunAngle + PI) * 0.5f + 0.3f;
    cloudX += deltaTime * 0.015f;
    if (cloudX > 2.0f) cloudX = -1.5f;
    busX1 += busDir1 * 0.12f * deltaTime;
    if (busX1 > 0.15f) busDir1 = -1.0f; else if (busX1 < -0.85f) busDir1 = 1.0f;
    busX2 += busDir2 * 0.10f * deltaTime;
    if (busX2 > 0.15f) busDir2 = -1.0f; else if (busX2 < -1.2f) busDir2 = 1.0f;
    boat1X = sin(now * 0.001f) * 0.04f;
    boat2X = cos(now * 0.0012f) * 0.04f;
    // BICYCLE RIDER - RIDES ONLY IN FRONT OF BUILDING (SAFE!)
    bikeX += bikeDir * 0.07f * deltaTime;
    if (bikeX >= BIKE_MAX_X) { bikeX = BIKE_MAX_X; bikeDir = -1.0f; }
    if (bikeX <= BIKE_MIN_X) { bikeX = BIKE_MIN_X; bikeDir = 1.0f; }
    for (size_t i = 0; i < birdX.size(); ++i) {
        birdPhase[i] += deltaTime * 1.5f;
        birdX[i] += cos(birdPhase[i]) * 0.15f * deltaTime;
        birdY[i] += sin(birdPhase[i] * 2.0f) * 0.05f * deltaTime;
        if (birdX[i] > 1.2f) { birdX[i] = -1.2f; birdY[i] = 0.55f + (rand() % 50) / 200.0f; }
    }
    for (auto& p : people) {
        p.phase += deltaTime * 8.0f;
        p.x += p.direction * p.speed * deltaTime;
        if (p.x <= p.minX || p.x >= p.maxX) p.direction *= -1;
        p.x = fmax(p.minX, fmin(p.maxX, p.x));
    }
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.53f, 0.81f, 0.98f, 1.0f);
    // Clouds
    float cx = cloudX;
    drawCircle(cx - 0.6f, 0.7f, 0.08f, 1, 1, 1);
    drawCircle(cx - 0.55f, 0.72f, 0.06f, 1, 1, 1);
    drawCircle(cx - 0.58f, 0.68f, 0.05f, 1, 1, 1);
    drawCircle(cx + 0.5f, 0.75f, 0.09f, 1, 1, 1);
    drawCircle(cx + 0.55f, 0.77f, 0.07f, 1, 1, 1);
    drawCircle(cx + 0.52f, 0.73f, 0.06f, 1, 1, 1);
    // Birds
    for (size_t i = 0; i < birdX.size(); ++i)
        drawTriangle(birdX[i] - 0.015f, birdY[i], birdX[i], birdY[i] + 0.008f, birdX[i] + 0.015f, birdY[i], 0.1f, 0.1f, 0.1f);
    // Ground
    drawRect(-1.0f, -0.9f, 2.0f, 0.8f, 0.25f, 0.65f, 0.25f);
    // Lake
    float wave = sin(windTime * 3.0f) * 0.015f;
    drawRect(0.4f, -0.6f + wave, 0.6f, 0.5f, 0.18f, 0.45f, 0.75f);
    drawRect(0.45f, -0.55f + wave * 0.6f, 0.15f, 0.03f, 0.28f, 0.55f, 0.82f);
    drawRect(0.72f, -0.45f + wave * 0.8f, 0.12f, 0.025f, 0.28f, 0.55f, 0.82f);
    drawRect(0.5f, -0.3f + wave * 0.4f, 0.18f, 0.03f, 0.28f, 0.55f, 0.82f);
    drawRect(0.4f, -0.1f, 0.6f, 0.02f, 0.2f, 0.5f, 0.2f);
    // Road
    drawRect(-1.0f, -0.25f, 1.35f, 0.15f, 0.35f, 0.35f, 0.35f);
    for (int i = 0; i < 7; ++i)
        drawRect(-0.95f + i * 0.2f, -0.185f, 0.08f, 0.012f, 0.95f, 0.95f, 0.95f);
    // Benches + Sitting students
    drawBench(-0.5f, -0.4f);
    drawSittingPerson(-0.52f, -0.41f);
    drawSittingPerson(-0.48f, -0.41f);
    drawBench(0.1f, -0.5f);
    drawSittingPerson(0.08f, -0.51f);
    drawSittingPerson(0.12f, -0.51f);
    // Walking people
    for (const auto& p : people) drawPerson(p.x, p.y, p.phase);
    // Building
    drawRect(-0.4f, -0.08f, 0.8f, 0.68f, 0.97f, 0.97f, 0.97f);
    drawRect(-0.4f, 0.6f, 0.8f, 0.05f, 0.92f, 0.92f, 0.92f);
    drawWindows(0.55f, 0.7f, 0.85f);
    drawRect(-0.15f, -0.08f, 0.3f, 0.18f, 0.35f, 0.55f, 0.68f);
    drawRect(-0.38f, 0.585f, 0.76f, 0.055f, 0.98f, 0.98f, 0.98f);
    drawText("DAFFODIL INTERNATIONAL UNIVERSITY", -0.37f, 0.615f, 0.0032f, 0.0f, 0.4f, 0.15f);
    // Static Flags
    drawStaticFlag(-0.68f, -0.08f, true);
    drawStaticFlag(-0.28f, -0.08f, false);
    // BICYCLE RIDER - RIDES ONLY IN FRONT OF BUILDING (SAFE!)
    drawBicycle(bikeX, bikeY, windTime);
    // Boats
    float rx = 0.55f + boat1X;
    drawTriangle(rx, -0.38f, rx + 0.12f, -0.38f, rx + 0.06f, -0.43f, 0.75f, 0.1f, 0.1f);
    drawRect(rx + 0.01f, -0.35f, 0.1f, 0.04f, 0.92f, 0.15f, 0.15f);
    float yx = 0.75f + boat2X;
    drawTriangle(yx, -0.33f, yx + 0.12f, -0.33f, yx + 0.06f, -0.38f, 0.82f, 0.72f, 0.1f);
    drawRect(yx + 0.01f, -0.3f, 0.1f, 0.04f, 0.98f, 0.88f, 0.15f);
    // Buses
    drawRect(busX1, -0.19f, 0.22f, 0.09f, 0.97f, 0.97f, 0.97f);
    drawRect(busX1, -0.168f, 0.22f, 0.018f, 0.08f, 0.25f, 0.75f);
    drawRect(busX1 + 0.025f, -0.14f, 0.17f, 0.028f, 0.25f, 0.25f, 0.35f);
    drawCircle(busX1 + 0.045f, -0.202f, 0.018f, 0.08f, 0.08f, 0.08f);
    drawCircle(busX1 + 0.175f, -0.202f, 0.018f, 0.08f, 0.08f, 0.08f);
    drawText("STUDENT BUS", busX1 + 0.04f, -0.16f, 0.0028f, 1.0f, 1.0f, 1.0f);
    drawRect(busX2, -0.19f, 0.22f, 0.09f, 0.0f, 0.7f, 0.2f);
    drawRect(busX2, -0.168f, 0.22f, 0.018f, 0.0f, 0.5f, 0.1f);
    drawRect(busX2 + 0.025f, -0.14f, 0.17f, 0.028f, 0.9f, 0.9f, 0.9f);
    drawCircle(busX2 + 0.045f, -0.202f, 0.018f, 0.1f, 0.1f, 0.1f);
    drawCircle(busX2 + 0.175f, -0.202f, 0.018f, 0.1f, 0.1f, 0.1f);
    drawText("DIU BUS", busX2 + 0.065f, -0.16f, 0.0035f, 1.0f, 1.0f, 0.0f);
    // Trees
    float trees[][2] = { {-0.75f,-0.45f},{-0.85f,-0.55f},{-0.7f,-0.65f},{0.3f,-0.7f},{0.32f,-0.45f} };
    for (int i = 0; i < 5; ++i)
        drawTree(trees[i][0], trees[i][1], windTime + i);
    // Darkness overlay
    float darkness = 0.8f * (1.0f - dayFactor);
    glColor4f(0.0f, 0.0f, 0.0f, darkness);
    glBegin(GL_QUADS);
    glVertex2f(-1.0f, -1.0f);
    glVertex2f(1.0f, -1.0f);
    glVertex2f(1.0f, 1.0f);
    glVertex2f(-1.0f, 1.0f);
    glEnd();
    // Window lights at night
    if (dayFactor < 0.5f) {
        drawWindows(1.0f, 1.0f, 0.6f);
    }
    // Sun or Moon
    if (sinVal > 0) {
        drawCircle(sunX, sunY, 0.1f, 1.0f, 0.95f, 0.0f);
    }
    else {
        drawCircle(moonX, moonY, 0.1f, 0.9f, 0.9f, 0.95f);
    }
    glutSwapBuffers();
}
void timer(int = 0) { glutPostRedisplay(); glutTimerFunc(16, timer, 0); }
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);
}
void initCharMap() {
    charMap['A'] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1} };
    charMap['B'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} };
    charMap['D'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0} };
    charMap['E'] = { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
    charMap['F'] = { {1,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0} };
    charMap['I'] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{1,1,1,1,1} };
    charMap['L'] = { {1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,0,0,0,0},{1,1,1,1,1} };
    charMap['N'] = { {1,0,0,0,1},{1,1,0,0,1},{1,1,0,0,1},{1,0,1,0,1},{1,0,1,0,1},{1,0,0,1,1},{1,0,0,0,1} };
    charMap['O'] = { {0,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    charMap['R'] = { {1,1,1,1,0},{1,0,0,0,1},{1,0,0,0,1},{1,1,1,1,0},{1,0,1,0,0},{1,0,0,1,0},{1,0,0,0,1} };
    charMap['S'] = { {0,1,1,1,1},{1,0,0,0,0},{1,0,0,0,0},{0,1,1,1,0},{0,0,0,0,1},{0,0,0,0,1},{1,1,1,1,0} };
    charMap['T'] = { {1,1,1,1,1},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
    charMap['U'] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,1,1,0} };
    charMap['V'] = { {1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0} };
    charMap['Y'] = { {1,0,0,0,1},{1,0,0,0,1},{0,1,0,1,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0},{0,0,1,0,0} };
    charMap[' '] = { {0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0},{0,0,0,0,0} };
}
int main(int argc, char** argv) {
    srand(time(0));
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("DIU Campus - FINAL PERFECT");
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    for (int i = 0; i < 8; ++i) {
        birdX.push_back(-1.0f + (rand() % 200) / 100.0f);
        birdY.push_back(0.55f + (rand() % 30) / 100.0f);
        birdPhase.push_back(rand() % 100 / 10.0f);
    }
    people = {
        {-0.8f, -0.35f, 0, 0.04f, 1, -0.9f, 0.35f},
        {-0.6f, -0.20f, 1, 0.05f, -1, -0.9f, 0.35f},
        {-0.4f, -0.28f, 2, 0.045f, 1, -0.9f, 0.35f},
        {-0.2f, -0.15f, 3, 0.06f, -1, -0.9f, 0.35f},
        { 0.0f, -0.32f, 0, 0.04f, 1, -0.9f, 0.35f},
        { 0.2f, -0.18f, 1, 0.05f, -1, -0.9f, 0.35f},
        {-0.7f, -0.25f, 2, 0.055f, 1, -0.9f, 0.35f},
        {-0.5f, -0.30f, 3, 0.045f, -1, -0.9f, 0.35f}
    };
    initCharMap();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);
    glutMainLoop();
    return 0;
}