#include "CGunner.h"
#include<easyx.h>
#include"../CUser/CUser.h"
#include"../CMonsterList/CMonsterList.h"
CGunner::CGunner(int direct):m_x(0),m_y(0),direct(direct),source(0)
{
}

CGunner::~CGunner()
{
}

int CGunner::get_x()
{
	return this->m_x;
}
int CGunner::get_y()
{
	return this->m_y;
}

void CGunner::init(int x, int y,IMAGE& img1,IMAGE& img2)
{
	m_x = x;
	m_y = y ;
	img = &img1;
	img_up_down = &img2;
}

void CGunner::show()
{
	if (direct == VK_RIGHT) {
		::putimage(m_x, m_y, GUNNER_W, GUNNER_H, img, GUNNER_W, 0, SRCPAINT);
		::putimage(m_x, m_y, GUNNER_W, GUNNER_H, img, 0, 0, SRCAND);
	}
	else if (direct == VK_LEFT)
	{
		::putimage(m_x, m_y, GUNNER_W, GUNNER_H, img, GUNNER_W, GUNNER_H, SRCPAINT);
		::putimage(m_x, m_y, GUNNER_W, GUNNER_H, img, 0, GUNNER_H, SRCAND);
	}
	else if (direct == VK_UP)
	{
		::putimage(m_x, m_y, GUNNER_H, GUNNER_W, img_up_down, GUNNER_H, 0, SRCPAINT);
		::putimage(m_x, m_y, GUNNER_H, GUNNER_W, img_up_down, 0, 0, SRCAND);
	}
	else if (direct == VK_DOWN)
	{
		::putimage(m_x, m_y, GUNNER_H, GUNNER_W, img_up_down, GUNNER_H, GUNNER_W, SRCPAINT);
		::putimage(m_x, m_y, GUNNER_H, GUNNER_W, img_up_down, 0, GUNNER_W, SRCAND);
	}
}

void CGunner::move(int step)
{
	switch (direct)
	{
	case VK_LEFT:
		m_x -= step;
		break;
	case VK_RIGHT:
		m_x += step;
		break;
	case VK_UP:
		m_y -= step;
		break;
	case VK_DOWN:
		m_y += step;
		break;
	}
}

bool CGunner::IsHitGoal(CUser* user)
{
	int x = user->get_x();
	int y = user->get_y();
	switch (direct)
	{
	case VK_LEFT:
		if (m_x < x+USER_GAME_W && m_x > x
			&& m_y + GUNNER_H / 2 > y && m_y + GUNNER_H / 2 < y + USER_GAME_H)
			return true;
		break;
	case VK_RIGHT:
		if (m_x + GUNNER_W > x && m_x + GUNNER_W < x+USER_GAME_W
			&& m_y + GUNNER_H / 2 > y && m_y + GUNNER_H / 2 < y + USER_GAME_H)
			return true;
		break;
	case VK_UP:
		if (m_x + GUNNER_H / 2 - 1 < x + USER_GAME_W && m_x + GUNNER_H / 2 > x
			&& m_y > y && m_y < y + USER_GAME_H)
			return true;
		break;
	case VK_DOWN:
		if (m_x + GUNNER_H / 2 - 1 < x + USER_GAME_W && m_x + GUNNER_H / 2 > x
			&& m_y + GUNNER_W > y && m_y + GUNNER_W < y + USER_GAME_H)
			return true;
		break;
	}
	return false;
}

bool CGunner::IsHitGoal(CMonster* monster)
{
	switch (direct)
	{
	case VK_RIGHT:
		if (m_x + GUNNER_W > monster->m_x && m_x + GUNNER_W < monster->m_x + monster->monster_w
			&& m_y + GUNNER_H / 2 > monster->m_y && m_y + GUNNER_H / 2 < monster->m_y + monster->monster_h)
			return true;
		break;
	case VK_LEFT:
		if (m_x < monster->m_x + monster->monster_w && m_x >  monster->m_x
			&& m_y + GUNNER_H / 2 > monster->m_y && m_y + GUNNER_H / 2 < monster->m_y + monster->monster_h)
			return true;
		break;
	case VK_UP:
		if (m_x + GUNNER_H / 2 - 1 < monster->m_x + monster->monster_w && m_x + GUNNER_H / 2 > monster->m_x
			&& m_y > monster->m_y && m_y < monster->m_y + monster->monster_h)
			return true;
		break;
	case VK_DOWN:
		if (m_x + GUNNER_H / 2 - 1 < monster->m_x + monster->monster_w && m_x + GUNNER_H / 2 > monster->m_x
			&& m_y + GUNNER_W > monster->m_y && m_y + GUNNER_W < monster->m_y + monster->monster_h)
			return true;
		break;
	}
	return false;
}
