#include "pch-il2cpp.h"
#include "menu.hpp"
#include "imgui/imgui.h"
#include "tabs/about_tab.h"
#include "tabs/doors_tab.h"
#include "tabs/game_tab.h"
#include "tabs/host_tab.h"
#include "tabs/players_tab.h"
#include "tabs/radar_tab.h"
#include "tabs/replay_tab.h"
#include "tabs/esp_tab.h"
#include "tabs/sabotage_tab.h"
#include "tabs/self_tab.h"
#include "tabs/settings_tab.h"
#include "tabs/tasks_tab.h"
#ifdef _DEBUG
#include "tabs/debug_tab.h"
#endif
#include "state.hpp"
#include "gui-helpers.hpp"

namespace Menu {
	static bool openAbout = false;
	static bool openSettings = false;
	static bool openGame = false;
	static bool openSelf = false;
	static bool openRadar = false;
	static bool openReplay = false;
	static bool openEsp = false;
	static bool openPlayers = false;
	static bool openTasks = false;
	static bool openSabotage = false;
	static bool openDoors = false;
	static bool openHost = false;
#ifdef _DEBUG
	static bool openDebug = false;
#endif
	// static std::string searchQuery = (std::string)"";

	struct SearchEntry {
		std::string Name;
		std::string SubGroup; // empty if the tab has no sub-groups or setting isn't mapped
	};

