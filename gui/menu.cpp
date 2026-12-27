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
			{"Spoof Guest Account (Quick Chat ONLY)", "伪装"}, {"Use Custom Friend Code (For New/Guest Account ONLY)", "伪装"}, {"伪装等级", "伪装"},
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
			{"Light Mode", "自定义"}, {"Show UI Borders", "自定义"},
			{"菜单缩放", "自定义"}, {"禁用动画", "自定义"},
			{"Animation Speed", "自定义"}, {"Rounding Radius Multiplier", "自定义"},
			{"Toast Notification Alignment", "自定义"}, {"Max Toasts to Show at Once", "自定义"},
			{"Role Colors", "自定义"}, {"Other Colors", "自定义"},
			{"Show/Hide Menu", "快捷键"}, {"Show/Hide Console", "快捷键"},
			{"Show/Hide Radar", "快捷键"}, {"Show/Hide Replay", "快捷键"},
			{"Toggle Always Show Chat Button", "快捷键"}, {"Read Ghost Messages", "快捷键"},
			{"Panic Mode", "快捷键"}, {"Leave Game", "快捷键"},
			{"Enable/Disable HUD", "快捷键"}, {"自由视角", "快捷键"},
			{"缩放", "快捷键"}, {"穿墙", "快捷键"},
			{"自动击杀", "快捷键"}, {"重置外观", "快捷键"},
			{"Confuse Now", "快捷键"}, {"Repair All Sabotages", "快捷键"},
			{"关闭所有舱门", "快捷键"}, {"Close Current Room Door", "快捷键"},
			{"Complete All Tasks", "快捷键"}, {"Cancel Start Game", "快捷键"}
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
			{"聊天预设", "聊天"}, {"Ignore Whitelisted Players [Ban/Kick]", "工具"},
			{"Attempt to Crash Lobby", "工具"}, {"Make Players Spawn at Random Vents", "工具"},
			{"启用反作弊（SMAC）", "反作弊"},
			{"白名单", "反作弊"}, {"黑名单", "反作弊"},
			{"Remove Lobby", "工具"}, {"Remove Map", "工具"},
			{"Ban Everyone", "工具"}, {"Kick Everyone", "工具"},
			{"Kick AFK Players", "工具"}, {"Enable AFK Notifications", "工具"},
			{"Whitelisted Players Only", "工具"}, {"Enable WL Notifications", "工具"},
			{"Ban Repeatedly Rejoining Players", "工具"}, {"Warn/Kick By Name-Checker", "工具"},
			{"Show Player Data Notifications", "工具"}, {"Kick Warned Players", "工具"},
			{"Ban Warned Players", "工具"}, {"Notify Warned Players", "工具"},
			{"Enable Temp-Ban System", "工具"}, {"Notify Warned Players", "工具"},
			{"Player History", "历史记录"}, {"Lobby History", "历史记录"}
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
			{"Select Role", "工具"}, {"Set Role", "工具"}, {"Set Fake Role", "工具"}, {"Automatically Set Fake Role", "工具"},
			{"无限紧急会议", "身份"}, {"梯子/滑索无冷却", "身份"},
			{"通风管无冷却", "身份"}, {"无限通风管时间", "身份"},
			{"生命体征仪无冷却", "身份"}, {"无限电池", "身份"},
			{"追踪无冷却", "身份"}, {"无限追踪", "身份"},
			{"审问无冷却", "身份"}, {"无需任务要求", "身份"},
			{"保护无冷却", "身份"}, {"刷新无冷却", "身份"}, {"击杀无冷却", "身份"},
			{"击杀其他内鬼", "身份"}, {"Kill Reach", "身份"},
			{"Do Tasks as Impostor", "身份"}, {"禁用变形动画", "身份"}, {"Infinite Shapeshift Duration", "身份"},
			{"Cycler", "随机功能"}, {"Cycle in Meeting", "随机功能"},
			{"Cycle Between Players", "随机功能"}, {"Cycle for Everyone", "随机功能"},
			{"Confuser (Randomize Appearance at Will)", "随机功能"},
			{"Cosmetic Presets", "随机功能"}, {"No Disconnect Penalties", "反利用"},
			{"Resist Targeted Sabotages (Non-Host)", "反利用"}, {"Resist Unauthorized Teleports", "反利用"},
			{"Resist Unauthorized Ziplines", "反利用"}, {"Resist Attempt to Ban", "反利用"},
			{"Ignore Unauthorized Despawns", "反利用"}, {"Resist Votekicks Against Self", "反利用"},
			{"Prevent Attempt to Crash Lobby", "反利用"}, {"Prevent Vent TP Exploit Against Anyone", "反利用"},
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
			{"Give Kill Immunity", "玩家"}, {"Remove Kill Immunity", "玩家"},
			{"Warn", "玩家"},
			{"Send Blank Chat As", "整蛊"}, {"Force Meeting By", "整蛊"},
			{"Self-Report", "整蛊"}, {"Copy Outfit", "整蛊"},
			{"Cosmetics Stealer", "整蛊"}, {"Cosmetics Resetter", "整蛊"},
			{"Murder Loop", "整蛊"}, {"Shapeshift Player To", "整蛊"},
			{"Unshift Player", "整蛊"}, {"Turn Player Into", "整蛊"},
			{"Reset Player", "整蛊"}, {"Shift Everyone To", "整蛊"},
			{"Unshift Everyone", "整蛊"}, {"Turn Everyone Into", "整蛊"},
			{"Reset Everyone", "整蛊"}, {"Vote Off", "整蛊"},
			{"Teleport To", "整蛊"}, {"Attach To", "整蛊"},
			{"Turn into Ghost", "整蛊"}, {"Set Role", "整蛊"},
			{"Clear Task List", "整蛊"}, {"Spam Task List", "整蛊"},
			{"Force Color", "整蛊"}, {"Randomize Color", "整蛊"}, {"Cycle Color", "整蛊"},
			{"Whisper To", "整蛊"}, {"Cycle Color", "整蛊"},
			{"Steal Data", "信息"}, {"Copy PUID", "信息"},
			{"Copy Friend Code", "信息"}, {"Report Player", "信息"},
			{"临时封禁", "信息"}, {"身份", "信息"},
		}},
		{"任务", {
			{"Drain Hide Timer", ""}, {"Complete All Tasks", ""},
			{"Clear Everyone's Task List", ""}, {"Spam Everyone's Task List", ""},
			{"Bypass Visual Tasks Being Off", ""}, {"Play Medbay Scan Animation", ""},
			{"Play Shields Animation", ""}, {"Play Trash Animation", ""},
			{"Play Weapons Animation", ""}, {"Fake Cameras In Use", ""},
			{"任务强制管理", ""}, {"禁用任务", ""}
		}},
		{"破坏", {
			{"禁用破坏", ""}, {"Auto Repair Sabotages", ""}, {"Repair Sabotage", ""}, {"Sabotage All", ""},
			{"Random Sabotage", ""}, {"Sabotage Lights", ""}, {"Sabotage Reactor", ""}, {"Sabotage Seismic Stabilizers", ""},
			{"Sabotage Crash Course", ""}, {"Sabotage Oxygen", ""}, {"Activate Mushroom Mixup", ""},
			{"Sabotage Comms", ""}, {"Disable Lights", ""}, {"Disable Lights [Auto Moving Switches]", ""},
			{"Disable Fix Comms", ""}, {"Spam Sabotage Reactor", ""}, {"Spam Sabotage Oxygen", ""}, {"Infinite Mushroom Mixup", ""}
		}},
		{"舱门", {
			{"关闭所有舱门", ""}, {"关闭房间舱门", ""}, {"锁定所有舱门", ""}, {"解除所有舱门锁定", ""}, {"Auto Open Doors on Use", ""}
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
			{"Spawn Lobby", "生成/移除"}, {"Despawn Lobby", "生成/移除"},
			{"Spawn Map", "生成/移除"}, {"Despawn Map", "生成/移除"}, {"Despawn All of Map", "生成/移除"},
			{"Despawn All Lobbies", "生成/移除"}, {"Despawn All Maps", "生成/移除"},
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

		if (((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) &&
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
				if (State.DiddyPartyMode) ImGui::TextColored(DiddyCol, " [Diddy Party Mode]");
				else ImGui::TextColored(DiddyCol, IsChatCensored() || IsStreamerMode() ? " [F***son Mode]" : " [Fuckson Mode]");
			}*/
			ImGui::SameLine(ImGui::GetWindowWidth() - 19 * State.dpiScale);
			if (ImGui::Button("-")) State.ShowMenu = false; //minimize button
			//ImGui::BeginTabBar("AmongUs#TopBar", ImGuiTabBarFlags_NoTabListScrollingButtons);
			ImGui::BeginChild("###SickoMenu", ImVec2(90 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
			// Search field
			ImGui::SetNextItemWidth(70 * State.dpiScale); // Adjust the width of the input box
			if (InputStringWithHint("##Search", "Search...", &State.searchQuery)/* && State.AprilFoolsMode*/) {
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
			if (((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) && ImGui::Selectable("任务", openTasks)) {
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
				if (/*!State.AprilFoolsMode && */ColoredButton(PanicCol, "Disable Menu")) {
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
					ImGui::TextColored(PanicCol, ("Press " + (std::string)KeyBinds::ToString(State.KeyBinds.Toggle_Sicko)).c_str());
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
				if ((IsInGame() && GetPlayerData(*Game::pLocalPlayer)->fields.Tasks != NULL) || (IsInLobby() && IsHost())) TasksTab::Render();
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
