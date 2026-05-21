#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <iostream>

using namespace std;

float sunY = 80.0f;
float sunX = 0.0f;
float boatX = 150.0f;
float boatSpeed = 3.0f;
float sunAngle = 0.0f;
float cycleX = 150.0f;
float cycleSpeed = 3.0f;
float turbineAngle = 0.0f;
bool isNight = false;
bool autoMode = true;
bool rainOn = false;
bool isCity = false;



// Clouds
float cloud1X = -450.0f;
float cloud2X = -200.0f;
float cloudSpeed = 0.5f;
float planeX = -1000.0f;
float planeY = 350.0f;
float planeSpeed = 4.0f;
// Birds
float birdX = -850.0f;
float fish1X = 450.0f;
float fish2X = 300.0f;
float fish3X = 400.0f;

float fishSpeed = 2.0f;

#define MAX_RAIN 300

float rainX[MAX_RAIN];
float rainY[MAX_RAIN];
float rainSpeed = 8.0f;

float carX = -300.0f;
float carSpeed = 5.0f;
int carDir = 1;   // 1 = right, -1 = left

float trainX = -900.0f;
float trainSpeed = 4.0f;
int trainDir = 1;   // 1 = right, -1 = left
float waveOffset = 0.0f;
int boatDir = 1;   // 1 = right, -1 = left
float sunScale = 1.0f;


void myInit()
{
    glClearColor(0.53, 0.81, 0.92, 1.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-850, 850, -600, 600);

    for(int i = 0; i < MAX_RAIN; i++)
    {
        rainX[i] = rand() % 1700 - 850;   // screen width
        rainY[i] = rand() % 1200;         // height
    }
}

void update(int value)
{


  glutPostRedisplay();
    glutTimerFunc(20, update, 0);

 // ================= SUN ROTATION =================

if(!rainOn)
{
    sunAngle += 0.2f;

    if(sunAngle >= 360)
        sunAngle = 0;
}

float radians = sunAngle * 3.14159f / 180.0f;

// CENTER OF ROTATION
float centerX = -250;
float centerY = 50;

// radius of sun path
float radiusX = -400;
float radiusY = 400;

// circular motion starting from previous position
sunX = centerX + radiusX * cos(radians);
sunY = centerY + radiusY * sin(radians);

// ================= DAY / NIGHT =================
if(autoMode)
{
    if(sunAngle >= 210)
        isNight = true;
    else
        isNight = false;
}
    // BOAT
    boatX += boatSpeed * boatDir;

    if (boatX > 900)
    boatX = -500;

if (boatX < -900)
    boatX = 900;

     // Cycle
    cycleX += cycleSpeed;

    if (cycleX > 850)
    {
        cycleX = -350;
    }

    // CLOUDS
    cloud1X += cloudSpeed;
    cloud2X += cloudSpeed;

    if (cloud1X > 900)
    {
        cloud1X = -900;
    }

    if (cloud2X > 900)
    {
        cloud2X = -900;
    }

    // BIRDS
    birdX += 4.0f;

    if (birdX > 900)
    {
        birdX = -900;
    }




    // TURBINE ROTATION
turbineAngle += 2.0f;

if(turbineAngle > 360)
{
    turbineAngle = 0;
}


// ================= PLANE MOVEMENT =================

planeX += planeSpeed;

if(planeX > 1000)
{
    planeX = -1000;
}


if(rainOn)
{
    for(int i = 0; i < MAX_RAIN; i++)
    {
        rainY[i] -= rainSpeed;

        // reset when it goes below screen
        if(rainY[i] < -600)
        {
            rainY[i] = 600;
            rainX[i] = rand() % 1700 - 850;
        }
    }
}


carX += carSpeed * carDir;

// move left-right boundary
if(carX > 800)
    carDir = -1;

if(carX < -850)
    carDir = 1;


    // FISH MOVEMENT
fish1X += fishSpeed;
fish2X += fishSpeed;
fish3X += fishSpeed;

// RESET POSITION
if(fish1X > 850) fish1X = -250;
if(fish2X > 850) fish2X = -250;
if(fish3X > 850) fish3X = -250;


// ================= TRAIN MOVEMENT =================

trainX += trainSpeed * trainDir;

// RIGHT SIDE RESET
if(trainX > 900)
{
    trainX = -900;
}

// LEFT SIDE RESET
if(trainX < -900)
{
    trainX = 900;
}


// River wave movement
waveOffset += 1.0f;

if(waveOffset > 40)
{
    waveOffset = 0;
}

}

