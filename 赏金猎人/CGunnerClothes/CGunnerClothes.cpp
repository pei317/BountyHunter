#include "CGunnerClothes.h"

CGunnerClothes::CGunnerClothes()
{
}

CGunnerClothes::~CGunnerClothes()
{
}

void CGunnerClothes::init()
{
	::loadimage(&img[0], L"../Photo/gunner.jpg");
	::loadimage(&img_up_down[0], L"../photo/gunner_up_down.jpg");
	::loadimage(&img[1], L"../photo/gunner_clothes_1.jpg");
	::loadimage(&img_up_down[1], L"../photo/gunner_clothes_1_up_down.jpg");
}