	std::map<std::string, std::vector<SearchEntry>> categories = {
		{"设置", {
			{"聊天时允许使用快捷键", "常规"},
			{"允许点击穿透菜单界面", "常规"}, {"额外命令", "常规"},
			{"启动时始终显示菜单", "常规"}, {"紧急关闭警告", "常规"},
			{"Config", "常规"}, {"帧率过低时自动退出", "常规"}, {"最低帧率", "常规"}, 
			{"Set As Account Name", "常规"}, {"设置名称", "常规"}, {"自动设置名称", "常规"}, 
			{"自定义代码", "常规"}, {"替换主播模式房间代码", "常规"}, {"RGB 房间代码", "常规"},  
			{"解锁外观", "常规"}, {"解锁所有成就", "常规"}, {"允许其他模组用户看到你正在使用 SickoMenu", "常规"}, 
			{"伪装访客账号（仅快速聊天）", "伪装"}, {"使用自定义好友代码（仅新账号/访客账号）", "伪装"}, {"伪装等级", "伪装"},
			{"伪装平台", "伪装"}, {"伪装 PSN 平台 ID", "伪装"},
			{"伪装平台名称", "伪装"}, {"自定义服务器设置", "伪装"}, {"强制使用 DTLS", "伪装"},
			{"伪装 Xbox 平台 ID", "伪装"}, {"房主模式下降低反作弊强度（+25 模式）", "伪装"},
			{"隐藏水印", "自定义"}, {"隐藏模组标记", "自定义"},
			{"菜单主题颜色", "自定义"}, {"渐变主题", "自定义"},
			{"渐变主题", "自定义"}, {"背景与主题匹配", "自定义"},
			{"RGB 菜单主题", "自定义"}, {"重置菜单主题", "自定义"},
			{"不透明度", "自定义"}, {"简洁主菜单", "自定义"},
			{"显示更多星星", "自定义"}, {"创建游戏界面星空效果", "自定义"},
			{"寻找游戏界面星空效果", "自定义"},
			{"深色游戏主题", "自定义"},
			{"自定义游戏主题", "自定义"}, {"更改聊天字体", "自定义"},
			{"显示 FPS", "自定义"}, {"显示时间", "自定义"},
			{"浅色模式", "自定义"}, {"显示界面边框", "自定义"},
			{"菜单缩放", "自定义"}, {"禁用动画", "自定义"},
			{"动画速度", "自定义"}, {"圆角半径倍率", "自定义"},
			{"Toast Notification Alignment", "自定义"}, {"同时显示的最大 Toast 数量", "自定义"},
			{"身份颜色", "自定义"}, {"其他颜色", "自定义"},
			{"显示/隐藏菜单", "快捷键"}, {"显示/隐藏控制台", "快捷键"},
			{"显示/隐藏雷达", "快捷键"}, {"显示/隐藏回放", "快捷键"},
			{"切换始终显示聊天按钮", "快捷键"}, {"读取幽灵消息", "快捷键"},
			{"紧急模式", "快捷键"}, {"离开游戏", "快捷键"},
			{"启用/禁用 HUD", "快捷键"}, {"自由视角", "快捷键"},
			{"缩放", "快捷键"}, {"穿墙", "快捷键"},
			{"自动击杀", "快捷键"}, {"重置外观", "快捷键"},
			{"立即混淆", "快捷键"}, {"修复所有破坏", "快捷键"},
			{"关闭所有舱门", "快捷键"}, {"关闭当前房间舱门", "快捷键"},
			{"完成所有任务", "快捷键"}, {"取消开始游戏", "快捷键"}
		}},
		{"游戏", {
			{"玩家速度倍率", "常规"}, {"击杀距离", "常规"},
			{"速度倍率", "常规"}, {"修改击杀距离", "常规"}, {"随机颜色", "常规"},
			{"设置颜色", "常规"}, {"狙击颜色", "常规"}, {"控制台", "常规"},
			{"重置外观", "常规"}, {"击杀所有人", "常规"}, {"保护所有人", "常规"},
			{"禁用通风管", "常规"}, {"进入通风管时暂停封锁", "常规"},
			{"刷屏举报", "常规"}, {"将所有人传送至通风管", "常规"}, {"将所有人传送至随机通风管", "常规"},
			{"让所有人乘坐滑索（从下到上）", "常规"}, {"让所有人乘坐滑索（从上到下）", "常规"},
			{"让所有人反复乘坐滑索", "常规"}, {"传送通风管时忽略自己", "常规"}, {"滑索操作时忽略自己", "常规"},
			{"持续将所有人传送至通风管", "常规"}, {"持续将所有人传送至随机通风管", "常规"},
			{"尝试封禁所有人", "常规"}, {"给予所有人击杀免疫", "常规"}, {"击杀所有船员", "常规"},
			{"击杀所有内鬼", "常规"}, {"将所有人踢出通风管", "常规"},
			{"结束会议", "常规"},
			{"Chat Message", "聊天"}, {"发送", "聊天"}, {"发送 SickoChat", "聊天"}, {"刷屏", "聊天"},
			{"聊天预设", "聊天"}, {"忽略白名单玩家［封禁/踢出］", "工具"},
			{"尝试使房间崩溃", "工具"}, {"让玩家出生在随机通风管", "工具"},
			{"启用反作弊（SMAC）", "反作弊"},
			{"白名单", "反作弊"}, {"黑名单", "反作弊"},
			{"Remove Lobby", "工具"}, {"Remove Map", "工具"},
			{"封禁所有人", "工具"}, {"踢出所有人", "工具"},
			{"Kick AFK Players", "工具"}, {"启用挂机通知", "工具"},
			{"仅限白名单玩家", "工具"}, {"启用白名单通知", "工具"},
			{"封禁反复重新加入的玩家", "工具"}, {"通过名称检查器警告/踢出", "工具"},
			{"显示玩家数据通知", "工具"}, {"踢出已警告玩家", "工具"},
			{"封禁已警告玩家", "工具"}, {"Notify Warned Players", "工具"},
			{"启用临时封禁系统", "工具"}, {"Notify Warned Players", "工具"},
			{"玩家历史记录", "历史记录"}, {"房间历史记录", "历史记录"}
		}},
		{"自身", {
			{"最大视野", "视觉效果"}, {"透视墙体", "视觉效果"}, {"禁用 HUD", "视觉效果"}, {"自由视角", "视觉效果"},
			{"缩放", "视觉效果"},
			{"滚动鼠标滚轮缩放 / Shift + 滚动鼠标滚轮调整自由视角速度", "视觉效果"}, {"平滑缩放", "视觉效果"}, {"缩放时显示阴影", "视觉效果"},
			{"始终显示聊天按钮", "视觉效果"}, {"允许在聊天中使用 Ctrl+(C/V)", "视觉效果"},
			{"读取幽灵发送的消息", "视觉效果"}, {"读取和发送 SickoChat", "视觉效果"},
			{"移动比赛信息指南 HUD 按钮", "视觉效果"}, {"自定义名称", "视觉效果"},
			{"为所有人设置自定义名称", "视觉效果"}, {"揭示身份", "视觉效果"},
			{"本地化身份名称", "视觉效果"}, {"缩写身份名称", "视觉效果"},
			{"在名称旁显示玩家颜色圆点", "视觉效果"}, {"在房间中显示玩家信息", "视觉效果"},
			{"显示房间信息", "视觉效果"}, {"隐藏白名单玩家的信息", "视觉效果"},
			{"揭示投票", "视觉效果"}, {"揭示匿名投票", "视觉效果"},
			{"查看幽灵", "视觉效果"}, {"查看幻影", "视觉效果"},
			{"查看通风管中的玩家", "视觉效果"}, {"查看保护状态", "视觉效果"},
			{"查看击杀冷却", "视觉效果"}, {"看穿伪装", "视觉效果"},
			{"禁用击杀动画", "视觉效果"}, {"禁用房间音乐", "视觉效果"},
			{"旧版延迟文本", "视觉效果"}, {"显示房主", "视觉效果"},
			{"显示投票踢出", "视觉效果"}, {"显示聊天冷却", "视觉效果"}, {"扩展聊天字符限制", "视觉效果"}, {"退出会议", "视觉效果"},
			{"解锁通风管", "工具"}, {"在通风管内和变形时移动", "工具"}, {"始终移动", "工具"},
			{"使身份技能绕过通讯破坏", "工具"}, {"存活时不受投票限制", "工具"},
			{"断线时复制房间代码", "工具"}, {"穿墙", "工具"},
			{"禁用追寻者动画", "工具"}, {"增强聊天通知", "工具"}, {"改进房间代码输入", "工具"}, {"扩展通知", "工具"},
			{"增强消息提示音", "工具"}, {"游戏结束后自动重新加入", "工具"},
			{"禁用嘘声动画", "工具"}, {"控制宠物", "工具"},
			/*{"自动击杀", "工具"}, */{"击杀时报告尸体", "工具"}, {"防止自我报告", "工具"},
			{"伪装存活", "工具"}, {"无敌模式", "工具"}, {"传送", "工具"}, {"旋转所有人", "工具"},
			{"选择身份", "工具"}, {"设置身份", "工具"}, {"设置伪装身份", "工具"}, {"自动设置伪装身份", "工具"},
			{"无限紧急会议", "身份"}, {"梯子/滑索无冷却", "身份"},
			{"通风管无冷却", "身份"}, {"无限通风管时间", "身份"},
			{"生命体征仪无冷却", "身份"}, {"无限电池", "身份"},
			{"追踪无冷却", "身份"}, {"无限追踪", "身份"},
			{"审问无冷却", "身份"}, {"无需任务要求", "身份"},
			{"保护无冷却", "身份"}, {"刷新无冷却", "身份"}, {"击杀无冷却", "身份"},
			{"击杀其他内鬼", "身份"}, {"击杀范围", "身份"},
			{"以杀手身份完成任务", "身份"}, {"禁用变形动画", "身份"}, {"无限变形时间", "身份"},
			{"Cycler", "随机功能"}, {"会议期间循环", "随机功能"},
			{"在玩家之间循环", "随机功能"}, {"为所有人循环", "随机功能"},
			{"混淆器（随意随机外观）", "随机功能"},
			{"外观预设", "随机功能"}, {"不受断线惩罚", "反利用"},
			{"抵御针对性破坏（非房主）", "反利用"}, {"抵御未经授权的传送", "反利用"},
			{"抵御未经授权的滑索", "反利用"}, {"抵御封禁尝试", "反利用"},
			{"忽略未经授权的消失操作", "反利用"}, {"抵御针对自己的投票踢出", "反利用"},
			{"阻止房间崩溃尝试", "反利用"}, {"阻止针对所有人的通风管传送漏洞", "反利用"},
			{"文本编辑器", "文本编辑器"}
		}},
		{"雷达", {
			{"显示雷达", ""}, {"显示尸体", ""}, {"显示幽灵", ""},
			{"右键点击传送", ""}, {"Shift + 左键点击：关闭房间舱门", ""},
			{"会议期间隐藏雷达", ""}, {"绘制玩家图标", ""}, {"锁定雷达位置", ""}, {"显示边框", ""},
			{"雷达颜色", ""}
		}},
		{"回放", {
			{"显示回放", ""}, {"Show Only last Seconds", ""}, {"会议结束后清除", ""},
			{"绘制玩家图标", ""}, {"回放地图颜色", ""}
		}},
		{"透视", {
			{"显示透视", ""}, {"显示玩家", ""},
			{"显示幽灵", ""}, {"显示尸体", ""},
			{"显示追踪线和文字阴影", ""}, {"追踪线粗细", ""}, {"文字大小", ""},
			{"会议期间隐藏", ""}, {"显示方框", ""},
			{"显示追踪线", ""}, {"显示距离", ""},
			{"使用身份颜色替代玩家颜色", ""},
			{"显示船员", ""}, {"显示内鬼", ""},
		}},
		{"玩家", {
			{"召开会议", "玩家"}, {"所有人跳过投票", "玩家"},
			{"报告尸体", "玩家"}, {"观战", "玩家"},
			{"Kill", "玩家"}, {"传送击杀", "玩家"},
			{"踢出", "玩家"}, {"投票踢出", "玩家"},
			{"尝试封禁", "玩家"}, {"封禁", "玩家"},
			{"黑名单", "玩家"}, {"白名单", "玩家"},
			{"Shift", "玩家"}, {"Protect", "玩家"},
			{"投票免疫", "玩家"}, {"传送至通风管", "玩家"}, {"传送至随机通风管", "玩家"},
			{"Force Climb Zipline", "玩家"}, {"反复乘坐滑索", "玩家"},
			{"反复传送至通风管", "玩家"}, {"反复传送至随机通风管", "玩家"},
			{"给予击杀免疫", "玩家"}, {"移除击杀免疫", "玩家"},
			{"Warn", "玩家"},
			{"以指定玩家发送空白聊天", "整蛊"}, {"强制由指定玩家召开会议", "整蛊"},
			{"自我报告", "整蛊"}, {"复制外观", "整蛊"},
			{"外观窃取器", "整蛊"}, {"外观重置器", "整蛊"},
			{"循环击杀", "整蛊"}, {"Shapeshift Player To", "整蛊"},
			{"取消玩家变形", "整蛊"}, {"Turn Player Into", "整蛊"},
			{"重置玩家", "整蛊"}, {"将所有人变形为", "整蛊"},
			{"取消所有人变形", "整蛊"}, {"将所有人变为", "整蛊"},
			{"重置所有人", "整蛊"}, {"投票淘汰", "整蛊"},
			{"传送至", "整蛊"}, {"附着至", "整蛊"},
			{"变为幽灵", "整蛊"}, {"设置身份", "整蛊"},
			{"清除任务列表", "整蛊"}, {"刷屏任务列表", "整蛊"},
			{"强制设置颜色", "整蛊"}, {"随机颜色", "整蛊"}, {"循环颜色", "整蛊"},
			{"悄悄话给", "整蛊"}, {"循环颜色", "整蛊"},
			{"窃取数据", "信息"}, {"复制 PUID", "信息"},
			{"复制好友代码", "信息"}, {"举报玩家", "信息"},
			{"临时封禁", "信息"}, {"身份", "信息"},
		}},
		{"任务", {
			{"耗尽躲藏计时器", ""}, {"完成所有任务", ""},
			{"清除所有人的任务列表", ""}, {"刷屏所有人的任务列表", ""},
			{"忽略视觉任务关闭限制", ""}, {"播放医疗室扫描动画", ""},
			{"播放护盾动画", ""}, {"播放垃圾动画", ""},
			{"播放武器动画", ""}, {"伪造摄像头使用状态", ""},
			{"任务强制管理", ""}, {"禁用任务", ""}
		}},
		{"破坏", {
			{"禁用破坏", ""}, {"自动修复破坏", ""}, {"修复破坏", ""}, {"破坏所有系统", ""},
			{"随机破坏", ""}, {"破坏灯光", ""}, {"破坏反应堆", ""}, {"破坏地震稳定器", ""},
			{"破坏坠毁课程", ""}, {"破坏氧气", ""}, {"启用蘑菇混乱", ""},
			{"破坏通讯", ""}, {"禁用灯光", ""}, {"禁用灯光［自动移动开关］", ""},
			{"禁用修复通讯", ""}, {"反复破坏反应堆", ""}, {"反复破坏氧气", ""}, {"无限蘑菇混乱", ""}
		}},
		{"舱门", {
			{"关闭所有舱门", ""}, {"关闭房间舱门", ""}, {"锁定所有舱门", ""}, {"解除所有舱门锁定", ""}, {"使用时自动打开舱门", ""}
		}},
		{"房主", {
			{"选择身份", "工具"}, {"禁用身份分配", "工具"}, {"随机分配身份", "工具"}, {"隐藏身份列表", "工具"},
			{"自定义内鬼数量", "工具"}, {"Impostor Count", "工具"}, {"Always Role", "工具"}, {"强制开始游戏", "工具"},
			{"取消游戏开始", "工具"}, {"始终允许点击开始按钮", "工具"},
			{"修改开始倒计时", "工具"}, {"Don't Reset Start State on Player Joins", "工具"},
			{"禁用会议", "工具"}, {"禁用破坏", "工具"}, {"禁用所有投票踢出", "工具"}, {"禁用游戏结束", "工具"}, {"结束游戏", "工具"},
			{"反复移动平台", "工具"}, {"结束会议", "工具"}, {"禁用游戏结束", "工具"}, {"结束游戏", "工具"},
			{"烟花", "工具"}, {"允许玩家以首选颜色加入", "工具"}, {"强制设置所有人的颜色", "工具"},
			{"为所有人设置颜色", "工具"}, {"为所有人随机分配颜色", "工具"}, {"解锁击杀按钮", "工具"},
			{"游戏模式", "工具"}, {"游戏时长", "工具"}, {"观战模式", "工具"}, {"显示房间计时器", "工具"}, {"自动开始游戏", "工具"},
			{"显示房间计时器", "工具"}, {"自动开始游戏", "工具"}, {"观战模式", "工具"},
			{"隐身时击杀", "工具"}, {"绕过守护天使保护", "工具"}, {"Level Farm", "工具"},
			{"解锁击杀按钮", "工具"}, {"Allow Killing in Lobbies", "工具"}, {"隐身时击杀", "工具"},
			{"禁用破坏", "设置"}, {"房主预设", "设置"}, {"隐身时击杀", "设置"},
			{"Game Options", "设置"},
			{"生成房间", "生成/移除"}, {"移除房间", "生成/移除"},
			{"生成地图", "生成/移除"}, {"移除地图", "生成/移除"}, {"移除地图中的全部对象", "生成/移除"},
			{"移除所有房间", "生成/移除"}, {"移除所有地图", "生成/移除"},
			{"身份", "管理"}, {"Ranks", "管理"},
		}},
#ifdef _DEBUG
		{"调试", {
			{"启用遮挡剔除", ""}, {"强制加载设置", ""}, {"强制保存设置", ""}, {"清空 RPC 队列", ""},
			{"记录 Unity 调试消息", ""}, {"记录 Hook 调试消息", ""},
			{"显示示例通知", ""}, {"显示示例通知（长文本）", ""},
			{"回放", ""}, {"Colors", ""}, {"Profiler", ""},
			{"实验功能", ""}, {"启用反作弊（SMAC）", ""}, {"积分系统（仅限房主）", ""}
		}},
#endif
		// Add more settings here as needed
	};