void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {
        // ================= PLANE SPEED =================

        case '+':

            planeSpeed += 1.0f;
            cout << "Plane Speed Increased: " << planeSpeed << endl;
            break;

        case '-':
            if(planeSpeed > 1.0f)
            {
                planeSpeed -= 1.0f;
            }

            cout << "Plane Speed Decreased: " << planeSpeed << endl;
            break;

        // ================= PLANE MOVE =================

        case 'w':
            planeY += 20.0f;
            break;

        case 's':
            planeY -= 20.0f;
            break;

        // ================= DAY MODE =================

case 'd':
    autoMode = false;
    isNight = false;

    cout << "Day Mode Activated" << endl;
    break;

// ================= NIGHT MODE =================

case 'n':
    autoMode = false;
    isNight = true;

    cout << "Night Mode Activated" << endl;
    break;

    case 'c':
    isCity = true;
    cout << "City Scene Activated" << endl;
    break;

case 'v':
    isCity = false;
    cout << "Village Scene Activated" << endl;
    break;

// ================= AUTO MODE =================

case 'a':
    autoMode = true;

    cout << "Automatic Day/Night Mode Activated" << endl;
    break;

case 'r':
    rainOn = !rainOn;

    cout << "Rain: " << (rainOn ? "ON" : "OFF") << endl;
    break;


    case 'l':   // move right
    carDir = 1;
    break;

case 'j':   // move left
    carDir = -1;
    break;

case 'k':   // stop
    carSpeed = 0;
    break;

case 'i':   // start again
    carSpeed = 5.0f;
    break;


case 'y':   // increase speed
    trainSpeed += 1.0f;
    break;

case 'h':   // decrease speed
    if(trainSpeed > 1.0f)
        trainSpeed -= 1.0f;
    break;

case 'p':   // stop train
    trainSpeed = 0.0f;
    break;

    case 'f':   // increase boat speed
    boatSpeed += 1.0f;
    cout << "Boat Speed Increased: " << boatSpeed << endl;
    break;

case 'g':   // decrease boat speed
    if(boatSpeed > 0.0f)
        boatSpeed -= 1.0f;

    cout << "Boat Speed Decreased: " << boatSpeed << endl;
    break;

case 'b':   // stop boat
    boatSpeed = 0.0f;
    cout << "Boat Stopped" << endl;
    break;

case 'm':   // start boat again
    boatSpeed = 3.0f;
    cout << "Boat Started" << endl;
    break;

    case 'z':   // move boat right
    boatDir = 1;
    break;

case 'x':   // move boat left
    boatDir = -1;
    break;
    }

    glutPostRedisplay();
}



void mouse(int button, int state, int x, int y)
{
    if(state == GLUT_DOWN)
    {
        // SUN SCALING CONTROL
        if(button == GLUT_LEFT_BUTTON)
        {
            sunScale += 0.1f;   // grow sun
        }
        else if(button == GLUT_RIGHT_BUTTON)
        {
            sunScale -= 0.1f;   // shrink sun

            if(sunScale < 0.3f)
                sunScale = 0.3f;
        }
        else if(button == GLUT_MIDDLE_BUTTON)
        {
            sunScale = 1.0f;    // reset size
        }
    }

    glutPostRedisplay();
}





void drawCircle(float centerX, float centerY, float radius)
{
    glBegin(GL_POLYGON);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * 3.1416f / 180;

        float x = centerX + radius * cos(angle);
        float y = centerY + radius * sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}

void drawCloud(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

 if(rainOn)
    glColor3f(0.3f, 0.3f, 0.35f);

 else if(isNight)
    glColor3f(0.7f, 0.7f, 0.7f);

else
    glColor3f(1.0f, 1.0f, 1.0f);

    // CLOUD PARTS
    drawCircle(0, 0, 50);
    drawCircle(50, 20, 60);
    drawCircle(100, 0, 50);
    drawCircle(40, -20, 50);
    drawCircle(80, -15, 45);

    glPopMatrix();
}
void drawBird(float x, float y)
{
    glColor3f(0.0, 0.0, 0.0);

    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(x, y);
    glVertex2f(x + 20, y + 15);

    glVertex2f(x + 20, y + 15);
    glVertex2f(x + 40, y);

    glEnd();
}

