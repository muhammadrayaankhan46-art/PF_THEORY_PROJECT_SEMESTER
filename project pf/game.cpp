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




//Traffic System, Taxi Movement, Passenger Delivery, Scoring & Leaderboard Implementation


void createTraffic() {
    carCount = 4;
    for (int i = 0; i < carCount; i++) {
        int r, c;
        randomRoadPosition(r, c);
        traffic[i].row = r;
        traffic[i].col = c;
        traffic[i].direction = rand() % 4;
        traffic[i].color = i % 4;
    }
}

void startGame() {
    score = 0;
    deliveries = 0;
    secondsLeft = GAME_SECONDS;
    timerTicks = 0;
    moveCounter = 0;
    taxiRow = 0;
    taxiCol = 0;
    taxiSpeed = (taxiType == 1) ? 1 : 2;
    passengerOnBoard = false;
    activePassenger = -1;
    destinationRow = -1;
    destinationCol = -1;

    createBoard();
    createTraffic();
    createPassengers();
    gameState = 2;
}

// -------------------- Leaderboard file handling --------------------
void loadLeaderboard() {
    highCount = 0;
    ifstream inFile("highscores.txt");
    if (!inFile)
        return;

    while (highCount < 5 &&
           inFile >> highNames[highCount] >> highScores[highCount]) {
        highCount++;
    }
    inFile.close();
}

void saveLeaderboard() {
    ofstream outFile("highscores.txt");
    for (int i = 0; i < highCount; i++)
        outFile << highNames[i] << " " << highScores[i] << endl;
    outFile.close();
}

void updateLeaderboard() {
    loadLeaderboard();

    string safeName = playerName.empty() ? "Player" : playerName;
    int position = highCount;

    for (int i = 0; i < highCount; i++) {
        if (score > highScores[i]) {
            position = i;
            break;
        }
    }

    if (position < 5) {
        if (highCount < 5)
            highCount++;
        for (int i = highCount - 1; i > position; i--) {
            highScores[i] = highScores[i - 1];
            highNames[i] = highNames[i - 1];
        }
        highScores[position] = score;
        highNames[position] = safeName;
        saveLeaderboard();
    }
}

// -------------------- Taxi and board drawing --------------------
void drawTaxi() {
    float x = BOARD_X + taxiCol * CELL;
    float y = BOARD_Y + (ROWS - 1 - taxiRow) * CELL;

    if (taxiType == 1)
        drawRect(x + 5, y + 5, CELL - 11, CELL - 11, 1.0f, 0.78f, 0.05f);
    else
        drawRect(x + 5, y + 5, CELL - 11, CELL - 11, 0.90f, 0.08f, 0.08f);

    // Taxi roof and two dark windows.
    drawRect(x + 10, y + 10, CELL - 21, CELL - 21, 0.12f, 0.15f, 0.18f);
    drawRect(x + 7, y + 7, 4, 5, 0.05f, 0.05f, 0.05f);
    drawRect(x + CELL - 11, y + 7, 4, 5, 0.05f, 0.05f, 0.05f);
}

void drawPassenger(int row, int col) {
    float x = BOARD_X + col * CELL + CELL / 2;
    float y = BOARD_Y + (ROWS - 1 - row) * CELL + CELL / 2;
    setColor(0.95f, 0.65f, 0.20f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y + 7);
    for (int i = 0; i <= 20; i++) {
        float a = i * 3.14159f / 10.0f;
        glVertex2f(x + 5 * cos(a), y + 7 + 5 * sin(a));
    }
    glEnd();
    drawRect(x - 2, y - 7, 4, 12, 0.95f, 0.65f, 0.20f);
}

void drawTrafficCar(int index) {
    float x = BOARD_X + traffic[index].col * CELL;
    float y = BOARD_Y + (ROWS - 1 - traffic[index].row) * CELL;
    float colorsList[4][3] = {
        {0.20f, 0.65f, 0.95f},
        {0.65f, 0.35f, 0.85f},
        {0.20f, 0.75f, 0.45f},
        {0.90f, 0.45f, 0.18f}
    };
    drawRect(x + 5, y + 6, CELL - 11, CELL - 12,
             colorsList[traffic[index].color][0],
             colorsList[traffic[index].color][1],
             colorsList[traffic[index].color][2]);
    drawRect(x + 10, y + 10, CELL - 21, 7, 0.10f, 0.13f, 0.16f);
}