	void CloseAllOtherTabs(Tabs openTab) {
		openAbout = openTab == Tabs::About;
		openSettings = openTab == Tabs::Settings;
		openGame = openTab == Tabs::Game;
		openSelf = openTab == Tabs::Self;
		openRadar = openTab == Tabs::Radar;
		openReplay = openTab == Tabs::Replay;
		openEsp = openTab == Tabs::Esp;
		openPlayers = openTab == Tabs::Players;
		openTasks = openTab == Tabs::Tasks;
		openSabotage = openTab == Tabs::Sabotage;
		openDoors = openTab == Tabs::Doors;
		openHost = openTab == Tabs::Host;
#ifdef _DEBUG
		openDebug = openTab == Tabs::Debug;
#endif
	}

	int DEFAULT_MENU_WIDTH = 600;
	int DEFAULT_MENU_HEIGHT = 450;

	void Init() {
		ImGui::SetNextWindowSize(ImVec2((float)DEFAULT_MENU_WIDTH, (float)DEFAULT_MENU_HEIGHT) * State.dpiScale, ImGuiCond_None);
		ImGui::SetNextWindowBgAlpha(State.MenuThemeColor.w);
	}

	bool init = false;
	bool firstRender = true;
	bool isPanicWarning = false;

	std::string ToLower(const std::string& str) {
		std::string lowerStr = str;
		std::transform(lowerStr.begin(), lowerStr.end(), lowerStr.begin(), ::tolower);
		return lowerStr;
	}

