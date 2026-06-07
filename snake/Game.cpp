#include "Game.h"
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <cstring>
using namespace std;

Game::Game():snake(COLS/2,ROWS/2),score(0),speed(120),isGameOver(false),isWin(false){loadHighScore();}
Game::~Game(){saveHighScore();closegraph();}
int Game::gameToX(int c)const{return c*CELL_SIZE;}
int Game::gameToY(int r)const{return UI_HEIGHT+r*CELL_SIZE;}
void Game::loadHighScore(){ifstream f("highscore.dat");if(f.is_open()){f>>highScore;f.close();}else highScore=0;}
void Game::saveHighScore(){if(score>highScore){ofstream f("highscore.dat");if(f.is_open()){f<<score;f.close();}}}

void Game::showStartScreen(){
    initgraph(WIN_WIDTH,WIN_HEIGHT); setbkcolor(RGB(30,30,50)); cleardevice();
    setlinecolor(RGB(100,100,150)); setlinestyle(PS_SOLID,2);
    rectangle(10,10,WIN_WIDTH-10,WIN_HEIGHT-10);
    for(int i=0;i<20;++i){setfillcolor(RGB(50+i*2,40+i,80+i*3));solidrectangle(WIN_WIDTH/2-150+i*2,80+i,WIN_WIDTH/2+150-i*2,160-i);}
    settextstyle(48,0,"Microsoft YaHei");settextcolor(RGB(255,215,0));setbkmode(TRANSPARENT);
    outtextxy(WIN_WIDTH/2-96,90,"贪 吃 蛇");
    settextstyle(18,0,"Microsoft YaHei");settextcolor(RGB(180,180,220));
    outtextxy(WIN_WIDTH/2-120,165,"面向对象程序设计课程设计");
    settextstyle(16,0,"Microsoft YaHei");settextcolor(RGB(200,200,200));
    outtextxy(WIN_WIDTH/2-155,210,"游 戏 规 则");
    outtextxy(WIN_WIDTH/2-155,234,"");
    outtextxy(WIN_WIDTH/2-155,258,"  使用方向键控制蛇的移动");
    outtextxy(WIN_WIDTH/2-155,282,"  吃到食物可增加长度和得分");
    outtextxy(WIN_WIDTH/2-155,306,"  撞墙或撞到自己则游戏结束");
    outtextxy(WIN_WIDTH/2-155,330,"  按 P 键可以暂停");
    settextstyle(20,0,"Microsoft YaHei");settextcolor(RGB(100,255,100));
    outtextxy(WIN_WIDTH/2-110,WIN_HEIGHT-60,"按任意键进入难度选择");
    while(GetAsyncKeyState(VK_RETURN)>=0&&GetAsyncKeyState(VK_SPACE)>=0&&GetAsyncKeyState(VK_ESCAPE)>=0)Sleep(50);
    Sleep(200);for(int v=0x08;v<=0x5A;++v)GetAsyncKeyState(v);
}

int Game::selectDifficulty(){
    int ch=2;const char* items[]={"简单","中等","困难"};const char* descs[]={"速度较慢，适合新手","速度适中，推荐选择","速度较快，挑战反应"};
    auto draw=[&](){
        cleardevice();setbkcolor(RGB(30,30,50));
        settextstyle(36,0,"Microsoft YaHei");settextcolor(RGB(255,215,0));setbkmode(TRANSPARENT);
        outtextxy(WIN_WIDTH/2-90,40,"选择难度");
        setlinecolor(RGB(100,100,150));line(WIN_WIDTH/2-120,85,WIN_WIDTH/2+120,85);
        for(int i=0;i<3;++i){int y=130+i*80;
            setfillcolor(i==ch-1?RGB(60,100,180):RGB(50,50,70));setlinecolor(i==ch-1?RGB(100,150,255):RGB(80,80,100));
            solidrectangle(WIN_WIDTH/2-130,y,WIN_WIDTH/2+130,y+60);rectangle(WIN_WIDTH/2-130,y,WIN_WIDTH/2+130,y+60);
            settextstyle(24,0,"Microsoft YaHei");settextcolor(i==ch-1?RGB(255,255,100):RGB(180,180,200));setbkmode(TRANSPARENT);
            outtextxy(WIN_WIDTH/2-30,y+14,items[i]);settextstyle(14,0,"Microsoft YaHei");
            settextcolor(i==ch-1?RGB(180,200,255):RGB(120,120,140));outtextxy(WIN_WIDTH/2-80,y+42,descs[i]);}
        settextstyle(16,0,"Microsoft YaHei");settextcolor(RGB(150,150,150));
        outtextxy(WIN_WIDTH/2-120,WIN_HEIGHT-40,"↑ ↓ 选择    Enter 确认");};
    while(1){draw();Sleep(80);
        if(GetAsyncKeyState(VK_UP)&0x8000){if(ch>1)ch--;while(GetAsyncKeyState(VK_UP)&0x8000)Sleep(30);}
        if(GetAsyncKeyState(VK_DOWN)&0x8000){if(ch<3)ch++;while(GetAsyncKeyState(VK_DOWN)&0x8000)Sleep(30);}
        if(GetAsyncKeyState(VK_RETURN)&0x8000)break;
        if(GetAsyncKeyState('1')&0x8000){ch=1;break;}if(GetAsyncKeyState('2')&0x8000){ch=2;break;}if(GetAsyncKeyState('3')&0x8000){ch=3;break;}}
    switch(ch){case 1:return 160;case 2:return 110;case 3:return 60;default:return 110;}
}