void drawBoard() {
    // Dark background behind the city grid.
    drawRect(BOARD_X - 5, BOARD_Y - 5, COLS * CELL + 10,
             ROWS * CELL + 10, 0.05f, 0.07f, 0.10f);

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            if (board[r][c] == 0) {
                drawCell(r, c, 0.27f, 0.29f, 0.32f); // asphalt road
                // Small dashed road markings on main roads.
                if (r == ROWS / 2 || c == COLS / 2)
                    drawCell(r, c, 0.32f, 0.34f, 0.36f);
            } else if (board[r][c] == 1) {
                drawCell(r, c, 0.10f, 0.15f, 0.21f); // building
                float x = BOARD_X + c * CELL;
                float y = BOARD_Y + (ROWS - 1 - r) * CELL;
                drawRect(x + 5, y + 5, CELL - 11, CELL - 11,
                         0.15f, 0.21f, 0.28f);
            } else {
                drawCell(r, c, 0.27f, 0.29f, 0.32f);
                float x = BOARD_X + c * CELL;
                float y = BOARD_Y + (ROWS - 1 - r) * CELL;
                drawRect(x + 9, y + 8, CELL - 19, CELL - 16,
                         0.35f, 0.55f, 0.25f); // tree/box obstacle
            }
        }
    }

    // Destination is highlighted green after passenger pickup.
    if (passengerOnBoard && insideBoard(destinationRow, destinationCol))
        drawCell(destinationRow, destinationCol, 0.10f, 0.75f, 0.25f);

    for (int i = 0; i < passengerCount; i++) {
        if (passengers[i].active)
            drawPassenger(passengers[i].row, passengers[i].col);
    }

    for (int i = 0; i < carCount; i++)
        drawTrafficCar(i);

    drawTaxi();
}

// -------------------- Taxi movement and scoring --------------------
void moveTaxi(int newRow, int newCol) {
    if (gameState != 2 || !insideBoard(newRow, newCol))
        return;

    if (board[newRow][newCol] == 1)
        return; // buildings block the taxi

    if (board[newRow][newCol] == 2) {
        score -= (taxiType == 1) ? 4 : 2;
        glutPostRedisplay();
        return;
    }

    if (carAt(newRow, newCol)) {
        score -= (taxiType == 1) ? 2 : 3;
        glutPostRedisplay();
        return;
    }

    // Hitting a waiting passenger gives a penalty.
    if (passengerAt(newRow, newCol)) {
        score -= 5;
        for (int i = 0; i < passengerCount; i++) {
            if (passengers[i].active && passengers[i].row == newRow &&
                passengers[i].col == newCol) {
                passengers[i].active = false;
                int r, c;
                randomRoadPosition(r, c);
                passengers[i].row = r;
                passengers[i].col = c;
                passengers[i].active = true;
                break;
            }
        }
    }

    // Overtake bonus: pass a traffic car in the same row.
    for (int i = 0; i < carCount; i++) {
        if (traffic[i].row == taxiRow && newRow == taxiRow &&
            ((taxiCol < traffic[i].col && newCol > traffic[i].col) ||
             (taxiCol > traffic[i].col && newCol < traffic[i].col))) {
            score += 1;
        }
    }

    taxiRow = newRow;
    taxiCol = newCol;
    glutPostRedisplay();
}

