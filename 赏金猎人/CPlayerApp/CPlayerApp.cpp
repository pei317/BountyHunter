#include "CPlayerApp.h"
#include"../define/define.h"
#include<iostream>
using namespace std;
WND_PARAM(BACK_W + 16, BACK_H + 39, 350, 150, L"赏金猎人")//1400*1000游戏窗口，居中放置，命名为“赏金猎人”
CREATE_OBJECT(CPlayerApp)


CPlayerApp::CPlayerApp():page(APP_BEGIN),money(25),tem_money(0),require(10), strong_frequency(70),
button_copy(0), button_formal(0), jud_page(APP_BEGIN),button_store(0),button_return(0),button_buy_30(0),
have_new_gunner{0}, using_gunner{0}
{
}

CPlayerApp::~CPlayerApp()
{
}

void CPlayerApp::On_Init()//图像初始化
{
	::loadimage(&img_blood, L"../photo/blood.jpg");
	::loadimage(&img_blood_box, L"../photo/blood_box.jpg");
	::loadimage(&img_money_box, L"../photo/money_box.jpg");
	::loadimage(&img_money, L"../photo/money.jpg");
	::loadimage(&img_out_door, L"../photo/out_door.jpg");
	::loadimage(&img_game_copy, L"../photo/game_copy.jpg");
	::loadimage(&img_game_copy_gray, L"../photo/game_copy_gray.jpg");
	::loadimage(&img_game_formal, L"../photo/game_formal.jpg");
	::loadimage(&img_game_formal_gray, L"../photo/game_formal_gray.jpg");
	::loadimage(&img_store, L"../photo/store.jpg");
	::loadimage(&img_store_gray, L"../photo/store_gray.jpg");
	::loadimage(&img_score, L"../photo/score.jpg");
	::loadimage(&img_store_return, L"../photo/store_return.jpg");
	::loadimage(&img_store_return_gray, L"../photo/store_return_gray.jpg");
	::loadimage(&img_show_gunner, L"../photo/show_gunner_1.jpg");
	::loadimage(&img_buy_30, L"../photo/buy_30.jpg");
	::loadimage(&img_buy_30_gray, L"../photo/buy_30_gray.jpg");
	::loadimage(&img_gunner_using, L"../photo/gunner_using.jpg");
	::loadimage(&img_gunner_remove, L"../photo/gunner_remove.jpg");
	::loadimage(&img_tip, L"../photo/tip.jpg");
	gunner_clothes.init();
	back.init();
	user.init(0,0);
	SetTimer();//定时器
}

void CPlayerApp::copy_init()
{
	tem_money = 0;
	user.restore();
	monster_gunner_list.gunnerList.clear();
	monster_list.deal_monsterList.clear();
	monster_list.monsterList.clear();
	user_gunner_list.gunnerList.clear();
}

void CPlayerApp::On_Paint()//绘制图像
{
	back.show(page);
	if (page == APP_BEGIN)
	{
		user.show(page);
		showButton();
		showMoney(money);
	
	}
	else if (page == APP_GAME_COPY || page == APP_GAME_FORMAL) {
		if (page == APP_GAME_COPY)
			::putimage(BACK_W - OUT_DOOR_W, BACK_H - OUT_DOOR_W, &img_out_door);
		user.show(page);
		user_gunner_list.showAll();
		monster_gunner_list.showAll();
		monster_list.showAll();
		showMoney(tem_money);
		showBlood();
	}
	else if (page == APP_STORE)
	{
		showButton();
		showMoney(money);
		::putimage(100, 240, &img_show_gunner);
		::putimage(BACK_W-140, 240, &img_tip);
		
	}
}

void CPlayerApp::On_Close()
{
}

void CPlayerApp::InitMsgMap()//绑定消息和处理函数
{
	INIT_MSGMAP(WM_TIMER, EX_WINDOW, CPlayerApp)
	INIT_MSGMAP(WM_KEYDOWN, EX_KEY, CPlayerApp)
	INIT_MSGMAP(WM_LBUTTONDOWN, EX_MOUSE, CPlayerApp)
	INIT_MSGMAP(WM_MOUSEMOVE, EX_MOUSE, CPlayerApp)
}

