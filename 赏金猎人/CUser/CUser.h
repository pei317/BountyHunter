#pragma once
#include<easyx.h>
#include"../CGunnerList/CGunnerList.h"
class CUser {
private:
	//角色图像
	IMAGE img_user_begin;
	IMAGE img_user_game;
	//子弹图像
	IMAGE img_gunner;
	IMAGE img_gunner_up_down;
	//角色位置
	int m_x;
	int m_y;
	//角色血量
	int blood;
	//角色皮肤库
	//bool haveUserCloth[100];
	//子弹皮肤库
	//bool haveGunnerCloth[100];
public:
	//角色方向
	int direct;
	//角色状态
	int state;

	CUser();
	~CUser();
	
	//画像初始化
	void init(int back_w, int back_h);
	//取位置值
	int get_x();
	int get_y();
	//重置位置
	void restore();
	//读取血量
	int get_blood();
	//画像展示
	void show(int page);
	//人物移动
	void move();
	//发射子弹
	CGunner* sendGun();
	//掉血
	void hurt_self(int hurt);
	//恢复
	void add_blood();
	//改变子弹皮肤
	void changeGunnerCloth(const IMAGE& img, const IMAGE& img_up_down);
	/*void changeUserCloth(const CUserClothes& cloth, int i);
	void changeGunnerCloth(const CGunnerClothes& cloth, int i);*/

};