void Game::handleInput(){
    if(GetAsyncKeyState(VK_UP)&0x8001)snake.setDirection(DIR_UP);
    if(GetAsyncKeyState(VK_DOWN)&0x8001)snake.setDirection(DIR_DOWN);
    if(GetAsyncKeyState(VK_LEFT)&0x8001)snake.setDirection(DIR_LEFT);
    if(GetAsyncKeyState(VK_RIGHT)&0x8001)snake.setDirection(DIR_RIGHT);
    // WASD 同样支持
    if(GetAsyncKeyState('W')&0x8001)snake.setDirection(DIR_UP);
    if(GetAsyncKeyState('A')&0x8001)snake.setDirection(DIR_LEFT);
    if(GetAsyncKeyState('S')&0x8001)snake.setDirection(DIR_DOWN);
    if(GetAsyncKeyState('D')&0x8001)snake.setDirection(DIR_RIGHT);
    if(GetAsyncKeyState('P')&0x8000||GetAsyncKeyState('p')&0x8000){
        while(GetAsyncKeyState('P')&0x8000||GetAsyncKeyState('p')&0x8000)Sleep(30);
        setfillcolor(RGB(30,30,30));solidrectangle(WIN_WIDTH/2-80,WIN_HEIGHT/2-30,WIN_WIDTH/2+80,WIN_HEIGHT/2+30);
        settextstyle(24,0,"Microsoft YaHei");settextcolor(RGB(255,255,0));setbkmode(TRANSPARENT);
        outtextxy(WIN_WIDTH/2-40,WIN_HEIGHT/2-10,"PAUSED");
        settextstyle(16,0,"Microsoft YaHei");settextcolor(RGB(200,200,200));
        outtextxy(WIN_WIDTH/2-55,WIN_HEIGHT/2+5,"Press any key");
        Sleep(200);while(1){Sleep(30);bool hit=false;
            for(int v=0x08;v<=0x5A;++v)if(GetAsyncKeyState(v)&0x8000){hit=true;break;}
            if(GetAsyncKeyState(VK_UP)&0x8000||GetAsyncKeyState(VK_DOWN)&0x8000||GetAsyncKeyState(VK_LEFT)&0x8000||GetAsyncKeyState(VK_RIGHT)&0x8000||GetAsyncKeyState(VK_SPACE)&0x8000||GetAsyncKeyState(VK_RETURN)&0x8000||GetAsyncKeyState(VK_ESCAPE)&0x8000)hit=true;
            if(hit)break;}}
    if(GetAsyncKeyState(VK_ESCAPE)&0x8000)isGameOver=true;
}

void Game::updateLogic(){
    Point nh=snake.getNextHead();int nx=nh.getX(),ny=nh.getY();
    if(nx<0||nx>=COLS||ny<0||ny>=ROWS){isGameOver=true;return;}
    if(nh==food.getPosition()){score+=10;snake.markGrow();
        if(snake.getBody().size()>=(size_t)(COLS*ROWS)){isWin=true;isGameOver=true;return;}
        food.spawn(COLS,ROWS,snake.getBody());}
    snake.move();if(snake.checkSelfCollision())isGameOver=true;
}

void Game::drawBackground() const {
    for(int r=0;r<ROWS;++r)for(int c=0;c<COLS;++c)
        setfillcolor((r+c)%2==0?RGB(235,235,210):RGB(225,225,200)),
        solidrectangle(gameToX(c),gameToY(r),gameToX(c)+CELL_SIZE,gameToY(r)+CELL_SIZE);
}