	static std::string StrRev(std::string str) {
		std::string new_str = str;
		std::reverse(new_str.begin(), new_str.end());
		return new_str;
	}

	Tabs CategoryNameToTab(const std::string& name) {
		if (name == "设置") return Tabs::Settings;
		if (name == "游戏") return Tabs::Game;
		if (name == "自身") return Tabs::Self;
		if (name == "雷达") return Tabs::Radar;
		if (name == "回放") return Tabs::Replay;
		if (name == "透视") return Tabs::Esp;
		if (name == "玩家") return Tabs::Players;
		if (name == "任务") return Tabs::Tasks;
		if (name == "破坏") return Tabs::Sabotage;
		if (name == "舱门") return Tabs::Doors;
		if (name == "房主") return Tabs::Host;
#ifdef _DEBUG
		if (name == "调试") return Tabs::Debug;
#endif
		return Tabs::About;
	}

		bool IsTabUsable(Tabs tab) {
		if (tab == Tabs::About || tab == Tabs::Settings || tab == Tabs::Game || tab == Tabs::Self ||
			tab == Tabs::Radar || tab == Tabs::Replay || tab == Tabs::Esp) return true;

		if ((IsInGame() || IsInLobby()) && tab == Tabs::Players) return true;

			if (((IsInGame() && Game::pLocalPlayer && *Game::pLocalPlayer &&
				  GetPlayerData(*Game::pLocalPlayer) && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) ||
				 (IsInLobby() && IsHost())) &&
				tab == Tabs::Tasks) return true;

		if ((IsInGame() && ShipStatus__TypeInfo->static_fields->Instance != NULL) &&
			tab == Tabs::Sabotage) return true;

		if ((IsInGame() && !State.mapDoors.empty()) && tab == Tabs::Doors) return true;

		if (IsHost() && tab == Tabs::Host) return true;

#ifdef _DEBUG
		if (tab == Tabs::Debug) return true;
#endif

		return false;
	}