void drawHouse(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= ROOF =================
    glBegin(GL_TRIANGLES);

    if(isNight)
        glColor3f(0.3f, 0.3f, 0.35f);
    else
        glColor3f(0.75f, 0.15f, 0.15f);

    glVertex2f(0, 120);
    glVertex2f(-150, 0);
    glVertex2f(150, 0);

    glEnd();

    // ================= HOUSE BODY =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.35f, 0.28f, 0.20f);
    else
        glColor3f(0.85f, 0.70f, 0.50f);

    glVertex2f(-120, 0);
    glVertex2f(120, 0);
    glVertex2f(120, -200);
    glVertex2f(-120, -200);

    glEnd();

    // ================= DOOR =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.15f, 0.08f, 0.02f);
    else
        glColor3f(0.45f, 0.22f, 0.05f);

    glVertex2f(-30, -200);
    glVertex2f(30, -200);
    glVertex2f(30, -90);
    glVertex2f(-30, -90);

    glEnd();

    // ================= LEFT WINDOW =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(1.0f, 0.9f, 0.3f);
    else
        glColor3f(0.6f, 0.85f, 1.0f);

    glVertex2f(-90, -40);
    glVertex2f(-40, -40);
    glVertex2f(-40, -90);
    glVertex2f(-90, -90);

    glEnd();

    // ================= RIGHT WINDOW =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(1.0f, 0.9f, 0.3f);
    else
        glColor3f(0.6f, 0.85f, 1.0f);

    glVertex2f(40, -40);
    glVertex2f(90, -40);
    glVertex2f(90, -90);
    glVertex2f(40, -90);

    glEnd();


    glPopMatrix();
}

// ================= TREE FUNCTION =================

void drawTree(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= TRUNK =================
    glBegin(GL_POLYGON);

    if(isNight)
        glColor3f(0.25f, 0.12f, 0.03f);
    else
        glColor3f(0.55f, 0.27f, 0.07f);

    glVertex2f(-40, -250);
    glVertex2f(40, -250);
    glVertex2f(30, -420);
    glVertex2f(-30, -420);

    glEnd();

    // ================= LEAVES =================

    float leafX[] = {0, -50, 50, 0, -35, 35};
    float leafY[] = {-80, -120, -120, -170, -200, -200};
    float leafR[] = {80, 70, 70, 75, 65, 65};

    for(int leaf = 0; leaf < 6; leaf++)
    {
        // Different green shades
        if(isNight)
        {
            glColor3f(0.0f, 0.25f, 0.0f);
        }
        else
        {
            if(leaf % 3 == 0)
                glColor3f(0.0f, 0.55f, 0.0f);
            else if(leaf % 3 == 1)
                glColor3f(0.1f, 0.65f, 0.1f);
            else
                glColor3f(0.0f, 0.45f, 0.0f);
        }

        glBegin(GL_POLYGON);

        for(int i = 0; i < 360; i++)
        {
            float angle = i * 3.1416f / 180.0f;

            float x = leafX[leaf] + leafR[leaf] * cos(angle);
            float y = leafY[leaf] + leafR[leaf] * sin(angle);

            glVertex2f(x, y);
        }

        glEnd();
    }

    glPopMatrix();
}

