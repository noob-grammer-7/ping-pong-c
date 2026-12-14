#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <graphics.h>

// ---------------------------------------------------------------------------
// Constants
// ---------------------------------------------------------------------------

// playing field
const int SCREEN_W = 800;
const int SCREEN_H = 600;
const int CELL     = 20;           // size of one block (ball, paddle part, border)

// limits of the play area (inside the green border)
const int TOP_LIMIT    = 40;       // ball bounces when it is above this
const int BOTTOM_LIMIT = 540;      // ball bounces when it is below this
const int LEFT_GOAL    = 40;       // ball past this -> point for player 2
const int RIGHT_GOAL   = 740;      // ball past this -> point for player 1

// paddles
const int PADDLE_PARTS = 3;        // paddle is 3 blocks tall
const int PADDLE_MIN_Y = 20;
const int PADDLE_MAX_Y = 520;

// match
const int WIN_SCORE   = 5;         // first player to reach this wins
const int SERVE_WAIT  = 16;        // frames the ball waits before a serve (~0.8 s)

// keys
const int KEY_PAUSE = 'P';

// menu entries
enum MenuChoice { PLAY = 1, HELP = 2, QUIT = 3 };

// ball direction
enum DirX { LEFT = -1, RIGHT = 1 };
enum DirY { DOWN = -1, UP = 1 };

// ---------------------------------------------------------------------------
// Game objects
// ---------------------------------------------------------------------------

struct Ball
{
	int x, y;
	int dx;    // DirX
	int dy;    // DirY
};

struct Paddle
{
	int x;
	int top;   // y of the top block

	int bottom() const { return top + PADDLE_PARTS * CELL; }

	// true if the ball is level with one of the paddle's blocks
	bool facing(int ballY) const
	{
		for (int i = 0; i < PADDLE_PARTS; i++)
			if (top + i * CELL == ballY)
				return true;
		return false;
	}

	void moveUp()   { if (top > PADDLE_MIN_Y) top -= CELL; }
	void moveDown() { if (top < PADDLE_MAX_Y) top += CELL; }
};

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

MenuChoice menu();
void game();
void help();

// WinBGIm's outtextxy() takes a non-const char*, although it never changes the
// text. This wrapper accepts string literals without the deprecated conversion.
void drawText(int x, int y, const char* text)
{
	outtextxy(x, y, const_cast<char*>(text));
}

bool isKeyDown(int key)
{
	return (GetAsyncKeyState(key) & 0x8000) != 0;
}

// true only on the frame the key goes down, so holding a key acts as one press
bool keyPressed(int key, bool& wasDown)
{
	bool down    = isKeyDown(key);
	bool pressed = down && !wasDown;
	wasDown      = down;
	return pressed;
}

// waits until the given key is released, so one key press is not read twice
void waitForRelease(int key)
{
	while (isKeyDown(key))
		delay(10);
}

void waitForKey(int key)
{
	while (!isKeyDown(key))
		delay(20);
	waitForRelease(key);
}

void drawTitle()
{
	setcolor(WHITE);
	settextstyle(TRIPLEX_SCR_FONT, HORIZ_DIR, 7);
	drawText(SCREEN_W / 2 - 200, SCREEN_H / 2 - 200, "Ping-Pong");
}

// ---------------------------------------------------------------------------
// Main
// ---------------------------------------------------------------------------

int main()
{
	srand(static_cast<unsigned>(time(0)));
	initwindow(SCREEN_W + 8, SCREEN_H + 10, "Ping-Pong");

	for (;;)
	{
		MenuChoice choice = menu();

		if (choice == PLAY)
			game();
		else if (choice == HELP)
			help();
		else
			break;
	}

	closegraph();
	return 0;
}

// ---------------------------------------------------------------------------
// Menu
// ---------------------------------------------------------------------------

MenuChoice menu()
{
	static int choice = PLAY;    // remembered between visits to the menu

	const int cx = SCREEN_W / 2;
	const int cy = SCREEN_H / 2;

	// the key may still be held from the previous screen; don't count it as a new press
	bool upWas   = isKeyDown(VK_UP);
	bool downWas = isKeyDown(VK_DOWN);

	cleardevice();

	for (;;)
	{
		delay(20);

		if (keyPressed(VK_UP, upWas) && choice > PLAY)
			choice--;

		if (keyPressed(VK_DOWN, downWas) && choice < QUIT)
			choice++;

		drawTitle();

		settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);

		setcolor(choice == PLAY ? YELLOW : WHITE);
		drawText(cx - 60, cy, "Play Game");
		setcolor(choice == HELP ? YELLOW : WHITE);
		drawText(cx - 35, cy + 25, "Help");
		setcolor(choice == QUIT ? YELLOW : WHITE);
		drawText(cx - 35, cy + 50, "Quit");

		setcolor(LIGHTGRAY);
		drawText(cx - 250, cy + 255, "Note : Press arrow keys to choose the option and press Enter");

		if (isKeyDown(VK_RETURN))
		{
			waitForRelease(VK_RETURN);
			return static_cast<MenuChoice>(choice);
		}
	}
}