void handleSpace() {
    if (gameState != 2)
        return;

    if (!passengerOnBoard) {
        for (int i = 0; i < passengerCount; i++) {
            int distance = abs(taxiRow - passengers[i].row) +
                           abs(taxiCol - passengers[i].col);
            if (passengers[i].active && distance == 1) {
                passengers[i].active = false;
                activePassenger = i;
                passengerOnBoard = true;

                do {
                    randomRoadPosition(destinationRow, destinationCol);
                } while (destinationRow == passengers[i].row &&
                         destinationCol == passengers[i].col);
                break;
            }
        }
    } else if (taxiRow == destinationRow && taxiCol == destinationCol) {
        score += 10;
        deliveries++;
        passengerOnBoard = false;
        activePassenger = -1;
        destinationRow = -1;
        destinationCol = -1;

        int r, c;
        randomRoadPosition(r, c);
        passengers[0].row = r;
        passengers[0].col = c;
        passengers[0].active = true;

        // Every two deliveries add traffic and increase traffic speed.
        if (deliveries % 2 == 0 && carCount < MAX_CARS)
            carCount++;
    }
}

// -------------------- Traffic movement --------------------
void moveTraffic() {
    const int dr[4] = {-1, 0, 1, 0};
    const int dc[4] = {0, 1, 0, -1};

    for (int i = 0; i < carCount; i++) {
        int nextDirection = traffic[i].direction;
        int nr = traffic[i].row + dr[nextDirection];
        int nc = traffic[i].col + dc[nextDirection];

        if (!insideBoard(nr, nc) || board[nr][nc] != 0 || carAt(nr, nc, i)) {
            // Choose a road direction so traffic keeps moving.
            bool moved = false;
            int start = rand() % 4;
            for (int k = 0; k < 4; k++) {
                int d = (start + k) % 4;
                nr = traffic[i].row + dr[d];
                nc = traffic[i].col + dc[d];
                if (insideBoard(nr, nc) && board[nr][nc] == 0 &&
                    !carAt(nr, nc, i)) {
                    traffic[i].direction = d;
                    moved = true;
                    break;
                }
            }
            if (!moved) {
                // Protected roads provide a fallback direction.
                traffic[i].direction = rand() % 4;
                continue;
            }
        }

        traffic[i].row = nr;
        traffic[i].col = nc;

        // Taxi and traffic collision.
        if (traffic[i].row == taxiRow && traffic[i].col == taxiCol) {
            score -= (taxiType == 1) ? 2 : 3;
            // Move the traffic car to another road cell.
            int r, c;
            randomRoadPosition(r, c);
            traffic[i].row = r;
            traffic[i].col = c;
        }
    }
}

// ============================================================
//  GameDisplay
//
//  This function is called automatically every frame to draw
//  everything on screen. The original glutSwapBuffers() call
//  is kept at the end, as required by the starter code.
// ============================================================
void drawMenu() {
    drawRect(0, 0, WINDOW_W, WINDOW_H, 0.035f, 0.055f, 0.09f);
    drawText(355, 735, "RUSH HOUR", 1.0f, 0.82f, 0.12f);
    drawText(320, 680, "CITY TAXI DRIVER", 0.75f, 0.85f, 0.95f);
    drawText(300, 585, "Press 1 for YELLOW TAXI", 1.0f, 0.82f, 0.12f);
    drawText(300, 545, "Press 2 for RED TAXI", 1.0f, 0.25f, 0.25f);
    drawText(300, 485, "Press L to view TOP 5 leaderboard");
    drawText(300, 445, "Choose taxi, then press ENTER");
    drawText(300, 385, "Arrow keys: Drive    SPACE: Pick up / Drop passenger");
    drawText(300, 345, "Deliver passengers and reach 100 points in 3 minutes");
    drawText(300, 270, "Yellow taxi is faster than red taxi", 0.95f, 0.95f, 0.95f);
    drawText(300, 190, "Selected Taxi:", 0.8f, 0.85f, 0.95f);
    if (taxiType == 1)
        drawText(430, 190, "YELLOW", 1.0f, 0.82f, 0.12f);
    else
        drawText(430, 190, "RED", 1.0f, 0.25f, 0.25f);
}

