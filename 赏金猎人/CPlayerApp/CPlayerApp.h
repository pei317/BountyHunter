#pragma once
#include"../CGameFrame/CGameFrame.h"
#include"../CBack/CBack.h"
#include"../CUser/CUser.h"
#include"../CGunnerList/CGunnerList.h"
#include"../CMonsterList/CMonsterList.h"
#include"../CGunnerClothes/CGunnerClothes.h"
class CPlayerApp :public CGameFrame {
public:
	//血图片
	IMAGE img_blood;
	//血槽图片
	IMAGE img_blood_box;
	//金币槽图片
	IMAGE img_money_box;
	// 金币图片
	IMAGE img_money;
	//目标积分图片
	IMAGE img_score;
	//出口图片
	IMAGE img_out_door;
	//主页面按钮
	IMAGE img_game_copy;
	IMAGE img_game_copy_gray;
	IMAGE img_game_formal;
	IMAGE img_game_formal_gray;
	IMAGE img_store;
	IMAGE img_store_gray;
	//商店图标
	IMAGE img_show_gunner;
	IMAGE img_tip;
	//商店按钮
	IMAGE img_store_return;
	IMAGE img_store_return_gray;
	IMAGE img_buy_30;
	IMAGE img_buy_30_gray;
	IMAGE img_gunner_using;
	IMAGE img_gunner_remove;
	//判断鼠标位置
	bool button_copy;
	bool button_formal;
	bool button_store;
	bool button_return;
	bool button_buy_30;
	bool have_new_gunner[50];
	bool using_gunner[50];
	//判断页码
	int jud_page;
	//开始背景
	CBack back;
	//玩家
	CUser user;
	//游戏页面
	int page;
	//子弹链表
	CGunnerlist user_gunner_list;
	//子弹链表
	CGunnerlist monster_gunner_list;
	//坦克链表
	CMonsterList monster_list;
	//皮肤列表
	CGunnerClothes gunner_clothes;
	//金币
	int money;
	int tem_money;
	int require;
	//大坦克频率
	int strong_frequency;

public:
	CPlayerApp();
	~CPlayerApp();
	//图像初始化
	void On_Init();
	//游戏空间初始化
	void copy_init();
	//绘制图像
	void On_Paint();
	//关闭动画
	void On_Close();
	//绑定消息和处理函数
	void InitMsgMap();
	//设置定时器
	void SetTimer();
	//杀死定时器
	void KillTimer();
	//展示金币
	void showMoney(int m);
	//展示血量
	void showBlood();
	//展示按键
	void showButton();
	//鼠标控制
	void On_WM_LBUTTONDOWN(int x, int y);
	void On_WM_MOUSEMOVE(int x, int y);

	//动态操作控制端
	void On_WM_TIMER(WPARAM w, LPARAM);
	//发射子弹
	void On_WM_KEYDOWN(int key);




};