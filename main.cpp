#ifdef _WIN32
#include <windows.h>
#endif

#include <GL/glut.h>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <cmath>
#include <string>
#include <fstream>
#include <windows.h>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

using namespace std;

// ================= SETTINGS =================
const int WIDTH = 800;
const int HEIGHT = 600;
const int GRID = 20;

const int COLS = WIDTH / GRID;
const int ROWS = HEIGHT / GRID;

// ================= STRUCT =================
struct Point { int x, y; };

vector<Point> snake;
Point food, obstacle;

// ================= MENU BUTTON =================
struct Button
{
    float x, y, w, h;
    string label;
};

vector<Button> buttons;

// ================= STATE =================
enum Direction { UP, DOWN, LEFT, RIGHT };
Direction dir = RIGHT;

enum State { MENU, PLAYING, HELP, ABOUT };
State state = MENU;

bool paused = false;
bool gameOver = false;

int score = 0;
int highScore = 0;

float foodAnim = 0;

// ================= HIGH SCORE =================
void loadHighScore()
{
    ifstream f("highscore.dat");
    if (f.is_open()) f >> highScore;
}

void saveHighScore()
{
    ofstream f("highscore.dat");
    f << highScore;
}

// ================= SOUND =================
void beep(int type)
{
#ifdef _WIN32
    if(type==0){Beep(1000,50);Beep(1200,50);}
    if(type==1){Beep(600,120);}
#endif
}

// ================= UTIL =================
bool occupied(int x,int y)
{
    for(auto &s:snake)
        if(s.x==x && s.y==y)
            return true;
    return false;
}

// ================= FOOD =================
void createFood()
{
    do{
        food.x = rand()%COLS;
        food.y = rand()%ROWS;
    }while(occupied(food.x,food.y));
}

// ================= OBSTACLE =================
void createObstacle()
{
    do{
        obstacle.x = rand()%COLS;
        obstacle.y = rand()%ROWS;
    }while(occupied(obstacle.x,obstacle.y));
}

// ================= INIT GAME =================
void initGame()
{
    snake.clear();

    snake.push_back({10,10});
    snake.push_back({9,10});
    snake.push_back({8,10});

    dir = RIGHT;

    score = 0;
    paused = false;
    gameOver = false;

    createObstacle();
    createFood();
}

// ================= MENU =================
void initMenu()
{
    buttons.clear();

    buttons.push_back({300,380,200,40,"NEW GAME"});
    buttons.push_back({300,330,200,40,"CONTINUE"});
    buttons.push_back({300,280,200,40,"HELP"});
    buttons.push_back({300,230,200,40,"ABOUT"});
    buttons.push_back({300,180,200,40,"EXIT"});
}

// ================= DRAW HELP TEXT =================
void drawText(float x,float y,string t)
{
    glRasterPos2f(x,y);
    for(char c:t)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,c);
}

// ================= DRAW SHAPES =================
void drawCell(int x,int y)
{
    glBegin(GL_QUADS);
        glVertex2f(x,y);
        glVertex2f(x+GRID,y);
        glVertex2f(x+GRID,y+GRID);
        glVertex2f(x,y+GRID);
    glEnd();
}

void drawCircle(float cx,float cy,float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx,cy);

    for(int i=0;i<=30;i++)
    {
        float a = i*2*3.14159f/30;
        glVertex2f(cx+cos(a)*r, cy+sin(a)*r);
    }
    glEnd();
}

// ================= UI =================
void drawGrid()
{
    glColor3f(0.12,0.12,0.14);

    glBegin(GL_LINES);
    for(int x=0;x<=WIDTH;x+=GRID)
    {
        glVertex2f(x,0);
        glVertex2f(x,HEIGHT);
    }
    for(int y=0;y<=HEIGHT;y+=GRID)
    {
        glVertex2f(0,y);
        glVertex2f(WIDTH,y);
    }
    glEnd();
}

void drawBorder()
{
    glColor3f(1,1,1);
    glBegin(GL_LINE_LOOP);
        glVertex2f(0,0);
        glVertex2f(WIDTH,0);
        glVertex2f(WIDTH,HEIGHT);
        glVertex2f(0,HEIGHT);
    glEnd();
}

// ================= GAME =================
void drawSnake()
{
    for(size_t i=1;i<snake.size();i++)
    {
        glColor3f(0,0.8,0.2);
        drawCell(snake[i].x*GRID,snake[i].y*GRID);
    }

    Point h = snake.front();

    float cx = h.x*GRID + GRID/2;
    float cy = h.y*GRID + GRID/2;

    glColor3f(0,1,0.3);
    drawCircle(cx,cy,GRID/2);

    glColor3f(1,1,1);
    drawCircle(cx-4,cy+4,2);
    drawCircle(cx+4,cy+4,2);
}

void drawFood()
{
    float r = GRID/2 + sin(foodAnim)*3;

    glColor3f(1,0.8,0);
    drawCircle(food.x*GRID+GRID/2,
               food.y*GRID+GRID/2,
               r);
}

void drawObstacle()
{
    glColor3f(1,0.2,0.2);
    drawCircle(obstacle.x*GRID+GRID/2,
               obstacle.y*GRID+GRID/2,
               GRID/2);
}

// ================= MENU =================
void drawMenu()
{
    glColor3f(1,1,1);

    drawText(330,460,"SNAKE GAME");
    drawText(280,420,"HIGH SCORE: " + to_string(highScore));

    for(auto &b:buttons)
    {
        glColor3f(0.25,0.25,0.25);

        glBegin(GL_QUADS);
            glVertex2f(b.x,b.y);
            glVertex2f(b.x+b.w,b.y);
            glVertex2f(b.x+b.w,b.y+b.h);
            glVertex2f(b.x,b.y+b.h);
        glEnd();

        glColor3f(1,1,1);
        drawText(b.x+40,b.y+15,b.label);
    }
}