void drawFish(float x, float y)
{
    // ================= BODY =================

    glColor3f(1.0f, 0.5f, 0.0f);

    glBegin(GL_POLYGON);

    // Tail (LEFT - small)
    glVertex2f(x, y);
    glVertex2f(x + 20, y + 10);
    glVertex2f(x + 35, y + 8);
    glVertex2f(x + 50, y);

    // Head side (RIGHT - wider)
    glVertex2f(x + 35, y - 8);
    glVertex2f(x + 20, y - 10);

    glEnd();

    //  HEAD (RIGHT SIDE BIGGER)
    glColor3f(1.0f, 0.6f, 0.0f);

    glBegin(GL_POLYGON);

    glVertex2f(x + 50, y);        // neck
    glVertex2f(x + 80, y + 18);   // top head
    glVertex2f(x + 95, y);        // nose (RIGHTMOST)
    glVertex2f(x + 80, y - 18);   // bottom head

    glEnd();

    // ================= EYE =================
    glColor3f(0.0f, 0.0f, 0.0f);

    glPointSize(4);
    glBegin(GL_POINTS);
    glVertex2f(x + 85, y + 3);
    glEnd();

    // ================= TAIL FIN =================
    glColor3f(1.0f, 0.4f, 0.0f);

    glBegin(GL_TRIANGLES);

    glVertex2f(x, y);
    glVertex2f(x - 15, y + 10);
    glVertex2f(x - 15, y - 10);

    glEnd();
}
void drawCycleWithMan(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= WHEELS =================

    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(-60, -50, 35);
    drawCircle(60, -50, 35);

    glColor3f(0.7f, 0.7f, 0.7f);
    drawCircle(-60, -50, 18);
    drawCircle(60, -50, 18);

    // ================= CYCLE BODY =================

    glLineWidth(4);

    if(isNight)
        glColor3f(0.6f, 0.6f, 0.6f);
    else
        glColor3f(1.0f, 0.0f, 0.0f);

    glBegin(GL_LINES);

    // Frame
    glVertex2f(-60, -50);
    glVertex2f(0, 10);

    glVertex2f(0, 10);
    glVertex2f(60, -50);

    glVertex2f(-60, -50);
    glVertex2f(60, -50);

    // Seat
    glVertex2f(-10, 10);
    glVertex2f(-20, 35);

    // Handle
    glVertex2f(20, 0);
    glVertex2f(40, 35);

    glVertex2f(-20, 35);
    glVertex2f(40, 35);

    glEnd();

    // Handle bar
    glBegin(GL_LINES);

    glVertex2f(40, 35);
    glVertex2f(55, 45);

    glEnd();

    // ================= MAN =================

    // HEAD
    glColor3f(1.0f, 0.8f, 0.6f);
    drawCircle(0, 95, 18);

    // BODY
    glLineWidth(5);

    glColor3f(0.0f, 0.0f, 1.0f);

    glBegin(GL_LINES);

    // Body
    glVertex2f(0, 78);
    glVertex2f(0, 35);

    // Hands
    glVertex2f(0, 60);
    glVertex2f(-20, 35);

    glVertex2f(0, 60);
    glVertex2f(40, 35);

    // Legs
    glVertex2f(0, 35);
    glVertex2f(-20, -10);

    glVertex2f(0, 35);
    glVertex2f(25, -20);

    glEnd();

    glPopMatrix();
}

void drawTurbine(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= TOWER =================

    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.5f, 0.5f, 0.5f);
    else
        glColor3f(0.85f, 0.85f, 0.85f);

    glVertex2f(-10, -300);
    glVertex2f(10, -300);
    glVertex2f(25, 50);
    glVertex2f(-25, 50);

    glEnd();

    // ================= ROTATING BLADES =================

    glPushMatrix();

    glTranslatef(0, 50, 0);
    glRotatef(turbineAngle, 0, 0, 1);

    // Center circle
    glColor3f(0.3f, 0.3f, 0.3f);
    drawCircle(0, 0, 15);

    // Blades
    for(int i = 0; i < 3; i++)
    {
        glRotatef(120, 0, 0, 1);

        glBegin(GL_TRIANGLES);

        if(isNight)
            glColor3f(0.7f, 0.7f, 0.7f);
        else
            glColor3f(1.0f, 1.0f, 1.0f);

        glVertex2f(0, 0);
        glVertex2f(120, 12);
        glVertex2f(120, -12);

        glEnd();
    }

    glPopMatrix();

    glPopMatrix();
}



