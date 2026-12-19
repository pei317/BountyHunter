#pragma once
#include<easyx.h>
class CBack {
private:
	//Ö÷Ò³±³¾°Í¼Æ¬
	IMAGE img_begin;
	//ÎÞ¾¡¹Ø¿¨±³¾°Í¼Æ¬
	IMAGE img_game_copy;
	//´³¹ØÄ£Ê½±³¾°Í¼Æ¬
	IMAGE img_game_formal;
	//ÉÌ³Ç±³¾°Í¼Æ¬
	IMAGE img_store;
public:
	CBack();
	~CBack();
	//Í¼Æ¬³õÊ¼»¯
	void init();
	//Í¼Æ¬Õ¹Ê¾
	void show(int page);

};