// ================= HELP =================
void drawHelp()
{
    glColor3f(1,1,1);

    drawText(320,500,"HELP");

    drawText(100,420,"WASD or Arrow Keys to move");
    drawText(100,380,"Eat food to grow");
    drawText(100,340,"Avoid walls, snake body and obstacle");
    drawText(100,300,"Press P to pause, R to restart");

    drawText(100,220,"Click mouse or press M to go back");
}

// ================= ABOUT =================
void drawAbout()
{
    glColor3f(1,1,1);

    drawText(320,500,"ABOUT");

    drawText(100,420,"Snake Game using OpenGL + GLUT");
    drawText(100,380,"Simple C++ graphics project");

    drawText(100,300,"Click mouse or press M to go back");
}

// ================= GAME LOGIC =================
void moveSnake()
{
    if(state!=PLAYING || paused || gameOver)
        return;

    Point head = snake.front();

    if(dir==UP) head.y++;
    if(dir==DOWN) head.y--;
    if(dir==LEFT) head.x--;
    if(dir==RIGHT) head.x++;

    // BORDER COLLISION (FIXED)
    if(head.x<0 || head.x>=COLS ||
       head.y<0 || head.y>=ROWS)
    {
        gameOver = true;
        beep(1);

        if(score>highScore)
        {
            highScore = score;
            saveHighScore();
        }
        return;
    }

    // self collision
    for(size_t i=1;i<snake.size();i++)
        if(snake[i].x==head.x && snake[i].y==head.y)
        {
            gameOver = true;
            beep(1);
            return;
        }

    // obstacle collision
    if(head.x==obstacle.x && head.y==obstacle.y)
    {
       gameOver = true;

PlaySound(TEXT("lvv7rmxz8d9-snake-9.wav"),
          NULL,
          SND_ASYNC);
        return;
    }

    snake.insert(snake.begin(),head);

 if(head.x==food.x && head.y==food.y)
{
    score+=10;

    PlaySound(TEXT("lvv7rmxz8d9-snake-9.wav"),
              NULL,
              SND_ASYNC);

    createFood();
}
    else
        snake.pop_back();
}

// ================= DISPLAY =================
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    if(state==MENU)
        drawMenu();
    else if(state==HELP)
        drawHelp();
    else if(state==ABOUT)
        drawAbout();
    else
    {
        drawGrid();
        drawBorder();
        drawSnake();
        drawFood();
        drawObstacle();

        glColor3f(1,1,1);
        drawText(10,580,
            "Score: " + to_string(score) +
            "  High: " + to_string(highScore));

        if(paused) drawText(350,300,"PAUSED");
        if(gameOver) drawText(330,320,"GAME OVER");
    }

    glutSwapBuffers();
}

// ================= TIMER =================
void timer(int)
{
    foodAnim += 0.2f;
    moveSnake();

    glutPostRedisplay();
    glutTimerFunc(120,timer,0);
}

// ================= MOUSE =================
void mouse(int button,int stateClick,int x,int y)
{
    if(button!=GLUT_LEFT_BUTTON || stateClick!=GLUT_DOWN)
        return;

    y = HEIGHT - y;

    // MENU CLICK
    if(state==MENU)
    {
        for(auto &b:buttons)
        {
            if(x>=b.x && x<=b.x+b.w &&
               y>=b.y && y<=b.y+b.h)
            {
                if(b.label=="NEW GAME")
                {
                    initGame();
                    state=PLAYING;
                }
                else if(b.label=="CONTINUE")
                    state=PLAYING;

                else if(b.label=="HELP")
                    state=HELP;

                else if(b.label=="ABOUT")
                    state=ABOUT;

                else if(b.label=="EXIT")
                    exit(0);
            }
        }
    }
    else
    {
        state = MENU;
    }
}

// ================= KEYBOARD =================
void keyboard(unsigned char key,int,int)
{
    if(key==27) exit(0);

    if(key=='m'||key=='M')
        state=MENU;

    if(state!=PLAYING) return;

    if(key=='p'||key=='P') paused=!paused;
    if(key=='r'||key=='R') initGame();

    if(gameOver) return;

    if(key=='w'&&dir!=DOWN) dir=UP;
    if(key=='s'&&dir!=UP) dir=DOWN;
    if(key=='a'&&dir!=RIGHT) dir=LEFT;
    if(key=='d'&&dir!=LEFT) dir=RIGHT;
}

// ================= INIT =================
void initGL()
{
    glClearColor(0.08,0.08,0.1,1);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0,WIDTH,0,HEIGHT);
}
// ================= SPECIAL KEYS (ARROWS) =================
void specialKeys(int key, int, int)
{
    if(state != PLAYING || gameOver)
        return;

    switch(key)
    {
        case GLUT_KEY_UP:
            if(dir != DOWN) dir = UP;
            break;

        case GLUT_KEY_DOWN:
            if(dir != UP) dir = DOWN;
            break;

        case GLUT_KEY_LEFT:
            if(dir != RIGHT) dir = LEFT;
            break;

        case GLUT_KEY_RIGHT:
            if(dir != LEFT) dir = RIGHT;
            break;
    }
}

// ================= MAIN =================
int main(int argc,char**argv)
{
    srand(time(0));

    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
    glutInitWindowSize(WIDTH,HEIGHT);
    glutCreateWindow("Snake Game");

    initGL();
    initMenu();
    loadHighScore();
    initGame();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutTimerFunc(120,timer,0);
    glutSpecialFunc(specialKeys);

    glutMainLoop();
}