// ---------------------------------------------------------------------------
// Game
// ---------------------------------------------------------------------------

// puts the ball in the centre, ready to go towards the given side
// at a random height and in a random vertical direction
void serve(Ball& ball, DirX towards)
{
	const int rows = (BOTTOM_LIMIT - TOP_LIMIT) / CELL;    // possible starting rows

	ball.x  = SCREEN_W / 2;
	ball.y  = TOP_LIMIT + (rand() % (rows + 1)) * CELL;
	ball.dx = towards;
	ball.dy = (rand() % 2) ? UP : DOWN;
}

// writes a message in the middle of the screen
void drawBanner(const char* text)
{
	setcolor(YELLOW);
	settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 3);
	drawText(SCREEN_W / 2 - textwidth(const_cast<char*>(text)) / 2, SCREEN_H / 2 - 60, text);
}

// the delay between frames gets shorter as the rally gets longer
int frameDelay(int strikes)
{
	if (strikes <= 3)  return 50;
	if (strikes <= 6)  return 40;
	if (strikes <= 9)  return 30;
	if (strikes <= 12) return 20;
	if (strikes <= 15) return 15;
	return 10;
}

void drawFrame(const Ball& ball, const Paddle& p1, const Paddle& p2, int score1, int score2)
{
	char text[64];

	cleardevice();

	// border
	setfillstyle(SOLID_FILL, GREEN);
	bar(0, 0, SCREEN_W, CELL);                          // top
	bar(0, SCREEN_H - CELL, SCREEN_W, SCREEN_H);        // bottom
	bar(0, 0, CELL, SCREEN_H);                          // left
	bar(SCREEN_W - CELL, 0, SCREEN_W, SCREEN_H);        // right

	// dashed centre line
	setfillstyle(SOLID_FILL, DARKGRAY);
	for (int y = CELL; y < SCREEN_H - CELL; y += 2 * CELL)
		bar(SCREEN_W / 2 + CELL / 2 - 2, y, SCREEN_W / 2 + CELL / 2 + 2, y + CELL);

	// ball
	setfillstyle(SOLID_FILL, WHITE);
	bar(ball.x, ball.y, ball.x + CELL, ball.y + CELL);

	// paddles
	setfillstyle(SOLID_FILL, RED);
	bar(p1.x, p1.top, p1.x + CELL, p1.bottom());
	setfillstyle(SOLID_FILL, BLUE);
	bar(p2.x, p2.top, p2.x + CELL, p2.bottom());

	// score
	setcolor(WHITE);
	settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
	snprintf(text, sizeof text, "Player 1 : %d     Player 2 : %d", score1, score2);
	drawText(SCREEN_W / 2 - textwidth(text) / 2, 30, text);

	setcolor(DARKGRAY);
	snprintf(text, sizeof text, "First to %d wins   |   P - Pause   |   Esc - Quit match", WIN_SCORE);
	drawText(SCREEN_W / 2 - textwidth(text) / 2, SCREEN_H - CELL - 30, text);
}

void showResult(int score1, int score2)
{
	char text[64];
	const int cx = SCREEN_W / 2;
	const int cy = SCREEN_H / 2;

	setactivepage(0);
	setvisualpage(0);
	cleardevice();

	drawTitle();

	settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);
	setcolor(RED);
	snprintf(text, sizeof text, "Player 1 score : %d", score1);
	drawText(cx - 100, cy - 25, text);
	setcolor(BLUE);
	snprintf(text, sizeof text, "Player 2 score : %d", score2);
	drawText(cx - 100, cy, text);

	setcolor(YELLOW);
	if (score1 == score2)
		drawText(cx - 100, cy + 50, "Game Draw");
	else if (score1 > score2)
		drawText(cx - 100, cy + 50, "Player 1 won the match");
	else
		drawText(cx - 100, cy + 50, "Player 2 won the match");

	setcolor(DARKGRAY);
	drawText(cx - 140, cy + 260, "[Press Enter to return to the menu]");

	waitForKey(VK_RETURN);
}