	void OpenTabSubGroup(const std::string& tabName, const std::string& subGroup) {
		if (subGroup.empty()) return;
		if (tabName == "设置") SettingsTab::OpenSubGroup(subGroup);
		else if (tabName == "游戏") GameTab::OpenSubGroup(subGroup);
		else if (tabName == "自身") SelfTab::OpenSubGroup(subGroup);
		else if (tabName == "玩家") PlayersTab::OpenSubGroup(subGroup);
		else if (tabName == "房主") HostTab::OpenSubGroup(subGroup);
	}

	void RenderSearchResults() {
		if (State.searchQuery.size() == 0) return;

		std::string lowerQuery = ToLower(State.searchQuery);

		// category name -> first matching sub-group found for it
		std::vector<std::pair<std::string, std::string>> searchResults = {};

		for (const auto& category : categories) {
			for (const auto& entry : category.second) {
#ifdef _DEBUG
				if (category.first == "调试" && !State.showDebugTab) continue;
#endif
				if (ToLower(entry.Name).find(lowerQuery) != std::string::npos) {
					searchResults.push_back({ category.first, entry.SubGroup });
					break;
				}
			}
		}
		ImGui::TextColored(ImVec4(0.f, 0.f, 0.f, 0.f), "space");
		if (searchResults.size() == 0) BoldText("No results.");
		else {
			BoldText(("Search Result" + std::string(searchResults.size() == 1 ? "" : "s")).c_str());
			for (auto& [tabName, subGroup] : searchResults) {
				std::string label = /*subGroup.empty() ? */tabName/* : (tabName + " > " + subGroup)*/;
				if (ImGui::Selectable((label + "##searchresult").c_str())) {
					Tabs selectedTab = CategoryNameToTab(tabName);
					if (IsTabUsable(selectedTab)) {
						CloseAllOtherTabs(selectedTab);
						OpenTabSubGroup(tabName, subGroup);
					}
				}
			}
		}
	}

