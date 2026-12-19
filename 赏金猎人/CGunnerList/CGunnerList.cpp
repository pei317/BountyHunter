#include "CGunnerList.h"
#include<easyx.h>
CGunnerlist::CGunnerlist()
{
}

CGunnerlist::~CGunnerlist()
{
	list<CGunner*>::iterator ite = gunnerList.begin();
	while (ite != gunnerList.end())
	{
		if (*ite) {
			delete (*ite);
			*ite = nullptr;
		}
		ite++;
	}
}

void CGunnerlist::showAll()
{
	list<CGunner*>::iterator ite = gunnerList.begin();
	while (ite != gunnerList.end())
	{
		if (*ite) {
			(*ite)->show();
		}
		ite++;
	}

}

void CGunnerlist::moveAll(int step)
{
	list<CGunner*>::iterator ite = gunnerList.begin();
	while (ite != gunnerList.end())
	{
		if (*ite) {
			(*ite)->move(step);
			if ((*ite)->get_x()+ GUNNER_W < 0 || (*ite)->get_x() > BACK_W || (*ite)->get_y() + GUNNER_W < 0 || (*ite)->get_y() > BACK_H)
			{
				delete (*ite);
				*ite = nullptr;
				ite = gunnerList.erase(ite);
				continue;
			}
		}
		ite++;
	}
}
