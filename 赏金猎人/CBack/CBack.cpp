#include "CBack.h"
#include"../define/define.h"
using namespace std;
CBack::CBack()
{
}

CBack::~CBack(){}

void CBack::init()
{
	::loadimage(&img_begin, L"../Photo/begin_back.jpg");
	::loadimage(&img_game_copy, L"../Photo/game_back_copy.jpg");
	::loadimage(&img_game_formal, L"../Photo/game_back_formal.jpg");
	::loadimage(&img_store, L"../Photo/store_back.jpg");
}

void CBack::show(int page)
{
	switch (page) {
	case APP_BEGIN:
		::putimage(0, 0, &img_begin);
		break;
	case APP_GAME_COPY:
		::putimage(0, 0, &img_game_copy);
		break;
	case APP_GAME_FORMAL:
		::putimage(0, 0, &img_game_formal);
		break;
	case APP_STORE:
		::putimage(0, 0, &img_store);
		break;
	}
}
