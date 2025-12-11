#include <GL/freeglut.h>

// Flag dimensions
int width = 600, height = 360;

// Circle properties
int xc = 260, yc = 180, r = 108;

// Function to draw the green background using QUADS
void drawFlagBackground() {
    glColor3f(0.0, 0.4, 0.0); // Deep green

    glBegin(GL_QUADS); // Rectangle for flag
    glVertex2i(0, 0);
    glVertex2i(width, 0);
    glVertex2i(width, height);
    glVertex2i(0, height);
    glEnd();
}

// Draw FILLED red circle using midpoint + scanlines
void drawFilledCircle() {
    glColor3f(0.8, 0.0, 0.0); // Red Color

    int x = 0, y = r;
    int p = 1 - r;

    glBegin(GL_POINTS);

    while (x <= y) {

        // Upper & lower scanlines for region using symmetry
        for (int i = xc - x; i <= xc + x; i++) {
            glVertex2i(i, yc + y);
            glVertex2i(i, yc - y);
        }

        for (int i = xc - y; i <= xc + y; i++) {
            glVertex2i(i, yc + x);
            glVertex2i(i, yc - x);
        }

        // Midpoint decision
        x++;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y--;
            p += 2 * (x - y) + 1;
        }
    }

    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    drawFlagBackground();  // QUADS
    drawFilledCircle();    // Filled Red Circle

    glFlush();
}

void init() {
    glClearColor(1, 1, 1, 1);
    gluOrtho2D(0, width, 0, height);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(width, height);
    glutCreateWindow("Bangladesh Flag Using QUADS & Filled Midpoint Circle Algorithm");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
