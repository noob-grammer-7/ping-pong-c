#include <stdio.h>
#include <conio.h>
#include <graphics.h>

int menu();
void game();
void help();

int x=800,y=600,choice=0;

int main(int argc, char** argv) 
{
	int gd=DETECT,gm;
	
	initwindow(808,610);
	
	while(choice!=3)
	{
		choice=menu();
	
		if(choice==1)
			game();
		else if(choice==2)
			help();
		else if(choice==3)
			exit(0);
		else
			choice=0;
		
		getch();
		system("cls");
	}
	getch();
	closegraph();
	return 0;
}

int menu()
{
	for(;;)
	{
		delay(250);
		
		setcolor(WHITE);
		settextstyle(7,HORIZ_DIR,7);
		outtextxy(x/2-200,y/2-200,"Ping-Pong");
		
		if(GetAsyncKeyState(VK_UP))
		{
			if(choice>1)
				choice--;
		}
	
		if(GetAsyncKeyState(VK_DOWN))
		{
			if(choice<=2)
				choice++;
		}
		
		settextstyle(3,HORIZ_DIR,1);
		if(choice==1)
		{
			setcolor(YELLOW);
			outtextxy(x/2-60,y/2,"Play Game");
			setcolor(WHITE);
			outtextxy(x/2-35,y/2+25,"Help");
			outtextxy(x/2-35,y/2+50,"Quit");
		}
		
		else if(choice==2)
		{
			setcolor(YELLOW);
			outtextxy(x/2-35,y/2+25,"Help");
			setcolor(WHITE);
			outtextxy(x/2-60,y/2,"Play Game");
			outtextxy(x/2-35,y/2+50,"Quit");		
		}
		else if (choice==3)
		{
			setcolor(YELLOW);
			outtextxy(x/2-35,y/2+50,"Quit");
			setcolor(WHITE);
			outtextxy(x/2-60,y/2,"Play Game");
			outtextxy(x/2-35,y/2+25,"Help");
		}
		else
		{
			outtextxy(x/2-60,y/2,"Play Game");
			outtextxy(x/2-35,y/2+25,"Help");
			outtextxy(x/2-35,y/2+50,"Quit");
			choice=0;	
		}
		
		setcolor(LIGHTGRAY);
		outtextxy(x/2-250,y/2+255,"Note : Press arrow keys to choose the option and press Enter");
		
		if(GetAsyncKeyState(VK_RETURN))
			return choice;
	}
	getch();
}

