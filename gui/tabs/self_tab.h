#pragma once

namespace SelfTab {
	const std::vector<const char*> TPOPTIONS = { "无", "雷达", "Anywhere" };
	const std::vector<const char*> FAKEROLES = { "船员", "内鬼", "科学家", "工程师", "守护天使", "变形者", "船员幽灵", "内鬼幽灵", "报信者", "幻影", "追踪者", "侦探", "毒蛇", "法官", "网红" };
	const std::vector<const char*> NAMEGENERATION = { "Word Combo", "Random String", "Cycler Names" };
	const std::vector<const char*> BODYTYPES = { "普通", "Horse", "长" };
	const std::vector<const char*> FONTS = { "Barlow-Italic", "Barlow-Medium", "Barlow-Bold", "Barlow-SemiBold", "Barlow-SemiBold (Masked)", "Barlow-ExtraBold", "Barlow-BoldItalic", "Barlow-BoldItalic (Masked)", "Barlow-Black", "Barlow-Light", "Barlow-Regular", "Barlow-Regular (Masked)", "Barlow-Regular (Outline)", "Brook", "LiberationSans", "NotoSans", "VCR", "CONSOLA", "digital-7", "OCRAEXT", "DIN_Pro_Bold_700" };
	//const std::vector<const char*> MATERIALS = { "Barlow-Italic Outline", "Barlow-BoldItalic Outline", "Barlow-SemiBold Outline" };
	void Render();
	void OpenSubGroup(const std::string& name);
}
