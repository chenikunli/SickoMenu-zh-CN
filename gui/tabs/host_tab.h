#pragma once
#include <vector>
#include "utility.h"

namespace HostTab {
	const std::vector<const char*> MAP_NAMES = { "The Skeld（飞船）", "Mira HQ（米拉总部）", "Polus（极地）", "ehT dlekS", "The Airship（飞艇）", "The Fungle（蘑菇岛）"};
	//const std::vector<const char*> IMPOSTOR_COUNTS = { "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99", "100", "101", "102", "103", "104", "105", "106", "107", "108", "109", "110", "111", "112", "113", "114", "115", "116", "117", "118", "119", "120", "121", "122", "123", "124", "125", "126", "127", "128", "129", "130", "131", "132", "133", "134", "135", "136", "137", "138", "139", "140", "141", "142", "143", "144", "145", "146", "147", "148", "149", "150", "151", "152", "153", "154", "155", "156", "157", "158", "159", "160", "161", "162", "163", "164", "165", "166", "167", "168", "169", "170", "171", "172", "173", "174", "175", "176", "177", "178", "179", "180", "181", "182", "183", "184", "185", "186", "187", "188", "189", "190", "191", "192", "193", "194", "195", "196", "197", "198", "199", "200", "201", "202", "203", "204", "205", "206", "207", "208", "209", "210", "211", "212", "213", "214", "215", "216", "217", "218", "219", "220", "221", "222", "223", "224", "225", "226", "227", "228", "229", "230", "231", "232", "233", "234", "235", "236", "237", "238", "239", "240", "241", "242", "243", "244", "245", "246", "247", "248", "249", "250", "251", "252", "253", "254", "255" };
	//set it to the maximum player count if you ever want to play a 100 player mod or something like that
	const std::vector<const char*> ROLE_NAMES = { "随机", "船员", "科学家", "工程师", "报信者", "追踪者", "侦探", "法官", "内鬼", "变形者", "幻影", "毒蛇" };
	//const std::vector<const char*> ROLE_NAMES_NORANDOM = { "随机", "船员", "科学家", "工程师", "报信者", "追踪者", "侦探", "内鬼", "变形者", "幻影", "毒蛇" };
	const std::vector<const char*> GAMEENDREASONS = { "船员（投票）", "船员（任务）", "内鬼（投票）", "内鬼（击杀）", "内鬼（破坏）", "D/C (Impostors)", "D/C (Crewmates)", "Hiders (Timer)", "Seekers (Kill)" };
	const std::vector<const char*> NORMALGAMEENDREASONS = { "船员（投票）", "船员（任务）", "内鬼（投票）", "内鬼（击杀）", "内鬼（破坏）", "D/C (Imp)", "D/C (Crew)" };
	const std::vector<const char*> HNSGAMEENDREASONS = { "Seekers (Kill)", "Hiders (Timer)", "D/C (Crew)", "D/C (Imp)"  };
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
	const ColorMapping MAP_NAMES_COLOR[] = {
		{"The Skeld（飞船）",		ImColor::ImColor(0xFF99A800)}, // 0xAABBGGRR
		{"Mira HQ（米拉总部）",			ImColor::ImColor(0xFFFEDAF3)},
		{"Polus（极地）",			ImColor::ImColor(0xFFFE47F5)},
		{"ehT dlekS",		ImColor::ImColor(0xFF99A800)},
		{"The Airship（飞艇）",		ImColor::ImColor(0xFF0B64FF)},
		{"The Fungle（蘑菇岛）",		ImColor::ImColor(0xFF08FD8E)},
	};
	void Render();
	const ptrdiff_t GetRoleCount(RoleType role, bool excludeSelf = false);
	void OpenSubGroup(const std::string& name);
}