void drawPlane(float tx, float ty, float scale)
{
    glPushMatrix();

    // POSITION + SIZE
    glTranslatef(tx, ty, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= PLANE BODY =================

    glBegin(GL_POLYGON);

    if(isNight)
        glColor3f(0.7f, 0.7f, 0.7f);
    else
        glColor3f(0.9f, 0.9f, 0.9f);

    glVertex2f(-120, 0);
    glVertex2f(80, 0);
    glVertex2f(130, 20);
    glVertex2f(150, 0);
    glVertex2f(130, -20);
    glVertex2f(80, -20);
    glVertex2f(-120, -20);

    glEnd();

    // ================= TOP WING =================

    glBegin(GL_TRIANGLES);

    if(isNight)
        glColor3f(0.5f, 0.5f, 0.5f);
    else
        glColor3f(0.75f, 0.75f, 0.75f);

    glVertex2f(-20, 0);
    glVertex2f(40, 80);
    glVertex2f(70, 0);

    glEnd();

    // ================= BOTTOM WING =================

    glBegin(GL_TRIANGLES);

    glVertex2f(-10, -20);
    glVertex2f(50, -90);
    glVertex2f(90, -20);

    glEnd();

    // ================= TAIL =================

    glBegin(GL_TRIANGLES);

    glVertex2f(-110, 0);
    glVertex2f(-150, 50);
    glVertex2f(-90, 0);

    glEnd();

    // ================= WINDOWS =================

    glColor3f(0.3f, 0.6f, 1.0f);

    for(int i = 0; i < 5; i++)
    {
        drawCircle(-60 + i * 30, -8, 5);
    }

    glPopMatrix();
}

void drawCityBuilding(float tx, float ty, float width, float height)
{
    glPushMatrix();

    // POSITION
    glTranslatef(tx, ty, 0.0f);

    // ================= BUILDING BODY =================

    glBegin(GL_POLYGON);

    if(isNight)
        glColor3f(0.2f, 0.2f, 0.25f);
    else
        glColor3f(1.0f, 1.0f, 1.0f);

    // Triangle top shape
    glVertex2f(0, 0);
    glVertex2f(width, 0);
    glVertex2f(width, height - 80);
    glVertex2f(width / 2, height);
    glVertex2f(0, height - 80);

    glEnd();

    // ================= WINDOWS =================

    if(isNight)
        glColor3f(1.0f, 1.0f, 0.3f);
    else
        glColor3f(1.0f, 0.0f, 1.0f);

    for(float y = 30; y < height - 120; y += 50)
    {
        for(float x = 20; x < width - 35; x += 35)
        {
            glBegin(GL_QUADS);

            glVertex2f(x, y);
            glVertex2f(x + 18, y);
            glVertex2f(x + 18, y + 25);
            glVertex2f(x, y + 25);

            glEnd();
        }
    }

    // ================= DOOR =================

    glBegin(GL_QUADS);

    glColor3f(0.25f, 0.15f, 0.08f);

    glVertex2f(width/2 - 20, 0);
    glVertex2f(width/2 + 20, 0);
    glVertex2f(width/2 + 20, 50);
    glVertex2f(width/2 - 20, 50);

    glEnd();

    glPopMatrix();
}

void drawCityRoad(float x, float y, float width, float height)
{
    // ================= ROAD BODY =================

    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.15f, 0.15f, 0.15f);
    else
        glColor3f(0.25f, 0.25f, 0.25f);

    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y - height);
    glVertex2f(x, y - height);

    glEnd();

    // ================= BORDER LINES =================

    glColor3f(1.0f, 1.0f, 1.0f);

    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(x, y - 10);
    glVertex2f(x + width, y - 10);

    glVertex2f(x, y - height + 10);
    glVertex2f(x + width, y - height + 10);

    glEnd();

    // ================= MIDDLE DASH LINES =================

    glColor3f(1.0f, 1.0f, 0.0f);

    glLineWidth(5);

    glBegin(GL_LINES);

    for(float i = x + 40; i < x + width; i += 120)
    {
        glVertex2f(i, y - height/2);
        glVertex2f(i + 60, y - height/2);
    }

    glEnd();
}

void drawTrainLine(float x, float y, float width, float height)
{
    // ================= PLATFORM BASE =================

    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.2f, 0.2f, 0.2f);
    else
        glColor3f(0.45f, 0.35f, 0.25f);

    glVertex2f(x, y);
    glVertex2f(x + width, y);
    glVertex2f(x + width, y - height);
    glVertex2f(x, y - height);

    glEnd();

    // ================= RAIL LINES =================

    glColor3f(0.8f, 0.8f, 0.8f);
    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(x, y - height + 10);
    glVertex2f(x + width, y - height + 10);

    glVertex2f(x, y - height + 25);
    glVertex2f(x + width, y - height + 25);

    glEnd();

    // ================= SLEEPERS (WOODEN BLOCKS) =================

    if(isNight)
        glColor3f(0.2f, 0.1f, 0.05f);
    else
        glColor3f(0.4f, 0.2f, 0.1f);

    for(float i = x; i < x + width; i += 40)
    {
        glBegin(GL_QUADS);

        glVertex2f(i, y - height);
        glVertex2f(i + 20, y - height);
        glVertex2f(i + 20, y);
        glVertex2f(i, y);

        glEnd();
    }
}


void drawCar(float x, float y, float scale)
{
    glPushMatrix();

    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);

    // ================= BODY =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.2f, 0.2f, 0.3f);
    else
        glColor3f(0.8f, 0.0f, 0.0f);

    glVertex2f(0, 0);
    glVertex2f(200, 0);
    glVertex2f(180, 60);
    glVertex2f(20, 60);

    glEnd();

    // ================= TOP (CABIN) =================
    glBegin(GL_QUADS);

    if(isNight)
        glColor3f(0.15f, 0.15f, 0.2f);
    else
        glColor3f(0.6f, 0.0f, 0.0f);

    glVertex2f(50, 60);
    glVertex2f(150, 60);
    glVertex2f(130, 110);
    glVertex2f(70, 110);

    glEnd();

    // ================= WINDOWS =================
    glColor3f(0.7f, 0.9f, 1.0f);

    glBegin(GL_QUADS);

    glVertex2f(80, 70);
    glVertex2f(110, 70);
    glVertex2f(110, 100);
    glVertex2f(80, 100);

    glEnd();

    // ================= WHEELS =================
    glColor3f(0.0f, 0.0f, 0.0f);
    drawCircle(40, 0, 20);
    drawCircle(160, 0, 20);

    glPopMatrix();
}



