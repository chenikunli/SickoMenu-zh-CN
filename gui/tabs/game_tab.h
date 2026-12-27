#pragma once
#include <vector>
#include "state.hpp"
#include "utility.h"

namespace GameTab {
	const std::vector<const char*> KILL_DISTANCE = { "短", "中", "长", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20" };
	const std::vector<const char*> TASKBARUPDATES = { "始终", "会议", "从不", "3", "4", "5", "6" };
	const std::vector<const char*> SMAC_PUNISHMENTS = { "不执行任何操作", "警告自己"/*, "在聊天中警告所有人", State.SafeMode ? "尝试封禁" : "尝试踢出"*/};
	const std::vector<const char*> SMAC_HOST_PUNISHMENTS = { "不执行任何操作", "警告自己"/*, "在聊天中警告所有人"*/, "踢出", "封禁"};
	const std::vector<const char*> SHIPVENTS = { "管理员", "走廊", "餐厅", "电气室", "上引擎室", "监控室", "医疗室", "武器库", "下反应堆", "下引擎室", "护盾室", "上反应堆", "Upper Navigation", "Lower Navigation" };
	const std::vector<const char*> HQVENTS = { "Balcony", "餐厅", "反应堆", "Laboratory", "Office", "管理员", "Greenhouse", "医疗室", "Decontamination", "Locker Room", "Launchpad" };
	const std::vector<const char*> PBVENTS = { "监控室", "电气室", "O2", "Communications", "Office", "管理员", "Laboratory", "Lava Pool", "Storage", "Right Seismic", "Left Seismic", "Outside Admin" };
	const std::vector<const char*> AIRSHIPVENTS = { "Vault", "Cockpit", "Viewing Deck", "Engine", "Kitchen", "Lower Main Hall", "Upper Main Hall", "Right Gap Room", "Left Gap Room", "Showers", "Records", "Cargo Bay" };
	const std::vector<const char*> FUNGLEVENTS = { "Communications", "Kitchen", "Lookout", "Outside Dorm", "Laboratory", "反应堆", "Jungle (Laboratory)", "Jungle (Greenhouse)", "Splash Zone", "餐厅" };
	const std::vector<std::string> PLATFORM_FILTERS = { "Epic Games (PC)", "Steam (PC)", "Mac", "Microsoft Store (PC)", "itch.io (PC)", "iOS/iPadOS (Mobile)", "Android (Mobile)", "Nintendo Switch (Console)", "Xbox (Console)", "Playstation (Console)", "Unknown" };
	const std::vector<const char*> COLORS = { "红色", "蓝色", "绿色", "粉色", "橙色", "黄色", "黑色", "白色", "紫色", "棕色", "青色", "黄绿色", "Maroon", "Rose", "Banana", "Gray", "Tan", "Coral" };
	const std::vector<const char*> HOSTCOLORS = { "红色", "蓝色", "绿色", "粉色", "橙色", "黄色", "黑色", "白色", "紫色", "棕色", "青色", "黄绿色", "Maroon", "Rose", "Banana", "Gray", "Tan", "Coral", "Fortegreen" };
	const ColorMapping COLOR_NAMES_COLOR[] = {
		{"红色",			    ImColor::ImColor(0xFF1111C6)}, // 0xAABBGGRR
		{"蓝色",			ImColor::ImColor(0xFFD22E13)},
		{"绿色",			ImColor::ImColor(0xFF2D8011)},
		{"粉色",			ImColor::ImColor(0xFFBB54EE)},
		{"橙色",			ImColor::ImColor(0xFF0D7DF0)},
		{"黄色",			ImColor::ImColor(0xFF57F6F6)},
		{"黑色",			ImColor::ImColor(0xFF4E473F)},
		{"白色",			ImColor::ImColor(0xFFF1E1D7)},
		{"紫色",			ImColor::ImColor(0xFFBC2F6B)},
		{"棕色",			ImColor::ImColor(0xFF1E4971)},
		{"青色",			ImColor::ImColor(0xFFDDFF38)},
		{"黄绿色",			ImColor::ImColor(0xFF39F050)},
		{"Maroon",			ImColor::ImColor(0xFF2E1D5F)},
		{"Rose",			ImColor::ImColor(0xFFD3C0EC)},
		{"Banana",			ImColor::ImColor(0xFFA8E7F0)},
		{"Gray",			ImColor::ImColor(0xFF938575)},
		{"Tan",			    ImColor::ImColor(0xFF778891)},
		{"Coral",			ImColor::ImColor(0xFF6464D7)},
		{"Fortegreen",      ImColor::ImColor(0xFF62A626)},
	};
	void Render();
	void OpenSubGroup(const std::string& name);
}