void game()
{
	Ball   ball;
	Paddle p1   = { 40, 300 };     // red,  left
	Paddle p2   = { 740, 300 };    // blue, right

	int  score1    = 0;
	int  score2    = 0;
	int  strikes   = 0;            // hits in the current rally; makes the ball faster
	int  page      = 0;            // double buffering: draw on one page while the other is shown
	int  waitTimer = SERVE_WAIT;   // frames left before the ball starts moving
	bool paused    = false;
	bool pauseWas  = false;

	serve(ball, (rand() % 2) ? LEFT : RIGHT);

	for (;;)
	{
		// Escape ends the match early
		if (isKeyDown(VK_ESCAPE))
			break;

		// P pauses and resumes
		if (keyPressed(KEY_PAUSE, pauseWas))
		{
			paused = !paused;
			if (paused)
			{
				// draw "Paused" over the frame that is currently on screen
				setactivepage(1 - page);
				drawBanner("Paused - press P to continue");
			}
		}

		if (paused)
		{
			delay(20);
			continue;
		}

		// controls
		if (isKeyDown(VK_TAB))     p1.moveUp();
		if (isKeyDown(VK_CONTROL)) p1.moveDown();
		if (isKeyDown(VK_UP))      p2.moveUp();
		if (isKeyDown(VK_DOWN))    p2.moveDown();

		// before a serve the ball waits in the centre
		if (waitTimer > 0)
		{
			waitTimer--;

			setactivepage(page);
			drawFrame(ball, p1, p2, score1, score2);
			drawBanner("Get ready!");
			setvisualpage(page);
			page = 1 - page;

			delay(frameDelay(0));
			continue;
		}

		const bool atPaddle1 = (p1.x + CELL == ball.x);
		const bool atPaddle2 = (p2.x == ball.x + CELL);

		// front hits
		if (atPaddle1 && p1.facing(ball.y)) { ball.dx = RIGHT; strikes++; }
		if (atPaddle2 && p2.facing(ball.y)) { ball.dx = LEFT;  strikes++; }

		// corner hits: the ball is deflected away from the paddle's edge
		if (atPaddle1 && p1.top == ball.y + CELL)  { ball.dx = RIGHT; ball.dy = UP;   strikes++; }
		if (atPaddle1 && p1.bottom() == ball.y)    { ball.dx = RIGHT; ball.dy = DOWN; strikes++; }
		if (atPaddle2 && p2.top == ball.y + CELL)  { ball.dx = LEFT;  ball.dy = UP;   strikes++; }
		if (atPaddle2 && p2.bottom() == ball.y)    { ball.dx = LEFT;  ball.dy = DOWN; strikes++; }

		// move along X
		ball.x += CELL * ball.dx;

		// move along Y, bouncing off the top and bottom borders
		if (ball.dy == UP)
		{
			if (ball.y < TOP_LIMIT) ball.dy = DOWN;
			else                    ball.y -= CELL;
		}
		else
		{
			if (ball.y > BOTTOM_LIMIT) ball.dy = UP;
			else                       ball.y += CELL;
		}

		// scoring: the player who missed receives the next serve
		if (ball.x < LEFT_GOAL || ball.x > RIGHT_GOAL)
		{
			const bool player1Missed = (ball.x < LEFT_GOAL);

			if (player1Missed) score2++;
			else               score1++;

			if (score1 >= WIN_SCORE || score2 >= WIN_SCORE)
				break;

			strikes   = 0;
			waitTimer = SERVE_WAIT;
			serve(ball, player1Missed ? LEFT : RIGHT);
		}

		// draw on the hidden page, then show it
		setactivepage(page);
		drawFrame(ball, p1, p2, score1, score2);
		setvisualpage(page);
		page = 1 - page;

		delay(frameDelay(strikes));
	}

	waitForRelease(VK_ESCAPE);
	showResult(score1, score2);
}

// ---------------------------------------------------------------------------
// Help
// ---------------------------------------------------------------------------

void help()
{
	const int cx = SCREEN_W / 2;
	const int cy = SCREEN_H / 2;

	cleardevice();
	drawTitle();

	settextstyle(SANS_SERIF_FONT, HORIZ_DIR, 1);

	// player 1
	setcolor(RED);
	setfillstyle(SOLID_FILL, RED);
	bar(cx - 250, cy - 25, cx - 230, cy + 100);
	drawText(cx - 220, cy - 25, "Red  - Player 1");
	drawText(cx - 220, cy + 25, "Control for player 1 : ");
	drawText(cx - 220, cy + 50, "Tab     - Up");
	drawText(cx - 220, cy + 75, "Control - Down");

	// player 2
	setcolor(BLUE);
	setfillstyle(SOLID_FILL, BLUE);
	bar(cx + 255, cy - 25, cx + 275, cy + 100);
	drawText(cx + 65, cy - 25, "Blue - Player 2");
	drawText(cx + 65, cy + 25, "Control for player 2 : ");
	drawText(cx + 65, cy + 50, "Up Arrow    - Up");
	drawText(cx + 65, cy + 75, "Down Arrow  - Down");

	// rules
	setcolor(LIGHTGRAY);
	drawText(cx - 250, cy + 125, "Rules :");
	drawText(cx - 250, cy + 150, "1. Missing the ball gives a point to the other player");
	drawText(cx - 250, cy + 175, "2. The first player to reach 5 points wins the match");
	drawText(cx - 250, cy + 200, "3. P pauses the game, Escape ends the match early");

	setcolor(DARKGRAY);
	drawText(cx - 120, cy + 260, "[Press Escape key to continue]");

	waitForKey(VK_ESCAPE);
}