void drawTrain(float x, float y, float scale)
{
    glPushMatrix();

    // ================= POSITION =================
    glTranslatef(x, y, 0.0f);
    glScalef(scale, scale, 1.0f);


    // MAIN TRAIN BODY

     if(isNight)
    glColor3f(0.15f, 0.15f, 0.25f);
   else
    glColor3f(0.1f, 0.35f, 0.85f);

    glBegin(GL_QUADS);

    glVertex2f(0, 0);
    glVertex2f(420, 0);
    glVertex2f(420, 110);
    glVertex2f(0, 110);

    glEnd();


    // FRONT HEAD SHAPE

if(isNight)
    glColor3f(0.15f, 0.15f, 0.25f);
   else
    glColor3f(0.15f, 0.45f, 0.95f);

    glBegin(GL_POLYGON);

    glVertex2f(420, 0);
    glVertex2f(500, 25);
    glVertex2f(530, 55);
    glVertex2f(500, 90);
    glVertex2f(420, 110);

    glEnd();


    // TOP ROOF

if(isNight)
    glColor3f(0.2f, 0.2f, 0.3f);
else
    glColor3f(0.08f, 0.08f, 0.08f);

    glBegin(GL_QUADS);

    glVertex2f(20, 110);
    glVertex2f(410, 110);
    glVertex2f(390, 135);
    glVertex2f(40, 135);

    glEnd();


    // DRIVER CABIN

if(isNight)
    glColor3f(0.02f, 0.02f, 0.02f);
else
    glColor3f(0.05f, 0.25f, 0.65f);

    glBegin(GL_QUADS);

    glVertex2f(40, 110);
    glVertex2f(140, 110);
    glVertex2f(140, 180);
    glVertex2f(40, 180);

    glEnd();


    // WINDOWS

if(isNight)
    glColor3f(0.1f, 0.1f, 0.4f);
  else
    glColor3f(0.7f, 0.9f, 1.0f);

    // Driver window
    glBegin(GL_QUADS);

    glVertex2f(55, 125);
    glVertex2f(120, 125);
    glVertex2f(120, 165);
    glVertex2f(55, 165);

    glEnd();

    // Passenger windows
    for(int i = 170; i < 390; i += 45)
    {
        glBegin(GL_QUADS);

        glVertex2f(i, 45);
        glVertex2f(i + 28, 45);
        glVertex2f(i + 28, 80);
        glVertex2f(i, 80);

        glEnd();
    }


    // FRONT GLASS


    glBegin(GL_POLYGON);

    glVertex2f(445, 35);
    glVertex2f(490, 50);
    glVertex2f(490, 75);
    glVertex2f(445, 85);

    glEnd();


    // HEADLIGHT

    glColor3f(1.0f, 1.0f, 0.3f);

    drawCircle(500, 35, 10);
    drawCircle(500, 80, 10);


    // LOWER TRAIN LINE (instead of car wheels)


    glColor3f(0.2f, 0.2f, 0.2f);

    glBegin(GL_QUADS);

    glVertex2f(-10, -15);
    glVertex2f(500, -15);
    glVertex2f(500, 0);
    glVertex2f(-10, 0);

    glEnd();


    // TRAIN CONNECTOR LINES


    glLineWidth(3);

    glBegin(GL_LINES);

    glVertex2f(120, 0);
    glVertex2f(120, -25);

    glVertex2f(260, 0);
    glVertex2f(260, -25);

    glVertex2f(390, 0);
    glVertex2f(390, -25);

    glEnd();

    glPopMatrix();
}
void myDisplay()
{
    // SKY
    if (isNight)
    {
        glClearColor(0.05, 0.05, 0.15, 1.0);
    }
    else
    {
        glClearColor(0.53, 0.81, 0.92, 1.0);
    }

    glClear(GL_COLOR_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();



    // SUN
    if(!rainOn && !isNight)
    {
        if (sunAngle > 140)
        {
            glColor3f(1.0, 0.5, 0.2);
        }
        else if (sunAngle > 100)
        {
            glColor3f(1.0, 0.8, 0.3);
        }
        else
        {
            glColor3f(1.0, 1.0, 0.0);
        }

        glPushMatrix();

glTranslatef(sunX, sunY, 0.0f);
glScalef(sunScale, sunScale, 1.0f);

drawCircle(0, 0, 70);

glPopMatrix();
    }

    // MOON
    if (!rainOn && isNight)
    {
        glColor3f(0.9, 0.9, 0.8);

        drawCircle(500, 350, 50);

        // STARS
        glColor3f(1.0, 1.0, 1.0);

        glPointSize(3);

        glBegin(GL_POINTS);

        glVertex2f(-700, 450);
        glVertex2f(-600, 500);
        glVertex2f(-500, 420);
        glVertex2f(-300, 500);
        glVertex2f(-100, 450);
        glVertex2f(100, 520);
        glVertex2f(300, 430);
        glVertex2f(600, 480);

        glEnd();
    }
if(!isCity){
    // GRASS
    glBegin(GL_QUADS);

    if (isNight)
        glColor3f(0.05, 0.25, 0.05);
    else
        glColor3f(0.2, 0.6, 0.2);

    glVertex2f(-850, -500);
    glVertex2f(-200, -500);
    glVertex2f(-200, -150);
    glVertex2f(-850, -150);

    glEnd();

    // ROAD
    glBegin(GL_QUADS);

    if (isNight)
        glColor3f(0.25f, 0.20f, 0.15f);
    else
        glColor3f(0.65f, 0.55f, 0.45f);

    glVertex2f(-850, -400);
    glVertex2f(850, -400);
    glVertex2f(850, -600);
    glVertex2f(-850, -600);

    glEnd();

    // RIVER
    glBegin(GL_QUADS);

    if (isNight)
        glColor3f(0.05, 0.15, 0.3);
    else
        glColor3f(0.2, 0.5, 0.8);

    glVertex2f(-200, -400);
    glVertex2f(850, -400);
    glVertex2f(850, -150);
    glVertex2f(-200, -150);

    glEnd();

    for(float i=-200; i<850; i+=40)
{
    glBegin(GL_LINES);

    glColor3f(1.0,1.0,1.0);

    glVertex2f(i + waveOffset, -250);
    glVertex2f(i + 20 + waveOffset, -255);

    glEnd();
}





    // BOAT
    glPushMatrix();

    glTranslatef(boatX, 0.0f, 0.0f);

    // Hull
    glBegin(GL_POLYGON);

    if (isNight)
        glColor3f(0.25f, 0.12f, 0.03f);
    else
        glColor3f(0.55f, 0.27f, 0.07f);

    glVertex2f(100, -200);
    glVertex2f(160, -255);
    glVertex2f(285, -253);
    glVertex2f(330, -200);
    glVertex2f(295, -280);
    glVertex2f(160, -284);

    glEnd();

    // Mast
    glBegin(GL_QUADS);

    glColor3f(0.3f, 0.15f, 0.0f);

    glVertex2f(210, -220);
    glVertex2f(215, -220);
    glVertex2f(215, -150);
    glVertex2f(210, -150);

    glEnd();

    // Sail
    glBegin(GL_TRIANGLES);

    glColor3f(1.0f, 1.0f, 1.0f);

    glVertex2f(212, -150);
    glVertex2f(280, -200);
    glVertex2f(212, -200);

    glEnd();

    glPopMatrix();

  glBegin(GL_POLYGON);
    if(isNight) {
        glColor3f(0.25f, 0.12f, 0.03f);
    } else {
        glColor3f(0.55, 0.27, 0.07);
    }
    glVertex2f(-816.123, -275.951);
    glVertex2f(-788.728, -243.0769);
    glVertex2f(-739.417, -290.562);
    glVertex2f(-715.674, -246.729);
    glVertex2f(-677.321, -246.729);
    glVertex2f(-702.809, -319.783);
    glVertex2f(-700, -500);
    glVertex2f(-766.812, -507.89);
    glVertex2f(-774.117, -317.957);
    glEnd();


    // FISH
    drawFish(fish1X, -320);
   drawFish(fish2X, -350);
    drawFish(fish3X, -370);
   // ================= MULTIPLE TREES =================


     //Cycle
drawCycleWithMan(cycleX, -500, 1.0f);
drawCycleWithMan(cycleX-200, -450, 0.5f);
// Left side trees
for(int i = 0; i < 4; i++)
{
    drawTree(-750 + i * 150, 0, 1.5f);
}

drawTurbine(-200, -400, 1.0f);


drawHouse(-400, -400, 1.0f);
drawHouse(-200, -500, 0.5f);





    // CLOUDS

       drawCloud(cloud1X, 420, 1.0f);
       drawCloud(cloud2X, 420, 1.0f);
       drawCloud(cloud1X + 420, 500, 1.0f);
       drawCloud(cloud2X + 400, 470, 1.0f);


    // BIRDS
    if (!isNight)
    {
        drawBird(birdX, 300);
        drawBird(birdX + 80, 340);
        drawBird(birdX + 160, 310);
    }

    drawPlane(planeX, planeY, 0.8f);


      if(rainOn)
{
    if(isNight)
        glColor3f(0.6f, 0.6f, 1.0f);   // bluish rain at night
    else
        glColor3f(0.9f, 0.9f, 1.0f);   // bright rain at day

    glBegin(GL_LINES);

    for(int i = 0; i < MAX_RAIN; i++)
    {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i] + 5, rainY[i] - 10);
    }

    glEnd();
}
}

