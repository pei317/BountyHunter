#pragma once
#include"CMonster.h"
class CMonsterWeak:public CMonster
{
public:
	CMonsterWeak();
	~CMonsterWeak();

	//图像初始化
	void init();
	//图像展示
	void show();
	//坦克移动
	void move();
	//发射炮弹
	CGunner* sendGun();
	//碰撞玩家
	bool CrashUser(CUser* user);
	//死亡展示
	void deal_show();
};