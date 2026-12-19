#pragma once
#include"CGunner.h"
#include<list>
using namespace std;
class CGunnerlist {
public:
	list<CGunner*>gunnerList;
	
public:
	CGunnerlist();
	~CGunnerlist();
	//展示所有子弹
	void showAll();
	//控制所有子弹移动
	void moveAll(int step= GUNNER_STEP);
}; 