if(isCity)
{
     drawTrainLine(-850, 0, 1700, 200);

    drawCityRoad(-850, -200, 1700, 200);
    drawCar(carX, -380, 1.0f);
    drawCar(carX-500, -380, 1.0f);

    drawTrain(trainX, -180, 1.0f);

    drawCityBuilding(-850, -500, 180, 800);

    drawCityBuilding(-700, -500, 180, 700);
    drawCityBuilding(-650, -500, 200, 500);

    drawCityRoad(-850, -400, 1700, 200);
    drawCycleWithMan(cycleX-400, -500, 1.0f);
  drawCycleWithMan(cycleX-200, -500, 0.5f);


  // CLOUDS


       drawCloud(cloud1X, 420, 1.0f);
       drawCloud(cloud2X, 420, 1.0f);
       drawCloud(cloud1X + 420, 500, 1.0f);
       drawCloud(cloud2X + 400, 470, 1.0f);


    // BIRDS
    if (!isNight)
    {
        drawBird(birdX, 300);
        drawBird(birdX + 80, 340);
        drawBird(birdX + 160, 310);
    }
  drawPlane(planeX, planeY, 0.8f);




}

  if(rainOn)
{
     if(isNight)
        glColor3f(0.6f, 0.6f, 1.0f);   // bluish rain at night
    else
        glColor3f(0.9f, 0.9f, 1.0f);   // bright rain at day

    glBegin(GL_LINES);

    for(int i = 0; i < MAX_RAIN; i++)
    {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i] + 5, rainY[i] - 10);
    }

    glEnd();
}

    glFlush();
    glutSwapBuffers();
}