	struct Snowflake {
		ImVec2 pos = ImVec2(0.f, 0.f);
		int radius = 2;
		int hSpeed = 0;
		int vSpeed = 45;
		float opacity = 0.5;
	};

	void RandomizeSnowflakeParameters(Snowflake* flake) {
		flake->pos.x = (float)randi(0, DEFAULT_MENU_WIDTH);
		flake->pos.y = (float)randi(0, DEFAULT_MENU_HEIGHT / 5); // force the snowflakes to "respawn" near the top of the window, since the top looks empty otherwise
		flake->radius = randi(2, 4);
		flake->hSpeed = randi(-3, 3);
		flake->vSpeed = randi(30, 60);
		flake->opacity = randi(25, 75) / 100.f;
	}

	bool snowInit = false;
	std::vector<Snowflake> snowflakes;
	static int MAX_SNOWFLAKES = 100;

	void RenderMenuSnow(ImGuiWindow* window) {
		// OMG THOSE WHO SNOW MANGO MANGO 67 PHONK
		if (!State.WinterMode || !State.MenuSnowAnimations) return;

		ImVec2 winSize = ImGui::GetWindowSize();
		ImVec2 winMin = window->InnerRect.Min;
		ImVec2 winMax = window->InnerRect.Max;

		if (!snowInit) {
			snowInit = true;

			for (size_t i = 0; i < MAX_SNOWFLAKES; ++i) {
				Snowflake flake;

				flake.pos = ImVec2((float)randi(0, DEFAULT_MENU_WIDTH), (float)randi(0, DEFAULT_MENU_HEIGHT));
				flake.radius = randi(2, 4);
				flake.hSpeed = randi(-3, 3);
				flake.vSpeed = randi(30, 60);
				flake.opacity = randi(25, 75) / 100.f;

				snowflakes.push_back(flake);
			}
		}

		auto drawList = window->DrawList;

		float dt = ImGui::GetIO().DeltaTime;

		for (size_t i = 0; i < MAX_SNOWFLAKES; ++i) {
			Snowflake flake = snowflakes[i];
			flake.pos.x += flake.hSpeed * dt;
			flake.pos.y += flake.vSpeed * dt;

			// randomize the parameters, so it doesn't feel like the same snowflakes are getting repeated over and over again

			if (flake.pos.x < 0 || flake.pos.x > DEFAULT_MENU_WIDTH || flake.pos.y > DEFAULT_MENU_HEIGHT)
				RandomizeSnowflakeParameters(&flake);

			snowflakes[i] = flake;

			drawList->AddCircleFilled(winMin + flake.pos * State.dpiScale, flake.radius * State.dpiScale, ImGui::ColorConvertFloat4ToU32(ImVec4(1.f, 1.f, 1.f, flake.opacity)));
		}
	}

