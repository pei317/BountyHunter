#pragma once
#include<easyx.h>
#include"../CGunnerList/CGunnerList.h"
#include<random>
class CMonster {
public:
	//坦克图像
	IMAGE img_monster;
	//坦克子弹图像
	IMAGE img_gunner;
	IMAGE img_gunner_up_down;
	//坦克掉宝图像
	IMAGE img_price;
	//坦克类别
	int type;
	//坦克位置
	int m_x;
	int m_y;
	//坦克大小
	int monster_h;
	int monster_w;
	//坦克血条
	int blood;
	//图像展示值
	int show_index;
	//坦克方向
	int direct;
	//坦克步长
	int step;
	//掉落金币和血量标记
	bool add_money;
	bool add_blood;
	//随机数
	static random_device rd;
public:
	CMonster();
	~CMonster();
	//图像初始化
	virtual void init()=0;
	//图像展示
	virtual void show()=0;
	//坦克移动
	virtual void move()=0;
	//发射炮弹
	virtual CGunner* sendGun()=0;
	//坦克掉血
	void hurt_self();
	//坦克碰撞玩家
	virtual bool CrashUser(CUser* user)=0;
	//死亡掉宝展示
	virtual void deal_show()=0;
};