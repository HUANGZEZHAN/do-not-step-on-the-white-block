#include <graphics.h>		// 引用图形库头文件
#include <conio.h>
#include <stdio.h>
#include <time.h>
int map[5];//定义一个数组，存储黑块的位置
int mapx, mapy, score = 0;
//随机产生黑块的坐标
void initblack()
{
	for (int i = 0; i < 4; i++)
	{
		map[i] = rand() % 5;//0~4
	}
}

//根据随机存储在数组中的数据产生黑块
void drawblack()
{
	for (int i = 0; i < 4; i++)
	{
		fillrectangle(map[i] * 100, i * 120, 100 + map[i] * 100, 120 + i * 120);
	}
}
void draw()
{

	//根据格子数量四行五列
	// 格子的宽为100，高是120
	//设置线条颜色
	BeginBatchDraw();//批量画图
	cleardevice();//清屏
	setfillcolor(WHITE);
	setlinecolor(BLACK);
	for (int i = 0; i < 4; i++)//行
	{
		for (int j = 0; j < 5; j++)//列
		{
			fillrectangle(j * 100, i * 120, 100 + j * 100, 120 + i * 120);//绘制一个填充矩形
		}

	}
	setfillcolor(BLACK);
	drawblack();//绘制黑色的格子
	EndBatchDraw();
}

//开始游戏
bool play()
{
	MOUSEMSG msg;
	msg = GetMouseMsg();
	switch (msg.uMsg)
	{
	case WM_LBUTTONDOWN:
		mapy = msg.y / 120;
		mapx = msg.x / 100;
		if (map[3] == mapx && mapy == 3)
		{
			for (int i = 3; i > 0; i--)
			{
				map[i] = map[i - 1];
			}
			map[0] = rand() % 5;//随机产生一个新的黑格子
			score += 10;
			printf("你点击到了黑块\n");
		}
		else
		{
			printf("未点击黑块\n");
			return 1;
		}
		break;
	}
	return 0;
}
int main()
{
	srand((unsigned)time(NULL));

	//1.创建界面
	// 宽500，高480
	//四行五列
	initgraph(500, 480, SHOWCONSOLE);
	initblack();//初始化格子的位置

	while (1)
	{
		draw();
		if (play())
		{
			char str[128];
			sprintf(str, "总计消除格子:%d个，总计得分:%d\n", score / 10, score);
			MessageBox(GetHWnd(), str, "Game over", MB_OK);
			exit(0);//结束程序
		}
	}
	//卡屏
	getchar();
	return 0;
}