void game()
{
	int 
	count=0,
	c,
		
	//count_x & count_y are for determining the direction of ball
	count_x=1,  
	count_y=-1,
	
	//initial position of ball
	ball_x=400, 
	ball_y=300,

	//paddle1
	paddle1_x=40 ,
	paddle1_y1=300,
	paddle1_y2=320,
	paddle1_y3=340,
	paddle1_y4=360,
		
	//paddle2
	paddle2_x=740 ,
	paddle2_y1=300,
	paddle2_y2=320,
	paddle2_y3=340,
	paddle2_y4=360,
		
	//initial score of players
	score_player1=0,		
	score_player2=0,
	
	//playcount is for counting the number of total strikes by both players
	playcount=0;						 			
	
	//for running the loope infinitely untill untill the condition for termination of game is reached
	for(;;)
	{
		setfillstyle(1,BLACK);
		floodfill(1,1,BROWN);
		
		//border
		setfillstyle(1,GREEN);
		bar(0,0,800,20);				//top    border
		bar(0,580,800,600);				//bottom border
		bar(0,0,20,600);				//left   border
		bar(780,0,800,600);				//right  border
		
		//ball
		getpixel(ball_x,ball_y);
		bar(ball_x,ball_y,ball_x+20,ball_y+20);
		
		//hit test for player 1
		if (paddle1_x+20==ball_x && paddle1_y1==ball_y || 
			paddle1_x+20==ball_x && paddle1_y2==ball_y || 
			paddle1_x+20==ball_x && paddle1_y3==ball_y)
		{
			count_x=1;
			playcount++;
		}
		
		//hit test for player 2
		if (paddle2_x==ball_x+20 && paddle2_y1==ball_y || 
			paddle2_x==ball_x+20 && paddle2_y2==ball_y || 
			paddle2_x==ball_x+20 && paddle2_y3==ball_y)
		{
			count_x=-1;
			playcount++;
		}
		
		//side hit player1
		if (paddle1_x+20==ball_x && paddle1_y1==ball_y+20)
		{
			count_x=1;
			count_y=1;
			playcount++;
		}
		if (paddle1_x+20==ball_x && paddle1_y3+20==ball_y)
		{
			count_x=1;
			count_y=-1;
			playcount++;
		}
		
		//side hit player 2
		if (paddle2_x==ball_x+20 && paddle2_y1==ball_y+20)
		{
			count_x=-1;
			count_y=1;
			playcount++;
		}
		
		if (paddle2_x==ball_x+20 && paddle2_y3+20==ball_y)
		{
			count_x=-1;
			count_y=-1;
			playcount++;
		}
				
		//case : ball is moving in positive X-axis and positive Y-axis
		if(count_x==1 && count_y==1)
		{
			if (ball_x>740 )
				count_x=-1;
			else
				ball_x+=20;
			
			if (ball_y<40)
				count_y=-1;				
			else
				ball_y-=20;				
		}
		
		//case : ball is moving in positive X-axis and negative Y-axis
		if(count_x==1 && count_y==-1 )
		{
			if (ball_x>=760)
				count_x=-1;
			else
				ball_x+=20;
							
			if (ball_y>540 )
				count_y=1;				
			else
				ball_y+=20;
		}
		
		//case : ball is moving in negative X-axis and negative Y-axis
		if (count_x==-1 & count_y==-1)
		{			
			if (ball_x<40)
				count_x=1;
			else
				ball_x-=20;						
			
			if (ball_y>540)
				count_y=1;	
			else
				ball_y+=20;
		}
		
		//case : ball is moving in negative X-axis and positive Y-axis	
		if (count_x==-1 & count_y==1)
		{			
			if (ball_x<40)
				count_x=1;
			else
				ball_x-=20;						
						
			if (ball_y<40 )
				count_y=-1;	
			else
				ball_y-=20;
		}
		
		//checking if the ball touches the player 1 boundry
		if(ball_x<40)
		{
			ball_x=720;
			ball_y=120;
			score_player2+=1;	//updates score of player 2
			playcount=0;
			count++;
		}
		
		//checking if the ball touches the player 2 boundry		
		if (ball_x>740)			 
		{
			ball_x=40;			
			ball_y=120;
			score_player1+=1;	//updates score of player 1
			playcount=0;
			count++;
		}
		
		if(count>=5)
		{
			setfillstyle(1,BLACK);
			floodfill(50,50,WHITE);
			break;
		}
		
		//paddle 1
		setfillstyle(1,RED);
		getpixel(paddle1_x,paddle1_y1);
		getpixel(paddle1_x,paddle1_y2);
		getpixel(paddle1_x,paddle1_y3);
		
		bar(paddle1_x,paddle1_y1,paddle1_x+20,paddle1_y1+20);
		bar(paddle1_x,paddle1_y2,paddle1_x+20,paddle1_y2+20);
		bar(paddle1_x,paddle1_y3,paddle1_x+20,paddle1_y3+20);
		
		//paddle 2
		setfillstyle(1,BLUE);
		getpixel(paddle2_x,paddle2_y1);
		getpixel(paddle2_x,paddle2_y2);
		getpixel(paddle2_x,paddle2_y3);
		
		bar(paddle2_x,paddle2_y1,paddle2_x+20,paddle2_y1+20);
		bar(paddle2_x,paddle2_y2,paddle2_x+20,paddle2_y2+20);
		bar(paddle2_x,paddle2_y3,paddle2_x+20,paddle2_y3+20);
			
		//controls for player 1
		if (GetAsyncKeyState(VK_TAB))
		{
				if(paddle1_y1>20)
				{
					paddle1_y1-=20;
					paddle1_y2-=20;
					paddle1_y3-=20;
					paddle1_y4+=20;
				}
		}
		
		if (GetAsyncKeyState(VK_CONTROL))	
		{
				if(paddle1_y1<520)
				{
					paddle1_y1+=20;
					paddle1_y2+=20;
					paddle1_y3+=20;
					paddle1_y4+=20;
				}
		}
		
		//controls for player 2
		if (GetAsyncKeyState(VK_UP))
		{
			if(paddle2_y1>20)
			{
				paddle2_y1-=20;
				paddle2_y2-=20;
				paddle2_y3-=20;
				paddle2_y4-=20;
			}
		}
		
		if (GetAsyncKeyState(VK_DOWN))
		{
			if(paddle2_y1<520)
			{
				paddle2_y1+=20;
				paddle2_y2+=20;
				paddle2_y3+=20;
				paddle2_y4+=20;
			}
		}
		
		//closing the program on pressing ESCAPE key
		if(GetAsyncKeyState(VK_ESCAPE))
			break;
		
		//for chnaging the speed of ball
		if(playcount<=3)
			delay(50);
		else if(playcount<=6)
			delay(40);	
		else if(playcount<=9)
			delay(30);
		else if(playcount<=12)
			delay(20);
		else if(playcount<=15)
			delay(15);
		else if(playcount<=18)
			delay(10);
		else
			c=1;
	}
	
	printf("\nPlayer 1 score : %d\n",score_player1);
	
	printf("Player 2 score : %d\n",score_player2/2);
	
	if(score_player1==score_player2/2)
		printf("Game draw");
	else if(score_player1>score_player2/2)
		printf("Player 1 won the match");
	else	
		printf("Player 2 won the match");
	
	getch();
	
	//for graphical interface
	while(1)
	{
		if(score_player1==score_player2)
			outtextxy(x/2-20,y/2,"Game Draw");	
		else if(score_player1>score_player2)
			outtextxy(x/2-100,y/2,"Player 1 won the match");
		else	
			outtextxy(x/2-100,y/2,"Player 2 won the match");
		
		setfillstyle(1,BLACK);
		floodfill(25,25,BROWN);	
		
		if(GetAsyncKeyState(VK_RETURN))
			break;
	}
}