void drawNameScreen() {
    drawRect(0, 0, WINDOW_W, WINDOW_H, 0.035f, 0.055f, 0.09f);
    drawText(350, 650, "RUSH HOUR", 1.0f, 0.82f, 0.12f);
    drawText(300, 550, "Enter your player name and press ENTER:");
    drawText(300, 490, nameInput + "_", 0.3f, 1.0f, 0.5f);
    drawText(300, 420, "Press BACKSPACE to edit.");
}

void drawLeaderboard() {
    drawRect(0, 0, WINDOW_W, WINDOW_H, 0.035f, 0.055f, 0.09f);
    drawText(360, 720, "TOP 5 LEADERBOARD", 1.0f, 0.82f, 0.12f);
    loadLeaderboard();
    if (highCount == 0)
        drawText(360, 600, "No scores saved yet.");
    for (int i = 0; i < highCount; i++) {
        drawText(330, 630 - i * 48,
                 to_string(i + 1) + ". " + highNames[i] +
                 "   -   " + to_string(highScores[i]));
    }
    drawText(330, 300, "Press ESC to return.");
}

void drawGameOver() {
    drawRect(0, 0, WINDOW_W, WINDOW_H, 0.035f, 0.055f, 0.09f);
    drawText(390, 680, "GAME OVER", 1.0f, 0.3f, 0.25f);
    drawText(370, 610, "Player: " + playerName);
    drawText(370, 560, "Final Score: " + to_string(score), 1.0f, 0.82f, 0.12f);
    if (score >= 100)
        drawText(370, 500, "YOU WIN! Great driving!", 0.25f, 1.0f, 0.4f);
    else
        drawText(370, 500, "Try again to reach 100 points.");
    drawText(370, 410, "Press R to play again");
    drawText(370, 370, "Press ESC to exit");
}

void GameDisplay() {
    glClearColor(0.035f, 0.055f, 0.09f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameState == 0) {
        drawMenu();
    } else if (gameState == 1) {
        drawNameScreen();
    } else if (gameState == 4) {
        drawLeaderboard();
    } else if (gameState == 3) {
        drawGameOver();
    } else if (gameState == 2) {
        drawBoard();

        drawText(35, 800, "RUSH HOUR", 1.0f, 0.82f, 0.12f);
        drawText(35, 765, "Score: " + to_string(score));
        drawText(35, 730, "Time: " + to_string(secondsLeft) + " sec");
        drawText(35, 695, "Deliveries: " + to_string(deliveries));
        drawText(35, 660, "Cars: " + to_string(carCount));
        drawText(35, 625, passengerOnBoard ? "Passenger: ON BOARD" : "Passenger: WAITING",
                 0.7f, 1.0f, 0.7f);
        drawText(35, 590, "SPACE: pickup/drop");
        drawText(35, 560, "ARROWS: drive");
    }

    glutSwapBuffers();
}

// ============================================================
//  NonPrintableKeys
//
//  Called automatically when an arrow key (or similar
//  non-letter key) is pressed. In this game, arrow keys move
//  the taxi one cell at a time.
// ============================================================
void NonPrintableKeys(int key, int x, int y) {
    if (gameState != 2)
        return;

    int nr = taxiRow;
    int nc = taxiCol;

    if (key == GLUT_KEY_UP) nr--;
    else if (key == GLUT_KEY_DOWN) nr++;
    else if (key == GLUT_KEY_LEFT) nc--;
    else if (key == GLUT_KEY_RIGHT) nc++;

    moveTaxi(nr, nc);

    glutPostRedisplay();
}