void Game::drawBorder() const {
    setlinecolor(RGB(80,80,80));setlinestyle(PS_SOLID,3);
    rectangle(gameToX(0),gameToY(0),gameToX(COLS-1)+CELL_SIZE,gameToY(ROWS-1)+CELL_SIZE);
    setlinestyle(PS_SOLID,1);
}

void Game::drawSnake() const {
    const auto& b=snake.getBody();
    for(size_t i=0;i<b.size();++i){int c=b[i].getX(),r=b[i].getY();if(c<0||c>=COLS||r<0||r>=ROWS)continue;
        setfillcolor(i==0?snake.getHeadColor():snake.getBodyColor());
        solidrectangle(gameToX(c)+1,gameToY(r)+1,gameToX(c)+CELL_SIZE-1,gameToY(r)+CELL_SIZE-1);
        if(i==0){int cx=gameToX(c)+CELL_SIZE/2,cy=gameToY(r)+CELL_SIZE/2,e1x,e1y,e2x,e2y;
            switch(snake.getDirection()){
                case DIR_UP:e1x=cx-4;e1y=cy-4;e2x=cx+4;e2y=cy-4;break;
                case DIR_DOWN:e1x=cx-4;e1y=cy+4;e2x=cx+4;e2y=cy+4;break;
                case DIR_LEFT:e1x=cx-4;e1y=cy-4;e2x=cx-4;e2y=cy+4;break;
                case DIR_RIGHT:e1x=cx+4;e1y=cy-4;e2x=cx+4;e2y=cy+4;break;
                default:e1x=cx-4;e1y=cy-4;e2x=cx+4;e2y=cy-4;}
            setfillcolor(RGB(255,255,255));solidcircle(e1x,e1y,3);solidcircle(e2x,e2y,3);
            setfillcolor(RGB(0,0,0));solidcircle(e1x,e1y,1);solidcircle(e2x,e2y,1);}}
}

void Game::drawFood() const {
    Point p=food.getPosition();int cx=gameToX(p.getX())+CELL_SIZE/2,cy=gameToY(p.getY())+CELL_SIZE/2,r=CELL_SIZE/2-2;
    setfillcolor(RGB(220,50,50));solidcircle(cx,cy,r);
    setfillcolor(RGB(255,200,200));solidcircle(cx-r/3,cy-r/3,r/4);
}

void Game::drawUI() const {
    setfillcolor(RGB(40,40,40));solidrectangle(0,0,WIN_WIDTH,UI_HEIGHT);
    setlinecolor(RGB(80,80,80));line(0,UI_HEIGHT-1,WIN_WIDTH,UI_HEIGHT-1);
    settextstyle(20,0,"Microsoft YaHei");setbkmode(TRANSPARENT);char s[60];
    settextcolor(RGB(255,255,255));sprintf(s,"得分: %d",score);outtextxy(15,12,s);
    settextcolor(RGB(255,215,0));sprintf(s,"最高: %d",highScore);outtextxy(15,30,s);
    settextcolor(RGB(150,200,255));sprintf(s,"长度: %d",(int)snake.getBody().size());outtextxy(185,12,s);
    const char* d=speed>=150?"简单":speed>=100?"中等":"困难";
    settextcolor(RGB(200,200,200));sprintf(s,"难度: %s",d);outtextxy(185,30,s);
    settextcolor(RGB(120,120,120));settextstyle(14,0,"Microsoft YaHei");
    outtextxy(WIN_WIDTH-225,14,"WASD/方向键移动");
    outtextxy(WIN_WIDTH-225,32,"P暂停 / ESC退出");
}

