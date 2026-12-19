#include "CMonsterList.h"

CMonsterList::CMonsterList()
{
}

CMonsterList::~CMonsterList()
{
	list<CMonster*>::iterator ite = monsterList.begin();
	while (ite != monsterList.end())
	{
		if (*ite) {
			delete (*ite);
			(*ite) = nullptr;
		}
		ite++;
	}
	ite = deal_monsterList.begin();
	while (ite != deal_monsterList.end())
	{
		if (*ite)
		{
			delete (*ite);
			*ite = nullptr;
		}
		ite++;
	}
}

void CMonsterList::showAll()
{
	list<CMonster*>::iterator ite = monsterList.begin();
	while (ite != monsterList.end())
	{
		if (*ite) {
			(*ite)->show();
		}
		ite++;
	}
	ite = deal_monsterList.begin();
	while (ite != deal_monsterList.end())
	{
		if (*ite)
		{
			(*ite)->deal_show();
		}
		ite++;
	}
}

void CMonsterList::moveAll()
{
	list<CMonster*>::iterator ite = monsterList.begin();
	while (ite != monsterList.end())
	{
		if (*ite) 
		(*ite)->move();
		ite++;
	}
}

void CMonsterList::sendAll(CGunnerlist& monster_gunner_list)
{
	list<CMonster*>::iterator ite = monsterList.begin();
	while (ite != monsterList.end()) {
		int t = CMonster::rd() % 100;
		int r = CMonster::rd() % 100;
		if (*ite) {
			if (r > 80) {
				monster_gunner_list.gunnerList.push_back((*ite)->sendGun());
				if (t > 25 && (*ite)->m_y - (*ite)->step > 0)
				{
					(*ite)->direct = VK_UP;
				}
				else if (t >= 25 && t < 50 && (*ite)->m_y + MONSTER_WEAK_H - (*ite)->step < BACK_H)
				{
					(*ite)->direct = VK_DOWN;
				}
				else if (t >= 50 && t < 75 && (*ite)->m_x - (*ite)->step > 0)
				{
					(*ite)->direct = VK_LEFT;
				}
				else if (t < 100 && (*ite)->m_x + MONSTER_WEAK_W - (*ite)->step < BACK_W)
				{
					(*ite)->direct = VK_RIGHT;
				}
			}
		}
		ite++;
	}
	
}
