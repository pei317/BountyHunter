#pragma once
#include"CMonster_weak.h"
#include"CMonster_strong.h"
#include<list>
using namespace std;
class CMonsterList {
public:
	//正常坦克链表
	list<CMonster*>monsterList;
	//死亡坦克链表
	list<CMonster*>deal_monsterList;
public:
	CMonsterList();
	~CMonsterList();
	//展示所有坦克
	void showAll();
	//控制所有坦克移动
	void moveAll();
	//控制所有子弹发射
	void sendAll(CGunnerlist& monster_gunner_list);
};