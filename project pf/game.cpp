// ============================================================
 RUSH HOUR - Programming Fundamentals Project
// Student Name: MUHAMMAD RAYAAN KHAN
// Student ID: 260201099
// Section: CS-07-B
// Institute of Space Technology, Islamabad
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  Read the comments carefully – every section is explained.
// ============================================================

#include "util.h"    // drawing helpers (DrawCircle, DrawSquare, etc.)
#include <iostream>  // for cout / cin
#include <string>    // for string
#include <cmath>     // for cos, sin, sqrt, etc.

using namespace std;


// ============================================================
//  GLOBAL VARIABLES
//  Variables declared here are accessible from every function.
//  Think of them as the "memory" of your game.
// ============================================================

// Position of the player's car (x = horizontal, y = vertical).
// (0, 0) is the bottom-left corner of the window.
int carX = 400;
int carY = 400;

// The player's score (increases as the game progresses).
int score = 0;

// Controls which direction the demo car is moving.
// true  -> moving left
// false -> moving right
bool movingLeft = true;


// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  You do NOT need to change this function.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// ============================================================
//  drawCar
//
//  Draws the player's car as a white square at (carX, carY).
//  To change the car's appearance, modify what's inside here.
// ============================================================
void drawCar() {
    DrawSquare(carX, carY, 20, colors[WHITE]);
}


// ============================================================
//  moveDemoCar
//
//  Automatically bounces the car left and right across the
//  screen to demonstrate the Timer function.
//  This is just an example – you can replace it with your
//  own movement logic.
// ============================================================
void moveDemoCar() {
    if (movingLeft) {
        carX -= 10;             // move left by 10 pixels
        if (carX < 100) {
            movingLeft = false; // reverse direction at the left edge
        }
    } else {
        carX += 10;             // move right by 10 pixels
        if (carX > 900) {
            movingLeft = true;  // reverse direction at the right edge
        }
    }
}


// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen.
//
//  ORDER MATTERS: things drawn later appear on top of things
//  drawn earlier (like layers of paper).
//
//  To add new objects, call drawing functions from util.h here.
// ============================================================
void GameDisplay() {

    // --- Set background color (Red, Green, Blue, Alpha) ---
    // All values are between 0.0 (dark) and 1.0 (bright).
    // Currently set to solid black.
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);   // apply the background color

    // --- Draw game objects ---

    // A red square near the bottom center (x=400, y=20, size=40)
    DrawSquare(400, 20, 40, colors[RED]);

    // A green square in the middle area
    DrawSquare(250, 250, 20, colors[GREEN]);

    // Display the player's score in the top-left area
    DrawString(50, 800, "Score = " + Num2Str(score), colors[MISTY_ROSE]);

    // A triangle: three corner points, then a color
    DrawTriangle(300, 450,   // vertex 1 (x1, y1)
                 340, 450,   // vertex 2 (x2, y2)
                 320, 490,   // vertex 3 (x3, y3)
                 colors[MISTY_ROSE]);

    // A vertical line from (550, 50) to (550, 480) with thickness 10
    DrawLine(550, 50, 550, 480, 10, colors[MISTY_ROSE]);

    // Three red circles in a row (like traffic lights or lives)
    DrawCircle(50, 670, 10, colors[RED]);
    DrawCircle(70, 670, 10, colors[RED]);
    DrawCircle(90, 670, 10, colors[RED]);

    // Some rounded rectangles – (x, y, width, height, color, corner_radius)
    DrawRoundRect(500, 200,  50, 100, colors[DARK_SEA_GREEN],   70);
    DrawRoundRect(100, 200, 100,  50, colors[DARK_OLIVE_GREEN],  20);
    DrawRoundRect(100, 100,  50, 100, colors[DARK_OLIVE_GREEN],  30);
    DrawRoundRect(200, 100, 100,  50, colors[LIME_GREEN],        40);
    DrawRoundRect(350, 100, 100,  50, colors[LIME_GREEN],        20);

    // Draw the player's car
    drawCar();

    // Show everything on screen (do not remove this line)
    glutSwapBuffers();
}


// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed.
//
//  key  -> which key was pressed (e.g. GLUT_KEY_LEFT)
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void NonPrintableKeys(int key, int x, int y) {

    if (key == GLUT_KEY_LEFT) {
        carX -= 10;         // move car left
    }
    else if (key == GLUT_KEY_RIGHT) {
        carX += 10;         // move car right
    }
    else if (key == GLUT_KEY_UP) {
        carY += 10;         // move car up
    }
    else if (key == GLUT_KEY_DOWN) {
        carY -= 10;         // move car down
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed.
//
//  key  -> ASCII code of the key pressed
//  x, y -> mouse position when the key was pressed (pixels)
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {

    // Press Escape (ASCII 27) to close the game
    if (key == 27) {
        exit(0);
    }

    // Press 'b' or 'B' to place a bomb (placeholder – add your logic here)
    if (key == 'b' || key == 'B') {
        cout << "Bomb placed at (" << carX << ", " << carY << ")" << endl;
    }

    glutPostRedisplay();    // redraw the screen after the key press
}


// ============================================================
//  Timer
//
//  Called automatically at a regular interval (every 100 ms
//  by default, which is about 10 times per second).
//
//  Use this function to:
//    - Move objects automatically
//    - Check for collisions
//    - Update the score
//    - Spawn enemies
//
//  Do NOT remove the glutTimerFunc call at the bottom –
//  it schedules the next Timer call.
// ============================================================
void Timer(int unused) {

    // Move the demo car back and forth automatically
    moveDemoCar();

    // Schedule the next Timer call (100 ms = 0.1 seconds from now)
    glutTimerFunc(100, Timer, 0);

    glutPostRedisplay();    // redraw the screen after each timer tick
}


// ============================================================
//  MouseMoved
//
//  Called automatically when the mouse moves inside the window
//  WITHOUT any button being held down.
//
//  x, y -> current mouse position in window pixels
//  Note: y = 0 is the TOP of the window (opposite of drawing coords)
// ============================================================
void MouseMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Mouse at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MousePressedAndMoved
//
//  Called automatically when the mouse moves inside the window
//  WITH a button held down (i.e. click-and-drag).
//
//  x, y -> current mouse position in window pixels
// ============================================================
void MousePressedAndMoved(int x, int y) {
    // Uncomment the line below to print mouse position to the terminal:
    // cout << "Dragging at (" << x << ", " << y << ")" << endl;
    glutPostRedisplay();
}


// ============================================================
//  MouseClicked
//
//  Called automatically when a mouse button is pressed or
//  released inside the game window.
//
//  button -> which button: GLUT_LEFT_BUTTON or GLUT_RIGHT_BUTTON
//  state  -> GLUT_DOWN (pressed) or GLUT_UP (released)
//  x, y   -> mouse position when the click happened (pixels)
// ============================================================
void MouseClicked(int button, int state, int x, int y) {

    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        cout << "Left click at (" << x << ", " << y << ")" << endl;
    }
    else if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        cout << "Right click at (" << x << ", " << y << ")" << endl;
    }

    glutPostRedisplay();
}


// ============================================================
//  main
//
//  This is where the program starts.
//  It sets up the window and registers all the callback
//  functions above so the library knows which function to call
//  for drawing, key presses, mouse events, and the timer.
//
//  You generally do NOT need to change this function.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    InitRandomizer();                              // seed the random number generator

    glutInit(&argc, argv);                         // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);  // use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);                // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight); // size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing"); // window title bar text
    SetCanvasSize(windowWidth, windowHeight);      // set up the coordinate system

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);           // draw the scene
    glutSpecialFunc(NonPrintableKeys);      // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);        // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);            // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);      // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);   // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);           // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    return 0;
}



//EDIT  BY MUHAMMAD RAYAAN KHAN
//Rush Hour – Project Setup & Board Generation

// ============================================================
//  game.cpp  –  Rush Hour Game
//  Department of Computing
//
//  HOW TO BUILD AND RUN:
//    1. bash install-libraries.sh   (only needed once)
//    2. make
//    3. ./game
//
//  This is the main file you will edit to build your game.
//  The original starter-code callback structure is retained.
// ============================================================

// ============================================================
// RUSH HOUR - Programming Fundamentals Project
// Student Name: MUHAMMAD RAYAAN KHAN
// Student ID: 260201099
// Section: CS-07-B
// Institute of Space Technology, Islamabad
// ============================================================

#include "util.h"
#include <iostream>
#include <string>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

// -------------------- Window and board --------------------
const int WINDOW_W = 1020;
const int WINDOW_H = 840;
const int ROWS = 20;
const int COLS = 20;
const int CELL = 32;
const int BOARD_X = 190;
const int BOARD_Y = 75;
const int MAX_PASSENGERS = 5;
const int MAX_CARS = 12;
const int GAME_SECONDS = 180;

int** board = NULL; // 0 = road, 1 = building, 2 = tree/box obstacle

// -------------------- Game state --------------------
int gameState = 0; // 0 menu, 1 enter name, 2 playing, 3 game over, 4 leaderboard
int taxiRow = 0, taxiCol = 0;
int taxiType = 1; // 1 yellow, 2 red
int taxiSpeed = 1;
int score = 0;
int deliveries = 0;
int secondsLeft = GAME_SECONDS;
int timerTicks = 0;
int moveCounter = 0;
bool passengerOnBoard = false;
int activePassenger = -1;
int destinationRow = -1, destinationCol = -1;
string playerName = "";
string nameInput = "";