	void Render() {
		try {
			if (!init)
				Menu::Init();
			std::string modText = std::format("SickoMenu {}", State.SickoVersion);
			ImGui::Begin("SickoMenu", &State.ShowMenu, ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollWithMouse);

			RenderMenuSnow(ImGui::GetCurrentWindow());

			static ImVec4 titleCol = State.MenuThemeColor;
			if (State.RgbMenuTheme)
				titleCol = State.RgbColor;
			else
				titleCol = State.GradientMenuTheme ? State.MenuGradientColor : State.MenuThemeColor;
			titleCol.w = 1.f;
			ImGui::TextColored(titleCol, modText.c_str());
			ImVec4 DiddyCol = ImVec4(0.79f, 0.03f, 1.f, 1.f);
			/*if (State.AprilFoolsMode) {
				ImGui::SameLine(0.f, 0.f);
				if (State.DiddyPartyMode) ImGui::TextColored(DiddyCol, "［Diddy Party 模式］");
				else ImGui::TextColored(DiddyCol, IsChatCensored() || IsStreamerMode() ? "［F***son 模式］" : "［Fuckson 模式］");
			}*/
			ImGui::SameLine(ImGui::GetWindowWidth() - 19 * State.dpiScale);
			if (ImGui::Button("-")) State.ShowMenu = false; //minimize button
			//ImGui::BeginTabBar("AmongUs#TopBar", ImGuiTabBarFlags_NoTabListScrollingButtons);
			ImGui::BeginChild("###SickoMenu", ImVec2(90 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
			// Search field
			ImGui::SetNextItemWidth(70 * State.dpiScale); // Adjust the width of the input box
				if (InputStringWithHint("##Search", "搜索...", &State.searchQuery)/* && State.AprilFoolsMode*/) {
				/*if (ToLower(searchQuery) == StrRev("nosduh")) {
					State.AprilFoolsMode = !State.AprilFoolsMode;
					if (!State.AprilFoolsMode) State.DiddyPartyMode = false;
				}
				if (ToLower(searchQuery) == StrRev("yddid")) {
					State.DiddyPartyMode = !State.DiddyPartyMode;
				}*/
			}
			ImGui::SameLine(0.f, 2.f);
			if (ColoredButton(ImVec4(1.f, 0.f, 0.f, 1.f), "\u00D7")) {
				State.searchQuery = "";
			}

			if (ImGui::Selectable("关于", openAbout)) {
				CloseAllOtherTabs(Tabs::About);
			}
			if (ImGui::Selectable("设置", openSettings)) {
				CloseAllOtherTabs(Tabs::Settings);
			}
			if (ImGui::Selectable("游戏", openGame)) {
				CloseAllOtherTabs(Tabs::Game);
			}
			if (ImGui::Selectable("自身", openSelf)) {
				CloseAllOtherTabs(Tabs::Self);
			}
			if (ImGui::Selectable("雷达", openRadar)) {
				CloseAllOtherTabs(Tabs::Radar);
			}
			if (ImGui::Selectable("回放", openReplay)) {
				CloseAllOtherTabs(Tabs::Replay);
			}
			if (ImGui::Selectable("透视", openEsp)) {
				CloseAllOtherTabs(Tabs::Esp);
			}
			if ((IsInGame() || IsInLobby()) && ImGui::Selectable("玩家", openPlayers)) {
				CloseAllOtherTabs(Tabs::Players);
			}
				if (((IsInGame() && Game::pLocalPlayer && *Game::pLocalPlayer &&
					  GetPlayerData(*Game::pLocalPlayer) && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) ||
					 (IsInLobby() && IsHost())) && ImGui::Selectable("任务", openTasks)) {
				CloseAllOtherTabs(Tabs::Tasks);
			}
			if (IsInGame() && ShipStatus__TypeInfo->static_fields->Instance != NULL && ImGui::Selectable("破坏", openSabotage)) {
				CloseAllOtherTabs(Tabs::Sabotage);
			}
			if ((IsInGame() && !State.mapDoors.empty()) && ImGui::Selectable("舱门", openDoors)) {
				CloseAllOtherTabs(Tabs::Doors);
			}
			if (IsHost() && ImGui::Selectable("房主", openHost)) {
				CloseAllOtherTabs(Tabs::Host);
			}
#ifdef _DEBUG
			if (State.showDebugTab && ImGui::Selectable("调试", openDebug)) {
				CloseAllOtherTabs(Tabs::Debug);
			}
#endif
			RenderSearchResults();

			ImVec4 PanicCol = ImVec4(1.f, 0.f, 0.f, 1.f);
			ImVec4 GreenCol = ImVec4(0.f, 1.f, 0.f, 1.f);
			if (!isPanicWarning) {
				ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 90 * State.dpiScale, ImGui::GetWindowHeight() - 20 * State.dpiScale));
				if (/*!State.AprilFoolsMode && */ColoredButton(PanicCol, "禁用菜单")) {
					isPanicWarning = State.PanicWarning;
					if (!State.PanicWarning) {
						State.PanicMode = true;
						State.MIG_ThemeChanged = true;
						if (State.NoDisguises) State.noDisguisesUpdateFlag = true;
						if (State.ControlPet) State.DisableControlPetHand = true;
					}
				}
				/*if (State.AprilFoolsMode && ColoredButton(DiddyCol,State.DiddyPartyMode ? "Rizz Up Diddy" : 
						StrRev(std::format("nosduH {}F", IsChatCensored() || IsStreamerMode() ? "***" : "kcu")).c_str())) {
					isPanicWarning = State.PanicWarning;
					if (!State.PanicWarning) State.PanicMode = true;
				}*/
			}
			else {
				bool panicKeybind = State.KeyBinds.Toggle_Sicko != 0x00;
				ImGui::SetCursorPos(ImVec2(ImGui::GetWindowWidth() - 90 * State.dpiScale,
					ImGui::GetWindowHeight() - 65 * State.dpiScale));
				if (!panicKeybind) {
					ImGui::TextColored(PanicCol, "未启用紧急关闭");
					ImGui::TextColored(PanicCol, "快捷键！");
				}
				else {
					ImGui::TextColored(PanicCol, ("按下 " + (std::string)KeyBinds::ToString(State.KeyBinds.Toggle_Sicko)).c_str());
					ImGui::TextColored(PanicCol, ("以重新启用！"));
				}
				ImGui::TextColored(PanicCol, "是否继续？");
				if (ColoredButton(PanicCol, "是")) {
					isPanicWarning = false;
					State.PanicMode = true;
					State.MIG_ThemeChanged = true;
					if (State.ControlPet) State.DisableControlPetHand = true;
				}
				ImGui::SameLine();
				if (ColoredButton(GreenCol, "否")) {
					isPanicWarning = false;
				}
			}

			if (firstRender) {
				firstRender = false;
				CloseAllOtherTabs(Tabs::About); //welcome the user on startup
			}
			//ImGui::EndTabBar();
			ImGui::EndChild();

			//open respective tabs
			if (openAbout) AboutTab::Render();
			else {
				if (!State.HasOpenedMenuBefore) State.HasOpenedMenuBefore = true;
			}
			if (openSettings) SettingsTab::Render();
			if (openGame) GameTab::Render();
			if (openSelf) SelfTab::Render();
			if (openRadar) RadarTab::Render();
			if (openReplay) ReplayTab::Render();
			if (openEsp) EspTab::Render();
			if (openPlayers) {
				if (IsInGame() || IsInLobby()) PlayersTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openTasks) {
					if ((IsInGame() && Game::pLocalPlayer && *Game::pLocalPlayer &&
						 GetPlayerData(*Game::pLocalPlayer) && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) ||
						(IsInLobby() && IsHost())) TasksTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openSabotage) {
				if (IsInGame()) SabotageTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openDoors) {
				if (IsInGame() && !State.mapDoors.empty()) DoorsTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
			if (openHost) {
				if (IsHost()) HostTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
#ifdef _DEBUG
			if (openDebug) {
				if (State.showDebugTab) DebugTab::Render();
				else {
					CloseAllOtherTabs(Tabs::Game);
					GameTab::Render();
				}
			}
#endif

			ImGui::End();
		}
		catch (...) {
			LOG_ERROR("Exception occurred when rendering menu");
		}
	}
}
