#pragma once
#include"../define/define.h"
#include<easyx.h>
class CMonster;
class CUser;
class CGunner {
private:
	//子弹图像
	IMAGE* img;
	IMAGE* img_up_down;
	//子弹位置
	int m_x;
	int m_y;
	//子弹方向
	int direct;
public:
	int source;
	CGunner(int direct);
	~CGunner();
	//获取子弹位置
	int get_x();
	int get_y();
	//初始化子弹图像
	void init(int x, int y, IMAGE& img1, IMAGE& img2);
	//子弹展示
	void show();
	//子弹移动
	void move(int step=GUNNER_STEP);
	//判断是否击中玩家
	bool IsHitGoal(CUser* user);
	//判断是否击中坦克
	bool IsHitGoal(CMonster* monster);
};