//menu
void help()
{
	setfillstyle(1,BLACK);
	floodfill(20,20,BROWN);
	
	while(1)
	{
		setcolor(WHITE);	
		settextstyle(7,HORIZ_DIR,7);
		outtextxy(x/2-200,y/2-200,"Ping-Pong");
	
		setcolor(RED);
		settextstyle(3,HORIZ_DIR,1);
		setfillstyle(1,RED);
		bar(x/2-250,y/2-25,x/2-230,y/2+100);
		
		outtextxy(x/2-220,y/2-25,"Red  - Player 1");
		
		outtextxy(x/2-220,y/2+25,  "Conrol for player 1 : ");
		outtextxy(x/2-220,y/2+50, "Tab     - Up");
		outtextxy(x/2-220,y/2+75, "Control - Down");
		
		setcolor(BLUE);
		setfillstyle(1,BLUE);
		
		bar(x/2+255,y/2-25,x/2+275,y/2+100);			
		outtextxy(x/2+65,y/2-25, "Blue - Player 2");
		
		outtextxy(x/2+65,y/2+25, "Conrol for player 2 : ");
		outtextxy(x/2+65,y/2+50, "Up Arrow    - Up");
		outtextxy(x/2+65,y/2+75, "Down Arrow  - Down");
		
		setcolor(LIGHTGRAY);
		outtextxy(x/2-250,y/2+125, "Rules :");
		outtextxy(x/2-250,y/2+150, "1. Missing the ball for 5 times continuously, terminates the game");
		
		setcolor(DARKGRAY);
		outtextxy(x/2-120,y/2+260, "[Press Escape key to continue]");
		
		setfillstyle(1,BLACK);
		floodfill(20,20,BROWN);
		
		if(GetAsyncKeyState(VK_ESCAPE))	
			break;
	}
}