// -------------------- Passengers and traffic --------------------
struct Passenger {
    int row;
    int col;
    bool active;
};

struct TrafficCar {
    int row;
    int col;
    int direction; // 0 up, 1 right, 2 down, 3 left
    int color;
};

Passenger passengers[MAX_PASSENGERS];
TrafficCar traffic[MAX_CARS];
int passengerCount = 3;
int carCount = 4;

// -------------------- Leaderboard --------------------
string highNames[5];
int highScores[5];
int highCount = 0;

// ============================================================
//  SetCanvasSize
//
//  Sets up the coordinate system for the game window.
//  After this call, positions go from (0,0) at the
//  bottom-left to (width-1, height-1) at the top-right.
//
//  IMPORTANT: This is the instructor's original function.
//  It has NOT been changed.
// ============================================================
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);  // map pixels to screen coordinates
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


// -------------------- Basic drawing helpers --------------------
void setColor(float r, float g, float b) {
    glColor3f(r, g, b);
}

void drawRect(float x, float y, float w, float h,
              float r, float g, float b) {
    setColor(r, g, b);
    glBegin(GL_QUADS);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();
}

void drawText(float x, float y, const string& text,
              float r = 1.0f, float g = 1.0f, float b = 1.0f) {
    setColor(r, g, b);
    glRasterPos2f(x, y);
    for (size_t i = 0; i < text.length(); i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, text[i]);
}

void drawCell(int row, int col, float r, float g, float b) {
    float x = BOARD_X + col * CELL;
    float y = BOARD_Y + (ROWS - 1 - row) * CELL;
    drawRect(x, y, CELL - 1, CELL - 1, r, g, b);
}

bool insideBoard(int row, int col) {
    return row >= 0 && row < ROWS && col >= 0 && col < COLS;
}

bool protectedRoad(int row, int col) {
    return row == 0 || row == ROWS - 1 ||
           col == 0 || col == COLS - 1 ||
           row == ROWS / 2 || col == COLS / 2;
}

void freeBoard() {
    if (board != NULL) {
        for (int i = 0; i < ROWS; i++)
            delete[] board[i];
        delete[] board;
        board = NULL;
    }
}

void createBoard() {
    freeBoard();

    board = new int*[ROWS];
    for (int r = 0; r < ROWS; r++) {
        board[r] = new int[COLS];
        for (int c = 0; c < COLS; c++)
            board[r][c] = 0;
    }

    // Protected roads connect every corner.
    for (int r = 0; r < ROWS; r++) {
        board[r][0] = 0;
        board[r][COLS - 1] = 0;
        board[r][COLS / 2] = 0;
    }
    for (int c = 0; c < COLS; c++) {
        board[0][c] = 0;
        board[ROWS - 1][c] = 0;
        board[ROWS / 2][c] = 0;
    }

    // Exactly 140 buildings (35% of 400 cells).
    int placed = 0;
    while (placed < 140) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (!protectedRoad(r, c) && board[r][c] == 0) {
            board[r][c] = 1;
            placed++;
        }
    }

    // Add a few tree/box obstacles on roads.
    placed = 0;
    while (placed < 8) {
        int r = rand() % ROWS;
        int c = rand() % COLS;
        if (board[r][c] == 0 && !protectedRoad(r, c) &&
            !(r == 0 && c == 0)) {
            board[r][c] = 2;
            placed++;
        }
    }
}

bool carAt(int row, int col, int exceptIndex = -1) {
    for (int i = 0; i < carCount; i++) {
        if (i != exceptIndex && traffic[i].row == row &&
            traffic[i].col == col)
            return true;
    }
    return false;
}

bool passengerAt(int row, int col) {
    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].active && passengers[i].row == row &&
            passengers[i].col == col)
            return true;
    }
    return false;
}

void randomRoadPosition(int& row, int& col) {
    int attempts = 0;
    do {
        row = rand() % ROWS;
        col = rand() % COLS;
        attempts++;
    } while ((board[row][col] != 0 || carAt(row, col) ||
              (row == taxiRow && col == taxiCol) ||
              passengerAt(row, col)) && attempts < 2000);

    // Protected middle road is a safe fallback.
    if (attempts >= 2000) {
        row = ROWS / 2;
        col = rand() % COLS;
    }
}

void createPassengers() {
    passengerCount = 3 + rand() % 3; // 3 to 5 passengers
    for (int i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].active = false;
    }

    for (int i = 0; i < passengerCount; i++) {
        int r, c;
        randomRoadPosition(r, c);
        passengers[i].row = r;
        passengers[i].col = c;
        passengers[i].active = true;
    }
}
