#include "pch-il2cpp.h"
#include "esp_tab.h"
#include "game.h"
#include "state.hpp"
#include "utility.h"
#include "gui-helpers.hpp"

namespace EspTab {

	void Render() {
		bool changed = false;
		ImGui::SameLine(100 * State.dpiScale);
		ImGui::BeginChild("###ESP", ImVec2(500 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
		changed |= ToggleButton("显示透视", &State.ShowEsp);

		changed |= ToggleButton("显示玩家", &State.ShowEsp_Players);
		changed |= ToggleButton("显示幽灵", &State.ShowEsp_Ghosts);
		changed |= ToggleButton("显示尸体", &State.ShowEsp_DeadBodies);

		ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

		changed |= ToggleButton("显示追踪线和文字阴影", &State.ShowEsp_LineTextShadows);

		ImGui::SetNextItemWidth(100.f * State.dpiScale);
		if (ImGui::InputFloat("追踪线粗细", &State.ShowEsp_LineThickness))
			State.ShowEsp_LineThickness = std::clamp(State.ShowEsp_LineThickness, 1.f, 5.f);

		ImGui::SetNextItemWidth(100.f * State.dpiScale);
		if (ImGui::InputFloat("文字大小", &State.ShowEsp_TextSize))
			State.ShowEsp_TextSize = std::clamp(State.ShowEsp_TextSize, 1.f, 1.5f);

		ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

		changed |= ToggleButton("会议期间隐藏", &State.HideEsp_During_Meetings);

		changed |= ToggleButton("显示方框", &State.ShowEsp_Box);
		changed |= ToggleButton("显示追踪线", &State.ShowEsp_Tracers);
		changed |= ToggleButton("显示距离", &State.ShowEsp_Distance);
		//better esp (from noobuild) coming v3.1
		changed |= ToggleButton("使用身份颜色替代玩家颜色", &State.ShowEsp_RoleBased);

		changed |= ToggleButton("显示船员", &State.ShowEsp_Crew);
		ImGui::SameLine();
		changed |= ToggleButton("显示内鬼", &State.ShowEsp_Imp);

		ImGui::EndChild();
		if (changed) {
			State.Save();
		}
	}
}