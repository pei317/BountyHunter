#include "CMonster_strong.h"

#include "CMonster_weak.h"
#include"../CUser/CUser.h"
CMonsterStrong::CMonsterStrong()
{
	add_blood = 0;
	add_money = 0;
	type = MONSTER_STRONG;
	blood = MONSTER_STRONG_BLOOD;
	step = MONSTER_STRONG_STEP;
	monster_h = MONSTER_STRONG_H;
	monster_w = MONSTER_STRONG_W;
	int t = CMonster::rd() % 100;
	if (t < 60)
		add_money = 1;
	else
		add_blood = 1;
	show_index = 2;
	int x = CMonster::rd() % 15;
	if (x < 5)//右边界
	{
		m_x = BACK_W - MONSTER_STRONG_W;
		m_y = CMonster::rd() % (700 - MONSTER_STRONG_H);
		direct = VK_LEFT;
	}
	else if (x < 15 && x >= 10)//上边界
	{
		m_x = rd() % (BACK_W / 2) + BACK_W / 2 - MONSTER_STRONG_W;
		m_y = 0;
		direct = VK_DOWN;
	}
	else//下边界
	{
		m_x = rd() % (BACK_W / 2) + BACK_W / 2 - MONSTER_STRONG_W;
		m_y = BACK_H - MONSTER_STRONG_H;
		direct = VK_UP;
	}
}

CMonsterStrong::~CMonsterStrong()
{
}

void CMonsterStrong::init()
{
	::loadimage(&img_monster, L"../Photo/monster_strong.jpg");
	::loadimage(&img_gunner, L"../Photo/gunner.jpg");
	::loadimage(&img_gunner_up_down, L"../photo/gunner_up_down.jpg");
	::loadimage(&img_price, L"../Photo/price0.jpg");
}

void CMonsterStrong::show()
{
	switch (direct) {
	case VK_UP:
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, MONSTER_STRONG_W, MONSTER_STRONG_H * 2, SRCPAINT);
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, 0, MONSTER_STRONG_H * 2, SRCAND);
		break;
	case VK_DOWN:
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, MONSTER_STRONG_W, MONSTER_STRONG_H * 3, SRCPAINT);
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, 0, MONSTER_STRONG_H * 3, SRCAND);
		break;
	case VK_RIGHT:
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, MONSTER_STRONG_W, MONSTER_STRONG_H, SRCPAINT);
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, 0, MONSTER_STRONG_H, SRCAND);
		break;
	case VK_LEFT:
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, MONSTER_STRONG_W, 0, SRCPAINT);
		::putimage(m_x, m_y, MONSTER_STRONG_W, MONSTER_STRONG_H, &img_monster, 0, 0, SRCAND);
		break;
	}

}

void CMonsterStrong::move()
{
	switch (direct)
	{
	case VK_UP:
		if (m_y - step >= 0)//判断上行
			m_y -= step;
		else {
			if (m_x - step >= 0)
				direct = VK_LEFT;
			else if (m_x + step + MONSTER_STRONG_W <= BACK_W)
				direct = VK_RIGHT;
			else
				direct = VK_DOWN;
		}
		break;
	case VK_DOWN:
		if (m_y + MONSTER_STRONG_H + step <= BACK_H)//判断下行
			m_y += step;
		else {
			if (m_x - step >= 0)
				direct = VK_LEFT;
			else if (m_x + step + MONSTER_STRONG_W <= BACK_W)
				direct = VK_RIGHT;
			else
				direct = VK_UP;
		}
		break;
	case VK_LEFT:
		if (m_x - step >= 0)//判断左行
			m_x -= step;
		else {
			if (m_y - step >= 0)
				direct = VK_UP;
			else if (m_y + MONSTER_STRONG_H + step <= BACK_H)
				direct = VK_DOWN;
			else
				direct = VK_RIGHT;
		}
		break;
	case VK_RIGHT:
		if (m_x + step + MONSTER_STRONG_W <= BACK_W)//判断右行
			m_x += step;
		else {
			if (m_y - step >= 0)
				direct = VK_UP;
			else if (m_y + MONSTER_STRONG_H + step <= BACK_H)
				direct = VK_DOWN;
			else
				direct = VK_LEFT;
		}
		break;
	}
}

CGunner* CMonsterStrong::sendGun()
{
	CGunner* p = new CGunner(direct);
	p->source = MONSTER_STRONG;
	switch (direct) {
	case VK_UP:
		p->init(m_x + MONSTER_STRONG_W / 2, m_y, img_gunner, img_gunner_up_down);
		break;
	case VK_LEFT:
		p->init(m_x, m_y + MONSTER_STRONG_H / 2 - 35, img_gunner, img_gunner_up_down);
		break;
	case VK_RIGHT:
		p->init(m_x + MONSTER_STRONG_W, m_y + MONSTER_STRONG_H / 2 - 15, img_gunner, img_gunner_up_down);
		break;
	case VK_DOWN:
		p->init(m_x + MONSTER_STRONG_W / 2, m_y + MONSTER_STRONG_H, img_gunner, img_gunner_up_down);
		break;
	}
	return p;
}

bool CMonsterStrong::CrashUser(CUser* user)
{
	int x = user->get_x();
	int y = user->get_y();
	switch (direct)
	{
	case VK_UP:
		if (x + USER_GAME_W / 2 >= m_x && x + USER_GAME_W / 2 <= m_x + MONSTER_STRONG_W
			&& y + USER_GAME_H >= m_y && y + USER_GAME_H <= m_y + MONSTER_STRONG_H)
			return true;
		break;
	case VK_DOWN:
		if (x + USER_GAME_W / 2 >= m_x && x + USER_GAME_W / 2 <= m_x + MONSTER_STRONG_W
			&& y >= m_y && y <= m_y + MONSTER_STRONG_H)
			return true;
		break;
	case VK_LEFT:
		if (x + USER_GAME_W >= m_x && x + USER_GAME_W <= m_x + MONSTER_STRONG_W
			&& y + USER_GAME_H / 2 >= m_y && y + USER_GAME_H / 2 <= m_y + MONSTER_STRONG_H)
			return true;
		break;
	case VK_RIGHT:
		if (x >= m_x && x <= m_x + MONSTER_STRONG_W
			&& y + USER_GAME_H / 2 >= m_y && y + USER_GAME_H / 2 <= m_y + MONSTER_STRONG_H)
			return true;
		break;
	}
	return false;
}

void CMonsterStrong::deal_show()
{
	if (add_money) {
		::putimage(m_x + MONEY_W / 2, m_y + MONEY_H / 2, MONEY_W, MONEY_H, &img_price, MONEY_W, (2 - show_index) * MONEY_H, SRCPAINT);
		::putimage(m_x + MONEY_W / 2, m_y + MONEY_H / 2, MONEY_W, MONEY_H, &img_price, 0, (2 - show_index) * MONEY_H, SRCAND);
	}
	else if (add_blood)
	{
		::putimage(m_x + MONEY_W / 2, m_y + MONEY_H / 2, MONEY_W, MONEY_H, &img_price, MONEY_W, (4 - show_index) * MONEY_H, SRCPAINT);
		::putimage(m_x + MONEY_W / 2, m_y + MONEY_H / 2, MONEY_W, MONEY_H, &img_price, 0, (4 - show_index) * MONEY_H, SRCAND);
	}
}
