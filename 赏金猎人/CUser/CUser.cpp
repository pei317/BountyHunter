#include "CUser.h"
#include"../define/define.h"
#include<iostream>
using namespace std;
CUser::CUser():m_x(0),m_y(0),direct(VK_DOWN),state(0),blood(5)
{
}

CUser::~CUser()
{
}

int CUser::get_x()
{
	return this->m_x;
}

int CUser::get_y()
{
	return this->m_y;
}

void CUser::restore()
{
	m_x = 60;
	m_y = 100;
	blood = USER_BLOOD;
	direct = VK_DOWN;
	state = 0;
}

int CUser::get_blood()
{
	return blood;
}

void CUser::init(int back_w, int back_h)
{
	m_x = 60;
	m_y = 100;
	blood = USER_BLOOD;
	::loadimage(&img_user_begin, L"../Photo/user_begin.jpg");
	::loadimage(&img_user_game, L"../Photo/user_game.jpg");
	::loadimage(&img_gunner, L"../Photo/gunner.jpg");
	::loadimage(&img_gunner_up_down, L"../photo/gunner_up_down.jpg");
}


void CUser::show(int page)
{
	switch (page) {
	case APP_BEGIN:
		switch (direct)
		{
		case VK_UP:
		case VK_DOWN:
			::putimage(m_x, m_y, 350, 350, &img_user_begin, USER_BEGIN_W, 0, SRCPAINT);
			::putimage(m_x, m_y, 350, 350, &img_user_begin, 0, 0, SRCAND);
			break;
		case VK_LEFT:
			if (state) {
				::putimage(m_x, m_y, 350, 350, &img_user_begin, USER_BEGIN_W, USER_BEGIN_H*2, SRCPAINT);
				::putimage(m_x, m_y, 350, 350, &img_user_begin, 0, 700, SRCAND);
				break;
			}
			else {
				::putimage(m_x, m_y, 350, 350, &img_user_begin, USER_BEGIN_W, USER_BEGIN_H, SRCPAINT);
				::putimage(m_x, m_y, 350, 350, &img_user_begin, 0, 350, SRCAND);
				break;
			}
		case VK_RIGHT:
			if (state) {
				::putimage(m_x, m_y, 350, 350, &img_user_begin, USER_BEGIN_W, USER_BEGIN_H*3, SRCPAINT);
				::putimage(m_x, m_y, 350, 350, &img_user_begin, 0, 1050, SRCAND);
				break;
			}
			else {
			::putimage(m_x, m_y, 350, 350, &img_user_begin, USER_BEGIN_W, USER_BEGIN_H*4, SRCPAINT);
			::putimage(m_x, m_y, 350, 350, &img_user_begin, 0, 1400, SRCAND);
			break;
			}
		}
		break;
	case APP_GAME_COPY:
	case APP_GAME_FORMAL:
		switch (direct)
		{
		case VK_UP:
			::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, USER_GAME_H * 5, SRCPAINT);
			::putimage(m_x, m_y, 120, 120, &img_user_game, 0, USER_GAME_H * 5, SRCAND);
			break;
		case VK_DOWN:
			::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, 0, SRCPAINT);
			::putimage(m_x, m_y, 120, 120, &img_user_game, 0, 0, SRCAND);
			break;
		case VK_LEFT:
			if (state) {
				::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, USER_GAME_H*2, SRCPAINT);
				::putimage(m_x, m_y, 120, 120, &img_user_game, 0, 240, SRCAND);
				break;
			}
			else {
				::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, USER_GAME_H, SRCPAINT);
				::putimage(m_x, m_y, 120, 120, &img_user_game, 0, 120, SRCAND);
				break;
			}
		case VK_RIGHT:
			if (state) {
				::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, USER_GAME_H*3, SRCPAINT);
				::putimage(m_x, m_y, 120, 120, &img_user_game, 0, 360, SRCAND);
				break;
			}
			else {
				::putimage(m_x, m_y, 120, 120, &img_user_game, USER_GAME_W, USER_GAME_H*4, SRCPAINT);
				::putimage(m_x, m_y, 120, 120, &img_user_game, 0, 480, SRCAND);
				break;
			}
		}
		break;
	}
}

void CUser::move()
{
	switch (direct)
	{
	case VK_UP:
		if(m_y- USER_STEP >= 0)
		m_y -= USER_STEP;
		break;
	case VK_DOWN:
		if (m_y + USER_STEP + USER_GAME_H <= 700)
		m_y += USER_STEP;
		break;
	case VK_LEFT:
		if (m_x - USER_STEP >= 0)
		m_x -= USER_STEP;
		break;
	case VK_RIGHT:
		if (m_x + USER_STEP + USER_GAME_W <= 1000)
		m_x += USER_STEP;
		break;
	}
}


CGunner* CUser::sendGun()
{
	CGunner* p = new CGunner(direct);
	p->source = USER;
	switch (direct) {
	case VK_UP:
		p->init(m_x + USER_GAME_W / 2, m_y,img_gunner,img_gunner_up_down);
		break;
	case VK_LEFT:
		p->init(m_x, m_y + USER_GAME_H / 2 - 35,img_gunner, img_gunner_up_down);
		break;
	case VK_RIGHT:
		p->init(m_x + USER_GAME_W, m_y + USER_GAME_H / 2 - 15, img_gunner, img_gunner_up_down);
		break;
	case VK_DOWN:
		p->init(m_x + USER_GAME_W / 2, m_y + USER_GAME_H, img_gunner, img_gunner_up_down);
		break;
	}
	return p;
}

void CUser::hurt_self(int hurt)
{
	blood-=hurt;
}

void CUser::add_blood()
{
	blood++;
}

void CUser::changeGunnerCloth(const IMAGE& img, const IMAGE& img_up_down)
{
	img_gunner = img;
	img_gunner_up_down = img_up_down;
}
