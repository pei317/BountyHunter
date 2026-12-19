#include "CMonster.h"
random_device CMonster::rd;
CMonster::CMonster():m_x(0), m_y(0),blood(0), show_index(0),direct(0),step(0),monster_h(0),monster_w(0),type(0)
{
	
}

CMonster::~CMonster()
{
}

void CMonster::hurt_self()
{
	this->blood--;
}