int Game::selectColor() {
    int ch = 0;
    const char* names[] = { "绿色", "蓝色", "紫色", "橙色" };
    const COLORREF colors[] = { RGB(0,220,0), RGB(0,120,255), RGB(200,0,255), RGB(255,150,0) };
    auto draw = [&]() {
        cleardevice(); setbkcolor(RGB(30,30,50));
        settextstyle(36,0,"Microsoft YaHei"); settextcolor(RGB(255,215,0)); setbkmode(TRANSPARENT);
        outtextxy(WIN_WIDTH/2-90,40,"选择颜色");
        setlinecolor(RGB(100,100,150)); line(WIN_WIDTH/2-180,85,WIN_WIDTH/2+180,85);
        for (int i = 0; i < 4; ++i) {
            int x = WIN_WIDTH/2-150 + i*100, y = 130;
            setfillcolor(i==ch?RGB(60,80,140):RGB(40,40,60));
            setlinecolor(RGB(150,150,200));
            solidrectangle(x, y, x+80, y+80); rectangle(x, y, x+80, y+80);
            setfillcolor(colors[i]);
            solidcircle(x+40, y+40, 20);
            settextstyle(18,0,"Microsoft YaHei");
            settextcolor(i==ch?RGB(255,255,100):RGB(180,180,200)); setbkmode(TRANSPARENT);
            outtextxy(x+15, y+90, names[i]);
        }
        settextstyle(16,0,"Microsoft YaHei"); settextcolor(RGB(150,150,150));
        outtextxy(WIN_WIDTH/2-120,WIN_HEIGHT-40,"← → 选择    Enter 确认");
    };
    while (1) { draw(); Sleep(80);
        if (GetAsyncKeyState(VK_LEFT)&0x8000) { if(ch>0)ch--; while(GetAsyncKeyState(VK_LEFT)&0x8000)Sleep(30); }
        if (GetAsyncKeyState(VK_RIGHT)&0x8000) { if(ch<3)ch++; while(GetAsyncKeyState(VK_RIGHT)&0x8000)Sleep(30); }
        if (GetAsyncKeyState(VK_RETURN)&0x8000) break;
    }
    return ch;
}

void Game::run(){
    speed=selectDifficulty();srand((unsigned)time(NULL));
    snake.setColorByIndex(selectColor());cleardevice();
    SetWindowTextA(GetHWnd(),"贪吃蛇 v2.0");
    food.spawn(COLS,ROWS,snake.getBody());
    while(!isGameOver){BeginBatchDraw();handleInput();updateLogic();
        drawBackground();drawBorder();drawFood();drawSnake();drawUI();EndBatchDraw();Sleep(speed);}
    if(score>highScore)highScore=score;saveHighScore();showGameOver();
}

void Game::showGameOver(){
    for(int i=0;i<10;++i){setfillcolor(RGB(25*i,25*i,25*i));solidrectangle(0,0,WIN_WIDTH,WIN_HEIGHT);FlushBatchDraw();Sleep(20);}
    int px=WIN_WIDTH/2-150,py=WIN_HEIGHT/2-100,pw=300,ph=200;
    setfillcolor(RGB(40,40,60));solidrectangle(px,py,px+pw,py+ph);
    setlinecolor(RGB(150,150,200));setlinestyle(PS_SOLID,2);
    rectangle(px,py,px+pw,py+ph);setlinestyle(PS_SOLID,1);
    settextstyle(30,0,"Microsoft YaHei");setbkmode(TRANSPARENT);
    settextcolor(isWin?RGB(100,255,100):RGB(255,100,100));
    outtextxy(px+75,py+15,isWin?"胜 利!":"游戏结束");
    settextstyle(20,0,"Microsoft YaHei");char s[50];
    settextcolor(RGB(255,255,200));sprintf(s,"最终得分: %d",score);outtextxy(px+85,py+70,s);
    settextcolor(RGB(200,200,100));sprintf(s,"历史最高: %d",highScore);outtextxy(px+85,py+100,s);
    settextcolor(RGB(150,200,255));sprintf(s,"蛇身长度: %d",(int)snake.getBody().size());outtextxy(px+85,py+130,s);
    settextstyle(16,0,"Microsoft YaHei");settextcolor(RGB(180,180,180));
    outtextxy(px+45,py+168,"R 重新开始    ESC 退出");
    FlushBatchDraw();
    while(1){Sleep(80);
        if(GetAsyncKeyState('R')&0x8000){while(GetAsyncKeyState('R')&0x8000)Sleep(30);
            snake=Snake(COLS/2,ROWS/2);score=0;isGameOver=false;isWin=false;
            speed=selectDifficulty();cleardevice();food.spawn(COLS,ROWS,snake.getBody());run();return;}
        if(GetAsyncKeyState(VK_ESCAPE)&0x8000){while(GetAsyncKeyState(VK_ESCAPE)&0x8000)Sleep(30);
            cleardevice();setbkcolor(RGB(30,30,50));
            settextstyle(28,0,"Microsoft YaHei");settextcolor(RGB(200,200,200));setbkmode(TRANSPARENT);
            outtextxy(WIN_WIDTH/2-90,WIN_HEIGHT/2-20,"感谢游玩！");Sleep(1500);return;}}
}