int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);

    glutInitWindowSize(1400, 800);
    glutInitWindowPosition(100,0);

    glutCreateWindow("Beautiful Graphics Scene");
    myInit();
    void initRain();
    glutDisplayFunc(myDisplay);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);



    glutTimerFunc(25, update, 0);



    // CONSOLE MESSAGE
    cout << "================ PLANE CONTROL ================" << endl;
    cout << "+  -> Increase Plane Speed" << endl;
    cout << "-  -> Decrease Plane Speed" << endl;
    cout << "w  -> Move Plane Up" << endl;
    cout << "s  -> Move Plane Down" << endl;
    cout << "d  -> Day Mode" << endl;
    cout << "n  -> Night Mode" << endl;
    cout << "a  -> Automatic Day/Night" << endl;
    cout << "r -> Toggle Rain\n";
    cout << "\n--------------- SCENE CONTROL ----------------" << endl;
     cout << "c-> City Scene" << endl;
     cout << "v-> Village Scene" << endl;

     cout << "\n--------------- CAR CONTROL ------------------" << endl;
     cout << "l-> Move Car Right" << endl;
    cout << "j -> Move Car Left" << endl;
    cout << "k-> Stop Car" << endl;
   cout << "i -> Start Car" << endl;

    cout << "\n--------------- TRAIN CONTROL ----------------" << endl;
    cout << "y -> Increase Train Speed" << endl;
    cout << "h-> Decrease Train Speed" << endl;
    cout << "p-> Stop Train" << endl;

    cout << "\n--------------- BOAT CONTROL ----------------" << endl;
   cout << "f -> Increase Boat Speed" << endl;
    cout << "g -> Decrease Boat Speed" << endl;
   cout << "b -> Stop Boat" << endl;
   cout << "m -> Start Boat" << endl;

   cout << "z -> Move Boat Right" << endl;
cout << "x -> Move Boat Left" << endl;

    cout << "===============================================" << endl;


    glutMainLoop();

    return 0;
}