void CPlayerApp::SetTimer()//设置定时器
{
	::SetTimer(m_hwnd/*窗口句柄*/, CHECK_KEYDOWN_TIMER/*定时器ID*/, CHECK_KEYDOWN_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, GUNNER_MOVE_TIMER/*定时器ID*/, GUNNER_MOVE_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, MONSTER_CREATE_TIMER/*定时器ID*/, MONSTER_CREATE_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, MONSTER_MOVE_TIMER/*定时器ID*/, MONSTER_MOVE_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, CHECK_HIT_TIMER/*定时器ID*/, CHECK_HIT_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, MONSTER_SEND_TIMER/*定时器ID*/, MONSTER_SEND_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, ENEMY_HURT_TIMER/*定时器ID*/, ENEMY_HURT_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, CHANGE_IMAGE_TIMER/*定时器ID*/, CHANGE_IMAGE_INTERVAL/*定时器出发的频率*/, nullptr);
	::SetTimer(m_hwnd/*窗口句柄*/, GAME_SUCCESS_TIMER/*定时器ID*/, GAME_SUCCESS_INTERVAL/*定时器出发的频率*/, nullptr);
}

void CPlayerApp::KillTimer()//结束程序定时器
{
}

void CPlayerApp::showMoney(int m)//展示金币数
{
	RECT re;
	RECT re_score;
	if (page == APP_BEGIN) {
		re = { MONEY_LOGO_W,5, MONEY_BOX_W,MONEY_BOX_H };
		::putimage(0, 0, &img_money_box);
		::putimage(0, 5, &img_money);
	}
	else if (page == APP_GAME_COPY||page == APP_GAME_FORMAL)
	{
		re = { BLOOD_BOX_W + MONEY_LOGO_W,5, BLOOD_BOX_W + MONEY_BOX_W,MONEY_BOX_H };
		::putimage(BLOOD_BOX_W, 0, &img_money_box);
		::putimage(BLOOD_BOX_W, 5, &img_money);
		if(page== APP_GAME_FORMAL)
		{
			::putimage(BLOOD_BOX_W + MONEY_BOX_W, 0, &img_score);
			::putimage(BLOOD_BOX_W + MONEY_BOX_W + SCORE_BOX_W / 2 + 20, 5, &img_money);
			re_score = { BLOOD_BOX_W + MONEY_BOX_W + SCORE_BOX_W / 2 - 100 , 0 , BLOOD_BOX_W + MONEY_BOX_W + SCORE_BOX_W ,MONEY_BOX_H };
			wstring ws_score;
			wchar_t s[10] = { 0 };
			_itow_s(require, s, 10);
			ws_score += s;
			setbkmode(TRANSPARENT);
			settextcolor(BLACK);
			drawtext(ws_score.c_str(), &re_score, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
	}
	else if (page == APP_STORE)
	{
		re = { BACK_W - MONEY_BOX_W,5, BACK_W,MONEY_BOX_H };
		::putimage(BACK_W- MONEY_BOX_W, 0, &img_money_box);
		::putimage(BACK_W - MONEY_BOX_W, 5, &img_money);
	}
	wstring ws = L":";
	wchar_t sc[10] = { 0 };
	_itow_s(m, sc, 10);
	ws += sc;
	setbkmode(TRANSPARENT);
	settextcolor(BLACK);
	drawtext(ws.c_str(), &re, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
}

void CPlayerApp::showBlood()//展示血量
{
	::putimage(0, 0, &img_blood_box);
	for (int i = 0; i < user.get_blood(); i++)
		::putimage(12 + i * BLOOD_W, 10, &img_blood);
}

void CPlayerApp::showButton()//展示按键
{
	if (page == APP_BEGIN) {
		if (!button_copy)
			::putimage(BACK_W / 2 + 80, BACK_H / 2 - 40, &img_game_copy);
		else
			::putimage(BACK_W / 2 + 80, BACK_H / 2 - 40, &img_game_copy_gray);
		if (!button_formal)
			::putimage(BACK_W / 2 + 80, BACK_H / 2 + 80, &img_game_formal);
		else
			::putimage(BACK_W / 2 + 80, BACK_H / 2 + 80, &img_game_formal_gray);
		if (!button_store)
			::putimage(210, BACK_H - BUTTON_STORE_H - 20, &img_store);
		else
			::putimage(210, BACK_H - BUTTON_STORE_H - 20, &img_store_gray);
	}
	else if (page == APP_STORE)
	{
		if (!button_return)
			::putimage(0, 0, &img_store_return);
		else
			::putimage(0, 0, &img_store_return_gray);
		if (!have_new_gunner[1]) {
			if (!button_buy_30)
				::putimage(100 + 300 / 2 - BUTTON_BUY_W / 2, 240 + 165 + 30, &img_buy_30);
			else
				::putimage(100 + 300 / 2 - BUTTON_BUY_W / 2, 240 + 165 + 30, &img_buy_30_gray);
		}
		else {
			if (!using_gunner[1])
				::putimage(100 + 300 / 2 - BUTTON_BUY_W / 2, 240 + 165 + 30, &img_gunner_using);
			else
				::putimage(100 + 300 / 2 - BUTTON_BUY_W / 2, 240 + 165 + 30, &img_gunner_remove);

		}
	}
}

void CPlayerApp::On_WM_LBUTTONDOWN(int x, int y)//鼠标点击
{
	if (page == APP_BEGIN) {
		if (x >= BACK_W / 2 + 80 && y >= BACK_H / 2 - 40 && x <= BACK_W / 2 + 80 + BUTTON_COPY_W && y <= BACK_H / 2 - 40 + BUTTON_COPY_H)
		{
			page = APP_GAME_COPY;
			jud_page = APP_GAME_COPY;
		}
		else if (x >= BACK_W / 2 + 80 && y >= BACK_H / 2 + 80 && x <= BACK_W / 2 + 80 + BUTTON_FORMAL_W && y <= BACK_H / 2 + 80 + BUTTON_FORMAL_H)
		{
			page = APP_GAME_FORMAL;
			jud_page = APP_GAME_FORMAL;
		}
		else if (x >= 210 && y >= BACK_H - BUTTON_STORE_H - 20 && x <= 210 + BUTTON_STORE_W && y <= BACK_H - BUTTON_STORE_H - 20 + BUTTON_STORE_H)
		{
			page = APP_STORE;
			jud_page = APP_STORE;
		}
	}
	else if (page == APP_STORE)
	{
		if (x > 0 && x <= BUTTON_RETURN_W && y > 0 && y <= BUTTON_RETURN_H)
		{
			page = APP_BEGIN;
			jud_page = APP_BEGIN;
		}
		if (x > 100 + 300 / 2 - BUTTON_BUY_W / 2 && x <= 100 + 300 / 2 - BUTTON_BUY_W / 2 + BUTTON_BUY_W && y > 240 + 165 + 30 && y <= 240 + 165 + 30 + BUTTON_BUY_H)
		{
			if (!have_new_gunner[1])
			{
				if (money >= 30) {
					::MessageBox(m_hwnd, L"恭喜您购买成功！！！", L"提示", MB_OK);
					money -= 30;
					have_new_gunner[1] = 1;
				}
				else
					::MessageBox(m_hwnd, L"抱歉，您的金币不足。。。", L"提示", MB_OK);
			}
			else
			{
				if (!using_gunner[1]) {
					using_gunner[1] = 1;
					user.changeGunnerCloth(gunner_clothes.img[1], gunner_clothes.img_up_down[1]);
					::MessageBox(m_hwnd, L"使用成功！", L"提示", MB_OK);
				}
				else {
					using_gunner[1] = 0;
					user.changeGunnerCloth(gunner_clothes.img[0], gunner_clothes.img_up_down[0]);
					::MessageBox(m_hwnd, L"已卸下该皮肤。", L"提示", MB_OK);
				}
			}
			
		}
	}
}

void CPlayerApp::On_WM_MOUSEMOVE(int x, int y)//鼠标移动判断
{
	if (page == APP_BEGIN) {
		if (x >= BACK_W / 2 + 80 && y >= BACK_H / 2 - 40 && x <= BACK_W / 2 + 80 + BUTTON_COPY_W && y <= BACK_H / 2 - 40 + BUTTON_COPY_H)
			button_copy = 1;
		else
			button_copy = 0;
		if (x >= BACK_W / 2 + 80 && y >= BACK_H / 2 + 80 && x <= BACK_W / 2 + 80 + BUTTON_FORMAL_W && y <= BACK_H / 2 + 80 + BUTTON_FORMAL_H)
			button_formal = 1;
		else
			button_formal = 0;
		if (x >= 210 && y >= BACK_H - BUTTON_STORE_H - 20 && x <= 210 + BUTTON_STORE_W && y <= BACK_H - BUTTON_STORE_H - 20 + BUTTON_STORE_H)
			button_store = 1;
		else
			button_store = 0;
	}
	else if (page == APP_STORE)
	{
		if (x > 0 && x <= BUTTON_RETURN_W && y > 0 && y <= BUTTON_RETURN_H)
			button_return = 1;
		else
			button_return = 0;
		if (x > 100 + 300 / 2 - BUTTON_BUY_W / 2 && x <= 100 + 300 / 2 - BUTTON_BUY_W / 2 + BUTTON_BUY_W && y > 240 + 165 + 30 && y <= 240 + 165 + 30 + BUTTON_BUY_H)
			button_buy_30 = 1;
		else
			button_buy_30 = 0;
	}
}

void CPlayerApp::On_WM_TIMER(WPARAM w, LPARAM)//动态操作控制端
{
	switch (w) {
	case CHECK_KEYDOWN_TIMER://玩家移动
		{
			if (::GetAsyncKeyState(VK_UP))
			{
				user.direct = VK_UP;
				user.state = 0;
				if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
				{
					user.move();
				}
			}
			if (::GetAsyncKeyState(VK_DOWN))
			{
				user.direct = VK_DOWN;
				user.state = 0;
				if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
					user.move();
			}
			if (::GetAsyncKeyState(VK_LEFT))
			{
				user.direct = VK_LEFT;
				if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
					user.move();
			}
			if (::GetAsyncKeyState(VK_RIGHT))
			{
				user.direct = VK_RIGHT;
				if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
					user.move();
			}
			break;
		}
	case GUNNER_MOVE_TIMER://炮弹移动
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
			{
				user_gunner_list.moveAll();
				monster_gunner_list.moveAll();
			}
			break;
		}
	case MONSTER_CREATE_TIMER://生成敌人坦克
		{
			CMonster* p;
			switch (jud_page)
			{
			case APP_GAME_COPY://无尽关卡
				p = new CMonsterWeak;
				if (p) {
					p->init();
					monster_list.monsterList.push_back(p);
				}
				break;
			case APP_GAME_FORMAL://闯关关卡
				int r = CMonster::rd() % 100;
				if (r < strong_frequency)
				{
					p = new CMonsterWeak;
				}
				else {
					/*大坦克*/
					p = new CMonsterStrong;
				}
				if (p) {
					p->init();
					monster_list.monsterList.push_back(p);
				}
				break;
			}
			break;
		}
	case MONSTER_MOVE_TIMER://坦克移动
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
			{
				monster_list.moveAll();
			}
			break;
		}
	case CHECK_HIT_TIMER://检测坦克碰撞及坦克受击
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
			{
				list<CMonster*>::iterator ite_mon = monster_list.monsterList.begin();
				bool jud = 0;
				while (ite_mon != monster_list.monsterList.end())
				{
					if ((*ite_mon)->CrashUser(&user))
					{
						if ((*ite_mon)->type == MONSTER_STRONG)
							user.hurt_self(MONSTER_STRONG_HURT);
						else if ((*ite_mon)->type == MONSTER_WEAK)
							user.hurt_self(MONSTER_WEAK_HURT);
						delete (*ite_mon);
						*ite_mon = nullptr;
						ite_mon = monster_list.monsterList.erase(ite_mon);
						if (user.get_blood() <= 0) {
							jud_page = APP_BEGIN;
							if (page == APP_GAME_COPY)
								::MessageBox(m_hwnd, L"你已死亡，金币全部流失。。。", L"提示", MB_OK);
							else if (page == APP_GAME_FORMAL)
								::MessageBox(m_hwnd, L"你已死亡，闯关失败！！！", L"提示", MB_OK);
							page = APP_BEGIN;
							copy_init();
							break;
						}
						continue;
					}
					list<CGunner*>::iterator ite_gun = user_gunner_list.gunnerList.begin();
					while (ite_gun != user_gunner_list.gunnerList.end())
					{
						if ((*ite_gun)->IsHitGoal(*ite_mon))
						{
							(*ite_mon)->hurt_self();
							delete (*ite_gun);
							*ite_gun = nullptr;
							ite_gun = user_gunner_list.gunnerList.erase(ite_gun);
							if ((*ite_mon)->blood <= 0)
							{
								//将击败的坦克放入死亡坦克链表
								monster_list.deal_monsterList.push_back(*ite_mon);
								if ((*ite_mon)->add_money == 1)
								{
									if ((*ite_mon)->type == MONSTER_WEAK)
										tem_money += 1;
									else if ((*ite_mon)->type == MONSTER_STRONG)
										tem_money += 3;
								}
								else
								{
									if (user.get_blood() < 5)
										user.add_blood();
								}
								ite_mon = monster_list.monsterList.erase(ite_mon);
								jud = 1;
								break;
							}
							continue;
						}
						ite_gun++;
					}
					if (jud == 1)
						jud = 0;
					else
						ite_mon++;
				}
			}
			break;
		}
	case MONSTER_SEND_TIMER://坦克发射炮弹
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
			{
				monster_list.sendAll(monster_gunner_list);
			}
			break;
		}
	case ENEMY_HURT_TIMER://玩家被射击
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL) {
				list<CGunner*>::iterator ite = monster_gunner_list.gunnerList.begin();
				while (ite != monster_gunner_list.gunnerList.end())
				{
					if (*ite)
					{
						if ((*ite)->IsHitGoal(&user))
						{
							if ((*ite)->source == MONSTER_STRONG)
								user.hurt_self(MONSTER_STRONG_HURT);
							else
								user.hurt_self(MONSTER_WEAK_HURT);
							if (user.get_blood() <= 0) {
								jud_page = APP_BEGIN;
								if (page == APP_GAME_COPY)
									::MessageBox(m_hwnd, L"你已死亡，金币全部流失。。。", L"提示", MB_OK);
								else if (page == APP_GAME_FORMAL)
									::MessageBox(m_hwnd, L"你已死亡，闯关失败！！！", L"提示", MB_OK);
								page = APP_BEGIN;
								copy_init();
								break;
							}
							delete (*ite);
							*ite = nullptr;
							ite = monster_gunner_list.gunnerList.erase(ite);
							continue;
						}
					}
					ite++;
				}
				break;
			}
		}
	case CHANGE_IMAGE_TIMER://坦克被击败掉宝
		{
			if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL) {
				list<CMonster*>::iterator ite = monster_list.deal_monsterList.begin();
				while (ite != monster_list.deal_monsterList.end())
				{
					if (*ite) {
						--(*ite)->show_index;
						if ((*ite)->show_index <= 0)
						{
							delete (*ite);
							*ite = nullptr;
							ite = monster_list.deal_monsterList.erase(ite);
							continue;
						}
					}
					ite++;
				}
				break;
			}
			break;
		}
	case GAME_SUCCESS_TIMER://游戏获胜判断
		{
			if (jud_page == APP_GAME_FORMAL && tem_money >= require)
			{
				if (require != 50)
				{
					require += 10;
					jud_page = APP_BEGIN;
					::MessageBox(m_hwnd, L"恭喜成功通过该关卡！\n目标提高，难度略微提升...", L"提示", MB_OK);
					jud_page = APP_GAME_FORMAL;
					copy_init();
					strong_frequency -= 15;
					jud_page = APP_GAME_FORMAL;
				}
				else {
					jud_page = APP_BEGIN;
					::MessageBox(m_hwnd, L"达到最终目标，恭喜已通过全部关卡！\n奖励您10000金币！！！", L"提示", MB_OK);
					money += 10000;
					page = APP_BEGIN;
					copy_init();
					require = 10;
					strong_frequency = 40;
				}
				
			}
			break;
		}
	}
}

void CPlayerApp::On_WM_KEYDOWN(int key)//发射子弹和逃离
{
	if (key == VK_SPACE)
	{
		user.state = 1;
		if (jud_page == APP_GAME_COPY || jud_page == APP_GAME_FORMAL)
		{
			if (user.get_x() + USER_GAME_W / 2 > BACK_W - OUT_DOOR_W && user.get_y() + USER_GAME_H / 2 > BACK_H - OUT_DOOR_W && page == APP_GAME_COPY)
			{
				money += tem_money;
				jud_page = APP_BEGIN;
				wstring ws = L"恭喜您，逃离成功！！！\n本次逃生获得";
				wchar_t sc[10] = { 0 };
				_itow_s(tem_money, sc, 10);
				ws += sc;
				ws += L"金币！";
				::MessageBox(m_hwnd, ws.c_str(), L"提示", MB_OK);
				page = APP_BEGIN;
				copy_init();
				
			}
			else
			user_gunner_list.gunnerList.push_back(user.sendGun());
		}
	}
}