// ============================================================
//  PrintableKeys
//
//  Called automatically when a regular key (a letter, number,
//  Enter, Escape, etc.) is pressed. This function handles the
//  taxi menu, player name, Space key, and game controls.
// ============================================================
void PrintableKeys(unsigned char key, int x, int y) {
    if (key == 27) {
        if (gameState == 4) gameState = 0;
        else if (gameState == 2) {
            gameState = 3;
            updateLeaderboard();
        } else {
            freeBoard();
            exit(0);
        }
    }

    if (gameState == 0) {
        if (key == '1') taxiType = 1;
        else if (key == '2') taxiType = 2;
        else if (key == 'l' || key == 'L') gameState = 4;
        else if (key == 13) {
            nameInput = "";
            gameState = 1;
        }
    } else if (gameState == 1) {
        if (key == 13) {
            playerName = nameInput.empty() ? "Player" : nameInput;
            startGame();
        } else if (key == 8) {
            if (!nameInput.empty())
                nameInput.erase(nameInput.length() - 1);
        } else if ((key >= 'a' && key <= 'z') ||
                   (key >= 'A' && key <= 'Z') ||
                   (key >= '0' && key <= '9')) {
            if (nameInput.length() < 12)
                nameInput += (char)key;
        }
    } else if (gameState == 2) {
        if (key == ' ') handleSpace();
    } else if (gameState == 3) {
        if (key == 'r' || key == 'R') {
            nameInput = "";
            gameState = 0;
        }
    }

    glutPostRedisplay();
}

// ============================================================
//  Timer
//
//  Called automatically every 100 milliseconds.
//  It updates the game clock and moves the other traffic cars.
//
//  IMPORTANT: Do NOT remove the glutTimerFunc call at the
//  bottom. It schedules the next Timer call.
// ============================================================
void Timer(int unused) {
    if (gameState == 2) {
        timerTicks++;

        // One second passes every ten timer callbacks (100 ms each).
        if (timerTicks % 10 == 0) {
            secondsLeft--;
            if (secondsLeft <= 0 || score >= 100) {
                gameState = 3;
                updateLeaderboard();
            }
        }

        // Traffic gets faster after every two successful deliveries.
        int trafficDelay = 5;
        if (deliveries >= 2) trafficDelay = 4;
        if (deliveries >= 4) trafficDelay = 3;
        if (deliveries >= 6) trafficDelay = 2;

        if (timerTicks % trafficDelay == 0)
            moveTraffic();
    }

    glutTimerFunc(100, Timer, 0);
    glutPostRedisplay();
}

// ============================================================
//  MouseMoved
//
//  Original mouse callback retained from the starter code.
// ============================================================
void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

// ============================================================
//  MousePressedAndMoved
//
//  Original mouse-drag callback retained from the starter code.
// ============================================================
void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

// ============================================================
//  MouseClicked
//
//  Original mouse-click callback retained from the starter code.
// ============================================================
void MouseClicked(int button, int state, int x, int y) {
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
//  The original callback registration structure is retained.
//  InitRandomizer() is kept and random seeding is added for the
//  randomly generated city, traffic and passengers.
// ============================================================
int main(int argc, char* argv[]) {

    int windowWidth  = 1020;
    int windowHeight = 840;

    srand((unsigned int)time(NULL));             // ADDED: seed standard C++ random numbers
    InitRandomizer();                            // original starter-code randomizer

    glutInit(&argc, argv);                       // initialize the graphics library
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);// use double-buffering for smooth animation
    glutInitWindowPosition(50, 50);              // position of the window on screen
    glutInitWindowSize(windowWidth, windowHeight);// size of the window in pixels
    glutCreateWindow("Rush Hour - Department of Computing");
    glutIgnoreKeyRepeat(1);
    SetCanvasSize(windowWidth, windowHeight);    // original unchanged canvas function

    loadLeaderboard();                           // ADDED: read saved top-five scores

    // Tell the library which functions to call for each event:
    glutDisplayFunc(GameDisplay);                // draw the scene
    glutSpecialFunc(NonPrintableKeys);           // arrow keys, F-keys, etc.
    glutKeyboardFunc(PrintableKeys);             // letters, numbers, Escape, etc.
    glutMouseFunc(MouseClicked);                 // mouse button clicks
    glutPassiveMotionFunc(MouseMoved);           // mouse movement (no button held)
    glutMotionFunc(MousePressedAndMoved);        // mouse movement (button held down)
    glutTimerFunc(100, Timer, 0);                // start the timer (fires every 100 ms)

    // Hand control to the library – it will call our functions as needed.
    // This line never returns.
    glutMainLoop();

    freeBoard();                                 // ADDED: release dynamic board memory
    return 0;
}

