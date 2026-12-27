#include "pch-il2cpp.h"
#include "game_tab.h"
#include "game.h"
#include "gui-helpers.hpp"
#include "utility.h"
#include "state.hpp"
#include "logger.h"
#include "toasts.hpp"

static std::string strToLower(std::string str) {
    std::string new_str = "";
    for (auto i : str) {
        new_str += char(std::tolower(i));
    }
    return new_str;
}

namespace GameTab {
    enum Groups {
        General,
        Chat,
        Anticheat,
        Utils,
        History,
        Options
    };

    static bool openGeneral = true;
    static bool openChat = false;
    static bool openAnticheat = false;
    static bool openUtils = false;
    static bool openHistory = false;
    static bool openOptions = false;

    void CloseOtherGroups(Groups group) {
        openGeneral = group == Groups::General;
        openChat = group == Groups::Chat;
        openAnticheat = group == Groups::Anticheat;
        openUtils = group == Groups::Utils;
        openHistory = group == Groups::History;
        openOptions = group == Groups::Options;
    }

    void OpenSubGroup(const std::string& name) {
        if (name == "常规") CloseOtherGroups(Groups::General);
        else if (name == "聊天") CloseOtherGroups(Groups::Chat);
        else if (name == "反作弊") CloseOtherGroups(Groups::Anticheat);
        else if (name == "工具") CloseOtherGroups(Groups::Utils);
        else if (name == "历史记录") CloseOtherGroups(Groups::History);
        else if (name == "选项" && (GameOptions().HasOptions() && (IsInGame() || IsInLobby()))) CloseOtherGroups(Groups::Options);
    }

    void Render() {
        ImGui::SameLine(100 * State.dpiScale);
        ImGui::BeginChild("###GameButtons", ImVec2(500 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
        if (TabGroup("常规", openGeneral)) {
            CloseOtherGroups(Groups::General);
        }
        ImGui::SameLine();
        if (TabGroup("聊天", openChat)) {
            CloseOtherGroups(Groups::Chat);
        }
        ImGui::SameLine();
        if (TabGroup("反作弊", openAnticheat)) {
            CloseOtherGroups(Groups::Anticheat);
        }
        ImGui::SameLine();
        if (TabGroup("工具", openUtils)) {
            CloseOtherGroups(Groups::Utils);
        }
        ImGui::SameLine();
        if (TabGroup("历史记录", openHistory)) {
            CloseOtherGroups(Groups::History);
        }

        if (GameOptions().HasOptions() && (IsInGame() || IsInLobby())) {
            ImGui::SameLine();
            if (TabGroup("选项", openOptions)) {
                CloseOtherGroups(Groups::Options);
            }
        }

        enum WarnViewType {
            WarnView_List = 0,
            WarnView_Manual,
            WarnView_COUNT
        };

        static int selectedWarnView = 0;
        const char* warnViewModes[WarnView_COUNT] = {
            "列表视图",
            "手动警告"
        };

        ImGui::BeginChild("###Game", ImVec2(500 * State.dpiScale, 0), true, ImGuiWindowFlags_NoBackground);
        if (openGeneral) {
            ImGui::Dummy(ImVec2(2, 2) * State.dpiScale);
            if (SteppedSliderFloat("玩家速度倍率", &State.PlayerSpeed, 0.f, 10.f, 0.05f, "%.2fx", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_NoInput)) {
                State.PrevPlayerSpeed = State.PlayerSpeed;
            }
            if (SteppedSliderFloat("击杀距离", &State.KillDistance, 0.f, 20.f, 0.1f, "%.1f m", ImGuiSliderFlags_Logarithmic | ImGuiSliderFlags_NoInput)) {
                State.PrevKillDistance = State.KillDistance;
            }
            /*if (GameOptions().GetGameMode() == GameModes__Enum::Normal) {
                if (CustomListBoxInt("任务进度条更新", &State.TaskBarUpdates, TASKBARUPDATES, 225 * State.dpiScale))
                    State.PrevTaskBarUpdates = State.TaskBarUpdates;
            }*/
            /*if (ToggleButton("技能无冷却", &State.NoAbilityCD)) {
                State.Save();
            }
            ImGui::SameLine();*/
            if (ToggleButton("速度倍率", &State.MultiplySpeed)) {
                State.Save();
            }
            ImGui::SameLine();
            if (ToggleButton("修改击杀距离", &State.ModifyKillDistance)) {
                State.Save();
            }

            ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);

            if (IsHost() || !State.SafeMode) {
                CustomListBoxIntColored(" ", &State.SelectedColorId, HOSTCOLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR));
            }
            else {
                if (State.SelectedColorId >= (int)COLORS.size()) State.SelectedColorId = 0;
                CustomListBoxIntColored(" ", &State.SelectedColorId, COLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR));
            }
            ImGui::SameLine();
            if (AnimatedButton("随机颜色"))
            {
                State.SelectedColorId = GetRandomColorId();
            }

            if (IsInGame() || IsInLobby()) {
                ImGui::SameLine();
                if (AnimatedButton("设置颜色"))
                {
                    if (IsHost() || !State.SafeMode) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcForceColor(*Game::pLocalPlayer, State.SelectedColorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcForceColor(*Game::pLocalPlayer, State.SelectedColorId));
                    }
                    else if (IsColorAvailable(State.SelectedColorId)) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcSetColor(State.SelectedColorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcSetColor(State.SelectedColorId));
                    }
                }
            }
            ImGui::SameLine();
            if (ToggleButton("狙击颜色", &State.SnipeColor)) {
                State.Save();
            }

            if (ToggleButton("控制台", &State.ShowConsole)) {
                State.Save();
            }
            ImGui::SameLine();
            if (ToggleButton("将控制台事件显示为通知", &State.ShowConsoleEventsAsToasts)) {
                State.Save();
            }

            /*if (ToggleButton("自动加入", &State.AutoJoinLobby))
                State.Save();
            ImGui::SameLine();
            if (InputString("房间代码", &State.AutoJoinLobbyCode))
                State.Save();

            if (AnimatedButton("加入房间")) {
                AmongUsClient_CoJoinOnlineGameFromCode(*Game::pAmongUsClient,
                    GameCode_GameNameToInt(convert_to_string(State.AutoJoinLobbyCode), NULL),
                    NULL);
            }*/


            if ((IsInGame() || IsInLobby()) && AnimatedButton("重置外观"))
            {
                ControlAppearance(false);
            }


            if (IsInGame() && (IsHost() || !State.SafeMode) && AnimatedButton("击杀所有人")) {
                for (auto player : GetAllPlayerControl()) {
                    if (IsInGame() && (IsHost() || !State.SafeMode)) {
                        if (IsInGame())
                            State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                    }
                    else {
                        if (IsInGame())
                            State.rpcQueue.push(new FakeMurderPlayer(*Game::pLocalPlayer, player));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new FakeMurderPlayer(*Game::pLocalPlayer, player));
                    }
                }
            }
            if (IsInLobby() && !State.SafeMode) ImGui::SameLine();
            if (IsInLobby() && !State.SafeMode && AnimatedButton("允许所有人穿墙")) {
                for (auto p : GetAllPlayerControl()) {
                    if (p != *Game::pLocalPlayer) State.lobbyRpcQueue.push(new RpcMurderLoop(*Game::pLocalPlayer, p, 1, true));
                }
                State.NoClip = true;
                Toasts::AddToast("允许玩家穿墙", std::format("Allowed {} players to NoClip!", GetAllPlayerControl().size()),
                    ImVec4(0.f, 1.f, 1.f, 1.f));
            }
            /*if (IsHost() && (IsInGame() || IsInLobby()) && AnimatedButton("生成假人")) {
                auto outfit = GetPlayerOutfit(GetPlayerData(*Game::pLocalPlayer));
                if (IsInGame()) State.rpcQueue.push(new RpcSpawnDummy(outfit->fields.ColorId, convert_from_string(outfit->fields.PlayerName)));
                if (IsInLobby()) State.lobbyRpcQueue.push(new RpcSpawnDummy(outfit->fields.ColorId, convert_from_string(outfit->fields.PlayerName)));
            }*/
            if ((IsInGame() || IsInLobby()) && ((IsHost() && IsInGame()) || !State.SafeMode)) {
                ImGui::SameLine();
                if (AnimatedButton(IsHost() ? "保护所有人" : "视觉保护所有人")) {
                    for (auto player : GetAllPlayerControl()) {
                        uint8_t colorId = GetPlayerOutfit(GetPlayerData(player))->fields.ColorId;
                        if (IsInGame())
                            State.rpcQueue.push(new RpcProtectPlayer(*Game::pLocalPlayer, PlayerSelection(player), colorId));
                        else if (IsInLobby())
                            State.lobbyRpcQueue.push(new RpcProtectPlayer(*Game::pLocalPlayer, PlayerSelection(player), colorId));
                    }
                }
            }

            if (IsInGame() && ToggleButton("禁用通风管", &State.DisableVents)) {
                State.Save();
            }
            if (IsInGame()) {
                ImGui::SameLine();
                if (ToggleButton("进入通风管时暂停封锁", &State.PauseVentBlockingWhileVenting)) {
                    State.Save();
                }
            }
            if (IsInGame() && (IsHost() || !State.SafeMode) && ToggleButton("刷屏举报", &State.SpamReport)) {
                State.Save();
            }

            if (IsInGame()/* && (IsHost() || !State.SafeMode)*/) {
                std::vector<const char*> allVents;
                switch (State.mapType) {
                case Settings::MapType::Ship:
                    allVents = SHIPVENTS;
                    break;
                case Settings::MapType::Hq:
                    allVents = HQVENTS;
                    break;
                case Settings::MapType::Pb:
                    allVents = PBVENTS;
                    break;
                case Settings::MapType::Airship:
                    allVents = AIRSHIPVENTS;
                    break;
                case Settings::MapType::Fungle:
                    allVents = FUNGLEVENTS;
                    break;
                }
                State.SelectedVentId = std::clamp(State.SelectedVentId, 0, (int)allVents.size() - 1);

                ImGui::SetNextItemWidth(100 * State.dpiScale);
                CustomListBoxInt("通风管", &State.SelectedVentId, allVents);
                
                if (AnimatedButton("将所有人传送至通风管")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (State.IgnoreVentTpSelf && p == *Game::pLocalPlayer) continue;
                        if (IsHost() || !State.SafeMode)
                            State.rpcQueue.push(new RpcBootFromVent(p, (State.mapType == Settings::MapType::Hq) ? State.SelectedVentId + 1 : State.SelectedVentId)); //MiraHQ vents start from 1 instead of 0
                        else
                            State.rpcQueue.push(new RpcBootFromVentNonHost(p, (State.mapType == Settings::MapType::Hq) ? State.SelectedVentId + 1 : State.SelectedVentId)); //MiraHQ vents start from 1 instead of 0
                    }
                }
                ImGui::SameLine();
                if (AnimatedButton("将所有人传送至随机通风管")) {
                    bool isHq = State.mapType == Settings::MapType::Hq;
                    for (auto p : GetAllPlayerControl()) {
                        if (State.IgnoreVentTpSelf && p == *Game::pLocalPlayer) continue;
                        int randomVentId = randi((int)isHq, (int)allVents.size() - (int)(!isHq));

                        if (IsHost() || !State.SafeMode)
                            State.rpcQueue.push(new RpcBootFromVent(p, randomVentId));
                        else
                            State.rpcQueue.push(new RpcBootFromVentNonHost(p, randomVentId));
                    }
                }

                if (ToggleButton("持续将所有人传送至通风管", &State.SpamVentTpEveryone)) {
                    if (State.SpamVentTpEveryone) State.SpamVentTpEveryoneRandom = false;
                }
                ImGui::SameLine();
                if (ToggleButton("持续将所有人传送至随机通风管", &State.SpamVentTpEveryoneRandom)) {
                    if (State.SpamVentTpEveryoneRandom) State.SpamVentTpEveryone = false;
                }

                if (ToggleButton("传送通风管时忽略自己", &State.IgnoreVentTpSelf)) State.Save();

                if (IsInMultiplayerGame() && AnimatedButton("尝试封禁所有人")) {
                    State.rpcQueue.push(new AttemptToBan(NULL));
                }

                if (State.mapType == Settings::MapType::Fungle && !State.SafeMode) {
                    if (AnimatedButton("让所有人乘坐滑索（从下到上）")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (State.IgnoreZiplineSelf && p == *Game::pLocalPlayer) continue;
                            State.rpcQueue.push(new RpcClimbZipline(p, false));
                        }
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("让所有人乘坐滑索（从上到下）")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (State.IgnoreZiplineSelf && p == *Game::pLocalPlayer) continue;
                            State.rpcQueue.push(new RpcClimbZipline(p, true));
                        }
                    }

                    ToggleButton("让所有人反复乘坐滑索", &State.SpamZiplineEveryone);
                    ImGui::SameLine();
                    if (ToggleButton("滑索操作时忽略自己", &State.IgnoreZiplineSelf)) State.Save();
                }
            }

            if (ToggleButton("给予所有人击杀免疫", &State.KillImmunityForEveryone)) {
                if (IsInGame() || IsInLobby()) {
                    int killImmuneCount = 0;

                    for (auto p : GetAllPlayerControl()) {
                        bool isKillImmune = (p == *Game::pLocalPlayer && State.KillImmunity) ||
                            std::find(State.KillImmunePlayers.begin(), State.KillImmunePlayers.end(), p->fields.PlayerId) != State.KillImmunePlayers.end();

                        if (isKillImmune) continue;

                        SendKillImmuneToggle(State.KillImmunityForEveryone, p);
                        killImmuneCount++;
                    }

                    if (killImmuneCount != 0) {
                        Toasts::AddToast("击杀免疫", std::format("{} kill immunity {} {}!",
                            State.KillImmunityForEveryone ? "Gave" : "Removed",
                            State.KillImmunityForEveryone ? "to" : "for",
                            std::format("{} players", killImmuneCount)),
                            State.KillImmunityForEveryone ? ImVec4(0.f, 1.f, 0.f, 1.f) : ImVec4(1.f, 0.f, 0.f, 1.f));
                    }
                }
                else State.KillImmunityForEveryone = false;
            }

            if ((IsInGame() || (IsInLobby() && State.KillInLobbies)) && (IsHost() || !State.SafeMode)) {
                if (AnimatedButton("击杀所有船员")) {
                    for (auto player : GetAllPlayerControl()) {
                        if (!PlayerIsImpostor(GetPlayerData(player))) {
                            if (IsInGame())
                                State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                            else if (IsInLobby())
                                State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player));
                        }
                    }
                }
                ImGui::SameLine();
                if (AnimatedButton("击杀所有内鬼")) {
                    for (auto player : GetAllPlayerControl()) {
                        if (PlayerIsImpostor(GetPlayerData(player))) {
                            if (IsInGame())
                                State.rpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player,
                                    player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            else if (IsInLobby())
                                State.lobbyRpcQueue.push(new RpcMurderPlayer(*Game::pLocalPlayer, player,
                                    player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                        }
                    }
                }
                if (!State.SafeMode) {
                    ImGui::SameLine();
                    if (AnimatedButton("让所有船员自杀")) {
                        for (auto player : GetAllPlayerControl()) {
                            if (!PlayerIsImpostor(GetPlayerData(player))) {
                                if (IsInGame())
                                    State.rpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                                else if (IsInLobby())
                                    State.lobbyRpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            }
                        }
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("让所有内鬼自杀")) {
                        for (auto player : GetAllPlayerControl()) {
                            if (PlayerIsImpostor(GetPlayerData(player))) {
                                if (IsInGame())
                                    State.rpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                                else if (IsInLobby())
                                    State.lobbyRpcQueue.push(new RpcMurderPlayer(player, player,
                                        player->fields.protectedByGuardianId < 0 || State.BypassAngelProt));
                            }
                        }
                    }
                }
            }

            if (IsInGame() || IsInLobby()) {
                bool visuals = GameOptions().GetBool(BoolOptionNames__Enum::VisualTasks);
                if (!State.SafeMode && visuals && AnimatedButton("扫描所有人")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (IsInGame()) State.rpcQueue.push(new RpcForceScanner(p, true));
                        else State.lobbyRpcQueue.push(new RpcForceScanner(p, true));
                    }
                }
                if (!State.SafeMode && visuals) ImGui::SameLine();
                if (!State.SafeMode && visuals && AnimatedButton("停止扫描所有人")) {
                    for (auto p : GetAllPlayerControl()) {
                        if (IsInGame()) State.rpcQueue.push(new RpcForceScanner(p, false));
                        else State.lobbyRpcQueue.push(new RpcForceScanner(p, false));
                    }
                }
                if (IsInGame() && !State.InMeeting && !State.SafeMode && visuals) ImGui::SameLine();
                if (IsInGame() && !State.InMeeting && AnimatedButton("将所有人踢出通风管")) {
                    State.rpcQueue.push(new RpcBootAllVents());
                }
                if ((IsHost() || !State.SafeMode) && State.InMeeting) ImGui::SameLine();
                if ((IsHost() || !State.SafeMode) && State.InMeeting && AnimatedButton("结束会议")) {
                    State.rpcQueue.push(new RpcEndMeeting());
                    State.InMeeting = false;
                }

                if (!State.SafeMode && !IsHost()) {
                    if (AnimatedButton("为所有人设置名称")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (IsInGame()) State.rpcQueue.push(new RpcForceName(p, std::format("{}<size=0><{}></size>", State.hostUserName, p->fields.PlayerId)));
                            if (IsInLobby()) State.lobbyRpcQueue.push(new RpcForceName(p, std::format("{}<size=0><{}></size>", State.hostUserName, p->fields.PlayerId)));
                        }
                    }
                    ImGui::SameLine();
                    if (ToggleButton("强制设置所有人的名称", &State.ForceNameForEveryone)) {
                        State.Save();
                    }

                    InputString("用户名", &State.hostUserName);

                    if (AnimatedButton("为所有人设置颜色")) {
                        for (auto p : GetAllPlayerControl()) {
                            if (IsInGame()) State.rpcQueue.push(new RpcForceColor(p, State.HostSelectedColorId));
                            if (IsInLobby()) State.lobbyRpcQueue.push(new RpcForceColor(p, State.HostSelectedColorId));
                        }
                    }
                    ImGui::SameLine();
                    if (ToggleButton("强制设置所有人的颜色", &State.ForceColorForEveryone)) {
                        State.Save();
                    }

                    if (CustomListBoxIntColored(" ­", &State.HostSelectedColorId, HOSTCOLORS, 85.0f * State.dpiScale, ImVec4(0.f, 0.f, 0.f, 0.f), 0, "", COLOR_NAMES_COLOR, IM_ARRAYSIZE(COLOR_NAMES_COLOR))) State.Save();
                }
            }
        }

        if (openChat) {
            bool msgAllowed = IsChatValid(State.chatMessage);

            if (!msgAllowed) ImGui::PushStyleColor(ImGuiCol_FrameBg, ImVec4(0.5f, 0.f, 0.f, State.MenuThemeColor.w));
            InputStringMultiline("\n\n\n\n\nChat Message", &State.chatMessage);
            if (!msgAllowed) ImGui::PopStyleColor();

            if (!State.chatMessage.empty()) {
                if ((IsInGame() || IsInLobby()) && State.ChatCooldown >= 3.f && IsChatValid(State.chatMessage)) {
                    ImGui::SameLine();
                    if (AnimatedButton("发送"))
                    {
                        auto player = (!State.SafeMode && State.playerToChatAs.has_value()) ?
                            State.playerToChatAs.validate().get_PlayerControl() : *Game::pLocalPlayer;
                        if (IsInGame()) State.rpcQueue.push(new RpcSendChat(player, State.chatMessage));
                        else if (IsInLobby()) State.lobbyRpcQueue.push(new RpcSendChat(player, State.chatMessage));
                        State.MessageSent = true;
                    }
                }
                if ((IsInGame() || IsInLobby()) && State.ReadAndSendSickoChat) ImGui::SameLine();
                if (State.ReadAndSendSickoChat && (IsInGame() || IsInLobby()) && AnimatedButton("发送 SickoChat"))
                {
                    auto player = (!State.SafeMode && State.playerToChatAs.has_value()) ?
                        State.playerToChatAs.validate().get_PlayerControl() : *Game::pLocalPlayer;
                    if (IsInGame()) {
                        State.rpcQueue.push(new RpcForceSickoChat(PlayerSelection(player), State.chatMessage));
                    }
                    else if (IsInLobby()) {
                        State.lobbyRpcQueue.push(new RpcForceSickoChat(PlayerSelection(player), State.chatMessage));
                    }
                }
            }

            if (ToggleButton("刷屏", &State.ChatSpam))
            {
                if (State.BrainrotEveryone) State.BrainrotEveryone = false;
                if (State.RizzUpEveryone) State.RizzUpEveryone = false;
                State.Save();
            }
            if (((IsHost() && IsInGame()) || !State.SafeMode) && State.ChatSpamMode) ImGui::SameLine();
            if ((IsHost() || !State.SafeMode) && State.ChatSpamMode && ToggleButton("所有人刷屏", &State.ChatSpamEveryone))
            {
                State.Save();
            }
            if ((IsHost() && IsInGame()) || !State.SafeMode) {
                if (CustomListBoxInt("聊天刷屏模式", &State.ChatSpamMode,
                    { State.SafeMode ? "附带消息（仅限自己刷屏）" : "附带消息", "空白聊天", State.SafeMode ? "自己的消息 + 空白聊天" : "消息 + 空白聊天" })) State.Save();
            }

            if (!(IsHost() || !State.SafeMode) && State.chatMessage.size() > 120) {
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "该消息会被反作弊检测到。");
            }

            ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);
            if (ImGui::CollapsingHeader("聊天预设", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Dummy(ImVec2(0, 2) * State.dpiScale);
                static std::string newChatPresetName = "MyPreset";
                static int lastRenameIndex = -1;
                auto chatPresetNameTaken = [](const std::string& name, int excludeIndex) {
                    for (size_t i = 0; i < State.ChatPresets.size(); i++) {
                        if ((int)i == excludeIndex) continue;
                        if (State.ChatPresets[i].Name == name) return true;
                    }
                    return false;
                    };

                if (!State.ChatPresets.empty()) {
                    std::vector<const char*> presetNames;
                    for (auto& p : State.ChatPresets) presetNames.push_back(p.Name.c_str());
                    State.SelectedChatPreset = std::clamp(State.SelectedChatPreset, 0, (int)State.ChatPresets.size() - 1);
                    CustomListBoxInt("预设", &State.SelectedChatPreset, presetNames, 200.0f * State.dpiScale, ImVec4(0, 0, 0, 0), 0);
                    auto& selected = State.ChatPresets[State.SelectedChatPreset];

                    if (lastRenameIndex != State.SelectedChatPreset) {
                        newChatPresetName = selected.Name;
                        lastRenameIndex = State.SelectedChatPreset;
                    }

                    ImGui::SameLine();
                    if (AnimatedButton("Apply##chatpreset")) {
                        State.chatMessage = selected.Messages.empty() ? "" : selected.Messages[0];
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("Update##chatpreset")) {
                        selected.Messages = { State.chatMessage };
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("Delete##chatpreset")) {
                        State.ChatPresets.erase(State.ChatPresets.begin() + State.SelectedChatPreset);
                        if (!State.ChatPresets.empty())
                            State.SelectedChatPreset = std::clamp(State.SelectedChatPreset, 0, (int)State.ChatPresets.size() - 1);
                        lastRenameIndex = -1;
                        State.Save();
                    }
                }
                else {
                    ImGui::TextDisabled("没有已保存的预设。");
                }

                ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);

                ImGui::SetNextItemWidth(160 * State.dpiScale);
                InputString("##PresetNameInput", &newChatPresetName);
                ImGui::SameLine();
                ImGui::TextUnformatted("预设名称");
                if (ImGui::IsItemHovered())
                    ImGui::SetTooltip("预设名称不能包含空格，否则无法通过 /cmd（例如 /rules）调用。");
                ImGui::SameLine();
                if (AnimatedButton("保存当前##chatpreset")) {
                    std::string sanitizedName = newChatPresetName;
                    sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                    if (sanitizedName.empty()) sanitizedName = "预设";
                    if (chatPresetNameTaken(sanitizedName, -1)) {
                        ImGui::OpenPopup("ChatPresetNameTaken");
                    }
                    else {
                        Settings::ChatPreset p;
                        p.Name = sanitizedName;
                        p.Messages = { State.chatMessage };
                        State.ChatPresets.push_back(p);
                        State.SelectedChatPreset = (int)State.ChatPresets.size() - 1;
                        lastRenameIndex = State.SelectedChatPreset;
                        State.Save();
                    }
                }
                if (ImGui::BeginPopup("ChatPresetNameTaken")) {
                    ImGui::Text("已存在同名预设。");
                    ImGui::EndPopup();
                }
                if (!State.ChatPresets.empty()) {
                    ImGui::SameLine();
                    if (AnimatedButton("Rename##chatpreset")) {
                        std::string sanitizedName = newChatPresetName;
                        sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                        if (!sanitizedName.empty()) {
                            if (chatPresetNameTaken(sanitizedName, State.SelectedChatPreset)) {
                                ImGui::OpenPopup("ChatPresetNameTaken");
                            }
                            else {
                                State.ChatPresets[State.SelectedChatPreset].Name = sanitizedName;
                                State.Save();
                            }
                        }
                    }
                }

                ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);

                // Only single message presets can be included, to prevent the already combined presets from piling up.
                std::vector<int> combinableIndices;
                for (int i = 0; i < (int)State.ChatPresets.size(); i++) {
                    if (State.ChatPresets[i].Messages.size() <= 1) combinableIndices.push_back(i);
                }

                if (combinableIndices.size() >= 2 && ImGui::CollapsingHeader("合并预设")) {
                    ImGui::Dummy(ImVec2(0, 2)* State.dpiScale);
                    static std::vector<std::pair<const char*, bool>> combineList;
                    static std::vector<std::string> combineNamesCache;
                    static size_t lastCombinableCount = 0;
                    static std::vector<bool> prevCombineChecked;
                    static std::vector<int> combineSelectionOrder; // saves into combineList in the order the user checked them
                    if (combineList.size() != combinableIndices.size()) {
                        combineNamesCache.clear();
                        for (int idx : combinableIndices) combineNamesCache.push_back(State.ChatPresets[idx].Name);
                        combineList.clear();
                        for (auto& n : combineNamesCache) combineList.push_back({ n.c_str(), false });
                        lastCombinableCount = combinableIndices.size();
                        prevCombineChecked.assign(combineList.size(), false);
                        combineSelectionOrder.clear();
                    }

                    CustomListBoxIntMultiple("要合并的预设", &combineList, 220.0f * State.dpiScale);

                    if (prevCombineChecked.size() != combineList.size())
                        prevCombineChecked.assign(combineList.size(), false);
                    for (size_t i = 0; i < combineList.size(); i++) {
                        bool nowChecked = combineList[i].second;
                        bool wasChecked = prevCombineChecked[i];
                        if (nowChecked && !wasChecked) {
                            combineSelectionOrder.push_back((int)i);
                        }
                        else if (!nowChecked && wasChecked) {
                            combineSelectionOrder.erase(std::remove(combineSelectionOrder.begin(), combineSelectionOrder.end(), (int)i), combineSelectionOrder.end());
                        }
                        prevCombineChecked[i] = nowChecked;
                    }

                    ImGui::Dummy(ImVec2(0, 4) * State.dpiScale);
                    static std::string combinedPresetName = "CombinedPreset";
                    ImGui::SetNextItemWidth(160 * State.dpiScale);
                    InputString("合并后的预设名称", &combinedPresetName);
                    ImGui::SameLine();
                    if (AnimatedButton("合并为新预设") && combineSelectionOrder.size() >= 2) {
                        std::string sanitizedName = combinedPresetName;
                        sanitizedName.erase(std::remove(sanitizedName.begin(), sanitizedName.end(), ' '), sanitizedName.end());
                        if (sanitizedName.empty()) sanitizedName = "CombinedPreset";
                        if (chatPresetNameTaken(sanitizedName, -1)) {
                            ImGui::OpenPopup("ChatPresetNameTaken");
                        }
                        else {
                            Settings::ChatPreset combined;
                            combined.Name = sanitizedName;
                            combined.Messages.clear();
                            for (int i : combineSelectionOrder) {
                                if (i >= 0 && i < (int)combinableIndices.size()) {
                                    for (auto& m : State.ChatPresets[combinableIndices[i]].Messages) combined.Messages.push_back(m);
                                }
                            }
                            if (!combined.Messages.empty()) {
                                State.ChatPresets.push_back(combined);
                                State.SelectedChatPreset = (int)State.ChatPresets.size() - 1;
                                combineList.clear();
                                prevCombineChecked.clear();
                                combineSelectionOrder.clear();
                                State.Save();
                            }
                        }
                    }
                }
            }
        }

        if (openAnticheat) {
            if (ToggleButton("启用反作弊（SMAC）", &State.Enable_SMAC)) State.Save();
            ImGui::Dummy(ImVec2(0, 1)* State.dpiScale);
            if (ImGui::CollapsingHeader("检测到异常时的操作##smacoverride")) {
                bool changed = false;

                ImGui::TextDisabled("未在下方单独设置时，检测到异常后默认执行的操作。");
                changed = changed || CustomListBoxInt("", &State.SMAC_HostPunishment, SMAC_HOST_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("房主操作");
                ImGui::SameLine();
                changed = changed || CustomListBoxInt("  ", &State.SMAC_Punishment, SMAC_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("普通玩家操作");

                ImGui::Dummy(ImVec2(0, 1) * State.dpiScale);
                ImGui::TextDisabled("为特定检测项单独指定操作。");

                static const std::vector<const char*> SMAC_CATEGORIES = {
                    "已知作弊工具使用情况", "SickoMenu 使用情况", "异常名称", "异常设置颜色",
                    "异常设置外观", "异常聊天内容", "异常扫描", "异常动画",
                    "设置任务", "异常击杀", "异常变形", "异常隐身",
                    "异常会议/报告尸体", "异常使用通风管", "异常聊天",
                    "异常完成任务", "异常破坏", "异常玩家等级",
                    "Abnormal Friend Code", "Abnormal Platform", "Blocked Words", "Blocked Start Words","Blacklisted Players",
                };
                static int selectedCategory = 0;

                std::string catKey = SMAC_CATEGORIES[selectedCategory];

                auto& hostOverrides = State.SMAC_ReasonPunishmentOverrideHost;
                if (hostOverrides.find(catKey) == hostOverrides.end())
                    hostOverrides[catKey] = State.SMAC_HostPunishment;

                auto& overrides = State.SMAC_ReasonPunishmentOverride;
                if (overrides.find(catKey) == overrides.end())
                    overrides[catKey] = State.SMAC_Punishment;

                hostOverrides[catKey] = std::clamp(hostOverrides[catKey], 0, (int)SMAC_HOST_PUNISHMENTS.size() - 1);
                overrides[catKey] = std::clamp(overrides[catKey], 0, (int)SMAC_PUNISHMENTS.size() - 1);

                ImGui::SetNextItemWidth(150.0f * State.dpiScale);
                CustomListBoxInt("Category", &selectedCategory, SMAC_CATEGORIES, 150.0f * State.dpiScale);

                changed = changed || CustomListBoxInt(" ", &hostOverrides[catKey], SMAC_HOST_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("Host Override");
                ImGui::SameLine();
                changed = changed || CustomListBoxInt("   ", &overrides[catKey], SMAC_PUNISHMENTS, 85.0f * State.dpiScale);
                ImGui::SameLine();
                ImGui::Text("Regular Override");
                if (changed) State.Save();
            }
            ImGui::Dummy(ImVec2(0, 2)* State.dpiScale);
            if (ToggleButton("Add Cheaters to Blacklist", &State.SMAC_AddToBlacklist)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("Punish Blacklist", &State.SMAC_PunishBlacklist)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("Ignore Whitelist", &State.SMAC_IgnoreWhitelist)) State.Save();

            ImGui::Text("黑名单");
            if (State.BlacklistFriendCodes.empty())
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No users in blacklist!");
            else {
                ImGui::SameLine(0.f, 0.f);
                ImGui::Text(" (%d Users Blacklisted)", State.BlacklistFriendCodes.size());
            }
            static std::string newBFriendCode = "";
            bool isInBlacklistAlready = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), newBFriendCode) != State.BlacklistFriendCodes.end();
            bool isWhitelisted = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), newBFriendCode) != State.WhitelistFriendCodes.end();
            bool canBeBlacklisted = newBFriendCode != "" && !isInBlacklistAlready && !isWhitelisted;

            InputString("New Friend Code", &newBFriendCode, ImGuiInputTextFlags_EnterReturnsTrue);
            if (isInBlacklistAlready)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "This user is already blacklisted!");
            else if (isWhitelisted)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "This user is whitelisted!");
            if (canBeBlacklisted) ImGui::SameLine();
            if (canBeBlacklisted && AnimatedButton("Add")) {
                State.BlacklistFriendCodes.push_back(newBFriendCode);
                State.Save();
                newBFriendCode = "";
            }

            if (!State.BlacklistFriendCodes.empty()) {
                static int selectedBCodeIndex = 0;
                selectedBCodeIndex = std::clamp(selectedBCodeIndex, 0, (int)State.BlacklistFriendCodes.size() - 1);
                std::vector<const char*> bCodeVector(State.BlacklistFriendCodes.size(), nullptr);
                for (size_t i = 0; i < State.BlacklistFriendCodes.size(); i++) {
                    bCodeVector[i] = State.BlacklistFriendCodes[i].c_str();
                }
                CustomListBoxInt("Player to Delete", &selectedBCodeIndex, bCodeVector);
                ImGui::SameLine();
                if (AnimatedButton("删除"))
                    State.BlacklistFriendCodes.erase(State.BlacklistFriendCodes.begin() + selectedBCodeIndex);
            }

            ImGui::Text("白名单");
            if (State.WhitelistFriendCodes.empty())
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No users in whitelist!");
            else {
                ImGui::SameLine(0.f, 0.f);
                ImGui::Text(" (%d Users Whitelisted)", State.WhitelistFriendCodes.size());
            }
            static std::string newWFriendCode = "";
            bool isInWhitelistAlready = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), newWFriendCode) != State.WhitelistFriendCodes.end();
            bool isBlacklisted = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), newWFriendCode) != State.BlacklistFriendCodes.end();
            bool canBeWhitelisted = newWFriendCode != "" && !isInWhitelistAlready && !isBlacklisted;

            InputString("New Friend Code\n", &newWFriendCode, ImGuiInputTextFlags_EnterReturnsTrue);
            if (isInWhitelistAlready)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "This user is already whitelisted!");
            else if (isBlacklisted)
                ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "This user is blacklisted!");
            if (canBeWhitelisted) ImGui::SameLine();
            if (canBeWhitelisted && AnimatedButton("Add\n")) {
                State.WhitelistFriendCodes.push_back(newWFriendCode);
                State.Save();
                newWFriendCode = "";
            }

            if (!State.WhitelistFriendCodes.empty()) {
                static int selectedWCodeIndex = 0;
                selectedWCodeIndex = std::clamp(selectedWCodeIndex, 0, (int)State.WhitelistFriendCodes.size() - 1);
                std::vector<const char*> wCodeVector(State.WhitelistFriendCodes.size(), nullptr);
                for (size_t i = 0; i < State.WhitelistFriendCodes.size(); i++) {
                    wCodeVector[i] = State.WhitelistFriendCodes[i].c_str();
                }
                CustomListBoxInt("Player to Delete\n", &selectedWCodeIndex, wCodeVector);
                ImGui::SameLine();
                if (AnimatedButton("Delete\n"))
                    State.WhitelistFriendCodes.erase(State.WhitelistFriendCodes.begin() + selectedWCodeIndex);
            }

            ImGui::Text("Detect Actions:");
            if (ToggleButton("已知作弊工具使用情况", &State.SMAC_CheckOtherCheats)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("SickoMenu 使用情况", &State.SMAC_CheckSicko)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常名称", &State.SMAC_CheckBadNames)) State.Save();

            if (ToggleButton("异常设置颜色", &State.SMAC_CheckColor)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常设置外观", &State.SMAC_CheckCosmetics)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常聊天内容", &State.SMAC_CheckChatNote)) State.Save();

            if (ToggleButton("异常扫描", &State.SMAC_CheckScanner)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常动画", &State.SMAC_CheckAnimation)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("设置任务", &State.SMAC_CheckTasks)) State.Save();

            if (ToggleButton("异常击杀", &State.SMAC_CheckMurder)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常变形", &State.SMAC_CheckShapeshift)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常隐身", &State.SMAC_CheckVanish)) State.Save();


            if (ToggleButton("异常会议/报告尸体", &State.SMAC_CheckReport)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常使用通风管", &State.SMAC_CheckVent)) State.Save();
            ImGui::SameLine();
           
            if (ToggleButton("异常聊天", &State.SMAC_CheckChat)) State.Save();

            if (ToggleButton("异常完成任务", &State.SMAC_CheckTaskCompletion)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("异常破坏", &State.SMAC_CheckSabotage)) State.Save();
            
            if (ToggleButton("Abnormal Friend Code", &State.SMAC_CheckFriendcode)) State.Save();
            ImGui::SameLine();
            if (ToggleButton("Platform Spoofing", &State.SMAC_CheckPlatformSpoof)) State.Save();

            if (ToggleButton("Abnormal Player Levels (0 to ignore)", &State.SMAC_CheckLevel)) State.Save();

            if (State.SMAC_CheckLevel) {
                ImGui::InputInt("Level >=", &State.SMAC_HighLevel);
                ImGui::InputInt("Level <=", &State.SMAC_LowLevel);
            }
            if (ToggleButton("Blocked Words", &State.SMAC_CheckBadWords)) State.Save();
            if (State.SMAC_CheckBadWords) {
                static const std::vector<const char*> SMAC_DETECTION_MODES = { "Default Detection", "Strict Detection" };
                if (State.SMAC_BadWords.empty())
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No bad words added!");
                static std::string newWord = "";
                InputString("New Word", &newWord, ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (AnimatedButton("Add Word")) {
                    std::string newWordLower = strToLower(newWord);
                    bool alreadyExists = std::any_of(State.SMAC_BadWords.begin(), State.SMAC_BadWords.end(),
                        [&](auto& w) { return strToLower(w.first) == newWordLower; });
                    if (!newWord.empty() && !alreadyExists) {
                        State.SMAC_BadWords.push_back({ newWord, false });
                        State.Save();
                        newWord = "";
                    }
                }
                if (!State.SMAC_BadWords.empty()) {
                    static int selectedWordIndex = 0;
                    selectedWordIndex = std::clamp(selectedWordIndex, 0, (int)State.SMAC_BadWords.size() - 1);
                    std::vector<std::string> wordDisplayStrings;
                    for (auto& w : State.SMAC_BadWords)
                        wordDisplayStrings.push_back(w.first + (w.second ? " [Strict]" : " [Default]"));
                    std::vector<const char*> wordVector(wordDisplayStrings.size(), nullptr);
                    for (size_t i = 0; i < wordDisplayStrings.size(); i++)
                        wordVector[i] = wordDisplayStrings[i].c_str();
                    CustomListBoxInt("Word to Remove", &selectedWordIndex, wordVector);
                    
                    int badWordMode = State.SMAC_BadWords[selectedWordIndex].second ? 1 : 0;
                    if (CustomListBoxInt("Detection Mode##badwords", &badWordMode, SMAC_DETECTION_MODES, 130.0f * State.dpiScale)) {
                        State.SMAC_BadWords[selectedWordIndex].second = (badWordMode == 1);
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("Remove"))
                        State.SMAC_BadWords.erase(State.SMAC_BadWords.begin() + selectedWordIndex);
                }
            }

            if (ToggleButton("Blocked Start Words", &State.SMAC_CheckStartWords)) State.Save();
            if (State.SMAC_CheckStartWords) {
                static const std::vector<const char*> SMAC_DETECTION_MODES = { "Default Detection", "Strict Detection" };
                ImGui::SetNextItemWidth(70.0f * State.dpiScale);
                if (ImGui::InputInt("Violations Before Action", &State.SMAC_StartWordsThreshold)) {
                    State.SMAC_StartWordsThreshold = std::clamp(State.SMAC_StartWordsThreshold, 1, 10);
                }
                if (State.SMAC_StartWords.empty())
                    ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No start words added!");
                static std::string newStartWord = "";
                InputString("New W\u043Erd", &newStartWord, ImGuiInputTextFlags_EnterReturnsTrue);
                ImGui::SameLine();
                if (AnimatedButton("Add Word##StartWord")) {
                    std::string newStartWordLower = strToLower(newStartWord);
                    bool alreadyExists = std::any_of(State.SMAC_StartWords.begin(), State.SMAC_StartWords.end(),
                        [&](auto& w) { return strToLower(w.first) == newStartWordLower; });
                    if (!newStartWord.empty() && !alreadyExists) {
                        State.SMAC_StartWords.push_back({ newStartWord, false });
                        State.Save();
                        newStartWord = "";
                    }
                }
                if (!State.SMAC_StartWords.empty()) {
                    static int selectedStartWordIndex = 0;
                    selectedStartWordIndex = std::clamp(selectedStartWordIndex, 0, (int)State.SMAC_StartWords.size() - 1);
                    std::vector<std::string> startWordDisplayStrings;
                    for (auto& w : State.SMAC_StartWords)
                        startWordDisplayStrings.push_back(w.first + (w.second ? " [Strict]" : " [Default]"));
                    std::vector<const char*> startWordVector(startWordDisplayStrings.size(), nullptr);
                    for (size_t i = 0; i < startWordDisplayStrings.size(); i++)
                        startWordVector[i] = startWordDisplayStrings[i].c_str();
                    CustomListBoxInt("Start Word to Remove", &selectedStartWordIndex, startWordVector);
                    
                    int startWordMode = State.SMAC_StartWords[selectedStartWordIndex].second ? 1 : 0;
                    if (CustomListBoxInt("Detection Mode##startwords", &startWordMode, SMAC_DETECTION_MODES, 130.0f * State.dpiScale)) {
                        State.SMAC_StartWords[selectedStartWordIndex].second = (startWordMode == 1);
                        State.Save();
                    }
                    ImGui::SameLine();
                    if (AnimatedButton("Remove##StartWord")) {
                        State.SMAC_StartWords.erase(State.SMAC_StartWords.begin() + selectedStartWordIndex);
                        State.Save();
                    }
                }
            }
        }

        if (openUtils) {
            /*if (ToggleButton("Ignore Whitelisted Players [Exploits]", &State.Destruct_IgnoreWhitelist)) {
                State.Save();
            }*/
            if (ToggleButton("Ignore Whitelisted Players [Ban/Kick]", &State.Ban_IgnoreWhitelist)) {
                State.Save();
            }

            if (IsInLobby() && ToggleButton("Attempt to Crash Lobby", &State.CrashSpamReport)) {
                State.Save();
            }

            if (ToggleButton("Make Players Spawn at Random Vents", &State.RandomSpawns)) {
                State.Save();
            }

            if (State.CrashSpamReport) ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), ("When the game starts, the lobby is destroyed"));

            /*if (!IsInGame() && !IsInLobby()) {
                if (ToggleButton("Overflow", &State.Overflow)) {
                    State.Save();
                }

                if (State.Overflow) ImGui::TextColored(ImVec4(1.0f, 1.0f, 1.0f, 1.0f), ("Players who joined a lobby before you are disconnected after 30 seconds"));
            }*/

            if (State.AprilFoolsMode) {
                ImGui::TextColored(ImVec4(0.79f, 0.03f, 1.f, 1.f), State.DiddyPartyMode ? "Diddy Party Mode" : (IsChatCensored() || IsStreamerMode() ? "F***son Mode" : "Fuckson Mode"));
                if (ToggleButton("Mog Everyone [Sigma]", &State.BrainrotEveryone)) {
                    if (State.ChatSpam) State.ChatSpam = false;
                    if (State.RizzUpEveryone) State.RizzUpEveryone = false;
                    State.Save();
                }
                if (/*State.DiddyPartyMode && */ToggleButton("Rizz Up Everyone [Skibidi]", &State.RizzUpEveryone)) {
                    if (State.ChatSpam) State.ChatSpam = false;
                    if (State.BrainrotEveryone) State.BrainrotEveryone = false;
                    State.Save();
                }
            }
            if (IsHost()) {
                ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
                if (ToggleButton("Ban Everyone", &State.BanEveryone)) {
                    State.Save();
                }
                if (ToggleButton("Kick Everyone", &State.KickEveryone)) {
                    State.Save();
                }
                SteppedSliderFloat("Kick/Ban Delay", &State.AutoPunishDelay, 0.f, 10.f, 0.1f, "%.1f", ImGuiSliderFlags_NoInput);
                ImGui::Dummy(ImVec2(7, 7) * State.dpiScale);
                const char* buttonLabel = IsInGame() ? "Kick AFK Players" : "Kick AFK Players [GAME ONLY]";
                if (ToggleButton(buttonLabel, &State.KickAFK)) {
                    State.Save();
                }
                if (State.KickAFK) ImGui::SameLine();
                if (State.KickAFK && ToggleButton("Enable AFK Notifications", &State.NotificationsAFK)) {
                    State.Save();
                }
                if (State.KickAFK && ToggleButton("AFK - Second Chance", &State.SecondChance)) {
                    State.Save();
                }
                std::string header = "Anti AFK ~ Advanced Options";
                if (!IsInGame()) {
                    header += " [GAME-MATCH]";
                }
                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                if (State.KickAFK && ImGui::CollapsingHeader(header.c_str()))
                {
                    SteppedSliderFloat("Time Before Kick", &State.TimerAFK, 40.f, 350.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    if (State.SecondChance) {
                        SteppedSliderFloat("Extra Time", &State.AddExtraTime, 15.f, 120.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                        SteppedSliderFloat("Min Time Before Adding", &State.ExtraTimeThreshold, 5.f, 60.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    }
                    if (State.NotificationsAFK) {
                        SteppedSliderFloat("Warn-AFK Notifications Time", &State.NotificationTimeWarn, 5.f, 60.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    }
                }
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                ImGui::Separator();
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                if (ToggleButton("Whitelisted Players Only", &State.KickByWhitelist)) {
                    State.Save();
                }
                if (State.KickByWhitelist) ImGui::SameLine();
                if (State.KickByWhitelist && ToggleButton("Enable WL Notifications", &State.WhitelistNotifications)) {
                    State.Save();
                }
                ImGui::Dummy(ImVec2(15, 15) * State.dpiScale);
                if (ToggleButton("Ban Repeatedly Rejoining Players", &State.BanLeavers)) {
                    State.Save();
                }
                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                if (ImGui::CollapsingHeader("BRRP ~ Advanced Options"))
                {
                    SteppedSliderFloat("Maximum Rejoins", &State.LeaveCount, 1.f, 15.f, 1.f, "%.0f", ImGuiSliderFlags_NoInput);
                    ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
                    if (ToggleButton("Blacklist Repeatedly Rejoining Players", &State.BL_AutoLeavers)) {
                        State.Save();
                    }
                }
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                ImGui::Separator();
                ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                if (ToggleButton("Warn/Kick By Name-Checker", &State.KickByLockedName)) {
                    State.Save();
                }
                if (State.KickByLockedName) ImGui::SameLine();
                if (State.KickByLockedName && ToggleButton("Show Player Data Notifications", &State.ShowPDataByNC)) {
                    State.Save();
                }
                if (State.KickByLockedName) {
                    ImGui::Text("Blocked Names");
                    if (State.LockedNames.empty())
                        ImGui::TextColored(ImVec4(1.0f, 0.0f, 0.0f, 1.0f), "No users in Name-Checker!");
                    static std::string newName = "";
                    InputString("New Nickname", &newName, ImGuiInputTextFlags_EnterReturnsTrue);
                    if (newName != "") ImGui::SameLine();
                    if (newName != "" && AnimatedButton("Add")) {
                        newName = strToLower(newName);
                        State.LockedNames.push_back(newName);
                        State.Save();
                        newName = "";
                    }

                    if (!State.LockedNames.empty()) {
                        static int selectedName = 0;
                        selectedName = std::clamp(selectedName, 0, (int)State.LockedNames.size() - 1);
                        std::vector<const char*> bNameVector(State.LockedNames.size(), nullptr);
                        for (size_t i = 0; i < State.LockedNames.size(); i++) {
                            bNameVector[i] = State.LockedNames[i].c_str();
                        }
                        CustomListBoxInt("Nickname to Delete", &selectedName, bNameVector);
                        ImGui::SameLine();
                        if (AnimatedButton("删除"))
                            State.LockedNames.erase(State.LockedNames.begin() + selectedName);
                    }
                }
                ImGui::Dummy(ImVec2(15, 15) * State.dpiScale);
                ImGui::BeginGroup();
                if (ToggleButton("Kick Warned Players", &State.KickWarned)) {
                    State.Save();
                }
                if (ToggleButton("Ban Warned Players", &State.BanWarned)) {
                    State.Save();
                }
                if (ToggleButton("Notify Warned Player", &State.NotifyWarned)) {
                    State.Save();
                }

                ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

                ImGui::PushItemWidth(80);
                ImGui::InputInt("Max Warns", &State.MaxWarns);
                if (State.MaxWarns < 1)
                    State.MaxWarns = 1;
                ImGui::PopItemWidth();
                ImGui::EndGroup();
            }
            if (IsHost()) ImGui::SameLine();
            ImGui::BeginGroup();
            ImGui::PushItemWidth(150);
            if (!IsHost()) ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
            ImGui::Combo("Warn View Mode", &selectedWarnView, warnViewModes, WarnView_COUNT);
            ImGui::PopItemWidth();


            if (selectedWarnView == WarnView_List) {
                if (!State.WarnedFriendCodes.empty()) {
                    ImGui::Text("Warned Players");

                    std::string localFC = "";
                    if (Game::pLocalPlayer && *Game::pLocalPlayer) {
                        localFC = convert_from_string((*Game::pLocalPlayer)->fields.FriendCode);
                    }

                    std::vector<std::string> warnedList;
                    std::vector<std::string> fcKeys;

                    for (const auto& [fc, count] : State.WarnedFriendCodes) {
                        if (count <= 0 || fc == localFC)
                            continue;

                        warnedList.push_back(std::format("{} ({} warn{})", fc, count, count == 1 ? "" : "s"));
                        fcKeys.push_back(fc);
                    }

                    if (!warnedList.empty()) {
                        static int selectedWarned = 0;
                        selectedWarned = std::clamp(selectedWarned, 0, (int)warnedList.size() - 1);

                        std::vector<const char*> warnedCStrs;
                        for (const auto& entry : warnedList) warnedCStrs.push_back(entry.c_str());

                        ImGui::PushItemWidth(200);
                        CustomListBoxInt("Warned FriendCodes", &selectedWarned, warnedCStrs);
                        ImGui::PopItemWidth();

                        ImGui::SameLine();
                        if (ImGui::Button("Remove")) {
                            if (selectedWarned >= 0 && selectedWarned < (int)fcKeys.size()) {
                                std::string fc = fcKeys[selectedWarned];
                                State.WarnedFriendCodes.erase(fc);
                                State.WarnReasons.erase(fc);
                                selectedWarned = 0;
                                State.Save();
                            }
                        }

                        std::string selectedFc = fcKeys[selectedWarned];
                        auto& warnReasons = State.WarnReasons[selectedFc];

                        if (!warnReasons.empty()) {
                            ImGui::Text("Warn Reasons:");

                            static int selectedReason = 0;
                            selectedReason = std::clamp(selectedReason, 0, (int)warnReasons.size() - 1);

                            std::vector<std::string> numberedReasons;
                            numberedReasons.reserve(warnReasons.size());
                            for (size_t i = 0; i < warnReasons.size(); ++i) {
                                numberedReasons.push_back(std::format("[{}] {}", i + 1, warnReasons[i]));
                            }

                            std::vector<const char*> reasonCStrs;
                            for (const auto& str : numberedReasons) reasonCStrs.push_back(str.c_str());

                            ImGui::PushItemWidth(200);
                            ImGui::ListBox("##WarnReasonList", &selectedReason, reasonCStrs.data(), (int)reasonCStrs.size());
                            ImGui::PopItemWidth();

                            ImGui::SameLine();
                            if (ImGui::Button("删除")) {
                                if (selectedReason >= 0 && selectedReason < (int)warnReasons.size()) {
                                    warnReasons.erase(warnReasons.begin() + selectedReason);
                                    selectedReason = 0;

                                    if (--State.WarnedFriendCodes[selectedFc] <= 0) {
                                        State.WarnedFriendCodes.erase(selectedFc);
                                        State.WarnReasons.erase(selectedFc);
                                        selectedWarned = 0;
                                    }

                                    State.Save();
                                }
                            }
                        }
                    }
                    else {
                        ImGui::TextColored(ImVec4(1.f, 0.f, 0.f, 1.f), "No warned players.");
                    }
                }
            }
            else if (selectedWarnView == WarnView_Manual) {
                static std::string friendCodeToWarn;
                static std::string warnReason;

                ImGui::PushItemWidth(200);
                InputString("FriendCode##warn", &friendCodeToWarn);
                InputString("原因", &warnReason);
                ImGui::PopItemWidth();

                if (ImGui::Button("Submit Warn") && !friendCodeToWarn.empty() && !warnReason.empty()) {
                    State.WarnedFriendCodes[friendCodeToWarn]++;
                    State.WarnReasons[friendCodeToWarn].push_back(warnReason);
                    State.Save();

                    friendCodeToWarn.clear();
                    warnReason.clear();
                }
            }

            ImGui::EndGroup();

            ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

            if (ToggleButton("Enable Temp-Ban System", &State.TempBanEnabled)) {
                State.Save();
            }
            if (State.TempBanEnabled && ImGui::CollapsingHeader("Temp-Ban System")) {
                static std::string friendCodeToTempBan;
                static int banDays = 0, banHours = 0, banMinutes = 0, banSeconds = 0;

                ImGui::BeginGroup();
                ImGui::PushItemWidth(150);
                InputString("Friend Code", &friendCodeToTempBan);

                ImGui::InputInt("Days", &banDays);     banDays = std::max<int>(0, banDays);
                ImGui::InputInt("Hours", &banHours);   banHours = std::clamp(banHours, 0, 23);
                ImGui::InputInt("Minutes", &banMinutes); banMinutes = std::clamp(banMinutes, 0, 59);
                ImGui::InputInt("秒", &banSeconds); banSeconds = std::clamp(banSeconds, 0, 59);
                ImGui::PopItemWidth();

                if (!friendCodeToTempBan.empty() && ImGui::Button("Submit Temp-Ban")) {
                    std::string selfFC;
                    if (Game::pLocalPlayer && *Game::pLocalPlayer) {
                        selfFC = convert_from_string((*Game::pLocalPlayer)->fields.FriendCode);
                    }

                    if (!selfFC.empty() && friendCodeToTempBan == selfFC) { }
                    else {
                        int64_t totalSeconds = 0;
                        totalSeconds += static_cast<int64_t>(banDays) * 86400;
                        totalSeconds += static_cast<int64_t>(banHours) * 3600;
                        totalSeconds += static_cast<int64_t>(banMinutes) * 60;
                        totalSeconds += static_cast<int64_t>(banSeconds);

                        if (totalSeconds > State.MAX_BAN_SECONDS) {
                            totalSeconds = State.MAX_BAN_SECONDS;
                        }

                        if (totalSeconds > 0) {
                            auto now = std::chrono::system_clock::now();
                            auto banEnd = now + std::chrono::seconds(totalSeconds);

                            State.TempBannedFCs[friendCodeToTempBan] = banEnd;
                            State.Save();

                            if (IsInGame() || IsInLobby()) {
                                for (auto p : GetAllPlayerControl()) {
                                    if (!p) continue;
                                    if (convert_from_string(p->fields.FriendCode) == friendCodeToTempBan) {
                                        // Main & first ban (new temp-banned user):
                                        if (IsInGame())
                                            State.rpcQueue.push(new PunishPlayer(p, false));
                                        if (IsInLobby())
                                            State.lobbyRpcQueue.push(new PunishPlayer(p, false));
                                    }
                                }
                            }
                        }
                    }
                }
                ImGui::EndGroup();
                ImGui::SameLine();

                ImGui::BeginGroup();
                ImGui::Text("Temp-Banned Players:");

                auto now = std::chrono::system_clock::now();
                if (State.TempBannedFCs.empty()) {
                    ImGui::TextColored(ImVec4(1, 0, 0, 1), "No players are temporarily banned.");
                }
                else {
                    static int selectedTempBanIndex = 0;
                    std::vector<std::string> displayList, friendCodeList;

                    for (const auto& [fc, until] : State.TempBannedFCs) {
                        auto timeLeft = std::chrono::duration_cast<std::chrono::seconds>(until - now).count();
                        if (timeLeft < 0) timeLeft = 0;

                        int d = (int)(timeLeft / 86400);
                        int h = (int)((timeLeft % 86400) / 3600);
                        int m = (int)((timeLeft % 3600) / 60);
                        int s = (int)(timeLeft % 60);

                        char buffer[128];
                        snprintf(buffer, sizeof(buffer), "%s | %02dd:%02dh:%02dm:%02ds", fc.c_str(), d, h, m, s);

                        displayList.push_back(buffer);
                        friendCodeList.push_back(fc);
                    }

                    std::vector<const char*> displayCStrs;
                    for (auto& s : displayList) displayCStrs.push_back(s.c_str());

                    selectedTempBanIndex = std::clamp(selectedTempBanIndex, 0, (int)displayCStrs.size() - 1);
                    CustomListBoxInt("Select TempBan", &selectedTempBanIndex, displayCStrs);

                    if (ImGui::Button("Unban")) {
                        if (selectedTempBanIndex >= 0 && selectedTempBanIndex < (int)friendCodeList.size()) {
                            std::string targetFC = friendCodeList[selectedTempBanIndex];
                            State.TempBannedFCs.erase(targetFC);
                            State.Save();
                        }
                    }
                }

                ImGui::Dummy(ImVec2(10, 10) * State.dpiScale);
                ImGui::TextColored(ImVec4(1, 0, 0, 1), "Note: Temporary Ban Features\nWorks as Host Only!");
                ImGui::EndGroup();
            }
        }

        if (openHistory) {
            ImGui::Dummy(ImVec2(0, 3)* State.dpiScale);
            if (ImGui::CollapsingHeader("Player History", ImGuiTreeNodeFlags_DefaultOpen)) {
                ImGui::Text("Last 100 players:");

            static std::string historySearchBuf = "";
            ImGui::SetNextItemWidth(200);
            InputString("##HistorySearch", &historySearchBuf);
            ImGui::SameLine();
            ImGui::TextDisabled("搜索");
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("Filter by name, friend code, or PUID");

            static int selectedIndex = -1;

            static std::string lastSearchQuery = "";
            if (historySearchBuf != lastSearchQuery) {
                lastSearchQuery = historySearchBuf;
                selectedIndex = -1;
            }

            std::vector<std::string> decoratedStorage;
            decoratedStorage.reserve(State.PlayerHistory.size());
            std::vector<const char*> names;
            std::vector<int> filteredIndices;

            names.reserve(State.PlayerHistory.size());
            filteredIndices.reserve(State.PlayerHistory.size());

            std::string searchQuery = historySearchBuf;
            std::transform(searchQuery.begin(), searchQuery.end(), searchQuery.begin(), ::tolower);

            for (int i = 0; i < (int)State.PlayerHistory.size(); ++i)
            {
                auto& p = State.PlayerHistory[i];
                auto itf = State.platformFilters.find(p.Platform);
                bool visible = (itf != State.platformFilters.end()) ? itf->second : true;
                if (!visible) continue;

                if (!searchQuery.empty()) {
                    std::string lnick = p.Nick;
                    std::transform(lnick.begin(), lnick.end(), lnick.begin(), ::tolower);
                    std::string lfc = p.FriendCode;
                    std::transform(lfc.begin(), lfc.end(), lfc.begin(), ::tolower);
                    std::string lpuid = p.Puid;
                    std::transform(lpuid.begin(), lpuid.end(), lpuid.begin(), ::tolower);

                    if (lnick.find(searchQuery) == std::string::npos &&
                        lfc.find(searchQuery) == std::string::npos &&
                        lpuid.find(searchQuery) == std::string::npos)
                        continue;
                }
                std::string decorated = p.Nick;

                if (p.NameCheck) decorated = "[!] " + decorated;
                bool inWL = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), p.FriendCode) != State.WhitelistFriendCodes.end();
                bool inBL = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), p.FriendCode) != State.BlacklistFriendCodes.end();
                if (inWL) decorated = "[+] " + decorated;
                if (inBL) decorated = "[-] " + decorated;

                decoratedStorage.push_back(std::move(decorated));
                names.push_back(decoratedStorage.back().c_str());
                filteredIndices.push_back(i);
            }

            if (names.empty())
            {
                selectedIndex = -1;
            }
            else
            {
                if (selectedIndex >= (int)names.size()) selectedIndex = (int)names.size() - 1;

                ImGui::PushItemWidth(200);
                if (ImGui::ListBox("##PlayerList", &selectedIndex, names.data(), (int)names.size(), 10))
                {
                    if (selectedIndex < 0 || selectedIndex >= (int)filteredIndices.size()) selectedIndex = -1;
                }
                ImGui::PopItemWidth();

                if (selectedIndex >= 0)
                {
                    int realIndex = filteredIndices[selectedIndex];
                    auto& p = State.PlayerHistory[realIndex];

                    ImGui::SameLine();
                    ImGui::BeginGroup();

                    ImGui::Text("Is using Modified Client: %s", p.IsModded ? "是" : "否");
                    if (p.IsModded && !p.ModClient.empty()) ImGui::Text("Client Name: %s", p.ModClient.c_str());
                    ImGui::NewLine();
                    ImGui::Text("Friend Code: %s", p.FriendCode.c_str());
                    ImGui::Text("PUID: %s", p.Puid.c_str());
                    ImGui::Text("Level: %d", p.Level);
                    ImGui::Text("Platform: %s", p.Platform.c_str());
                    ImGui::Text("Name-Checker: %s", p.NameCheck ? "是" : "无");
                    ImGui::NewLine();

                    if (AnimatedButton("Copy Info"))
                    {
                        std::string infoText = "Info of " + p.Nick + ":\n" +
                            "Platform: " + p.Platform + "\n" +
                            "Level: " + std::format("{}", p.Level) + "\n" +
                            "PUID: " + p.Puid + "\n" +
                            "Friend Code: " + p.FriendCode + "\n"
                            "Is using Modified Client: " + (p.IsModded ? "是" : "否") + "\n" +
                            (p.IsModded && !p.ModClient.empty() ? ("Client Name: " + p.ModClient + "\n") : "") +
                            "On Name-Checker: " + (p.NameCheck ? "是" : "否");
                        ClipboardHelper_PutClipboardString(convert_to_string(infoText), NULL);
                    }

                    if (AnimatedButton("Clear Player"))
                    {
                        State.RemovedPlayers.insert(p.FriendCode);
                        State.PlayerHistory.erase(State.PlayerHistory.begin() + realIndex);
                        State.Save();
                        selectedIndex = -1;
                    }

                    ImGui::EndGroup();
                    ImGui::Spacing();

                    bool inWL = std::find(State.WhitelistFriendCodes.begin(), State.WhitelistFriendCodes.end(), p.FriendCode) != State.WhitelistFriendCodes.end();
                    std::string wLabel = inWL ? "从白名单移除" : "加入白名单";

                    if (AnimatedButton(wLabel.c_str()))
                    {
                        if (inWL)
                            RemoveFromWhitelist(p.FriendCode);
                        else
                        {
                            AddToWhitelist(p.FriendCode);
                            RemoveFromBlacklist(p.FriendCode);
                        }
                        State.Save();
                        p;
                    }

                    ImGui::SameLine();

                    bool inBL = std::find(State.BlacklistFriendCodes.begin(), State.BlacklistFriendCodes.end(), p.FriendCode) != State.BlacklistFriendCodes.end();
                    std::string bLabel = inBL ? "从黑名单移除" : "加入黑名单";

                    if (AnimatedButton(bLabel.c_str()))
                    {
                        if (inBL)
                            RemoveFromBlacklist(p.FriendCode);
                        else
                        {
                            AddToBlacklist(p.FriendCode);
                            RemoveFromWhitelist(p.FriendCode);
                        }
                        State.Save();
                    }

                    ImGui::SameLine();

                    std::string lowName = p.Nick;
                    std::transform(lowName.begin(), lowName.end(), lowName.begin(), ::tolower);
                    std::string ncLabel = p.NameCheck ? "Remove from Name-Checker" : "Add to Name-Checker";

                    if (AnimatedButton(ncLabel.c_str()))
                    {
                        if (p.NameCheck)
                        {
                            State.LockedNames.erase(std::remove(State.LockedNames.begin(), State.LockedNames.end(), lowName), State.LockedNames.end());
                            p.NameCheck = false;
                        }
                        else
                        {
                            State.LockedNames.push_back(lowName);
                            p.NameCheck = true;
                        }
                        for (auto& rp : State.PlayerHistory) {
                            std::string lc = rp.Nick;
                            std::transform(lc.begin(), lc.end(), lc.begin(), ::tolower);
                            rp.NameCheck = (std::find(State.LockedNames.begin(), State.LockedNames.end(), lc) != State.LockedNames.end());
                        }
                        State.Save();
                    }
                }
            }

            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);
            ImGui::Separator();
            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

            if (ImGui::Button("Clear History"))
            {
                for (auto& pp : State.PlayerHistory) State.RemovedPlayers.insert(pp.FriendCode);
                State.PlayerHistory.clear();
                selectedIndex = -1;
                State.Save();
            }
            ImGui::SameLine(0, 20);
            if (ImGui::Button("Update Player History"))
            {
                bool changed = false;
                for (auto pctrl : GetAllPlayerControl())
                {
                    if (!pctrl || pctrl == *Game::pLocalPlayer) continue;
                    auto data = GetPlayerData(pctrl);
                    if (!data || data->fields.Disconnected) continue;

                    std::string fc = convert_from_string(data->fields.FriendCode);
                    std::string name = strToLower(RemoveHtmlTags(convert_from_string(GetPlayerOutfit(data)->fields.PlayerName)));
                    std::string puid = convert_from_string(data->fields.Puid);
                    int level = data->fields.PlayerLevel + 1;

                    if (fc.empty() || name.empty() || level <= 0) continue;
                    if (State.RemovedPlayers.count(fc)) State.RemovedPlayers.erase(fc);

                    bool exists = false;
                    for (auto& rp : State.PlayerHistory) if (rp.FriendCode == fc) { exists = true; break; }
                    if (exists) continue;

                    std::string platform = "未知（未知）";
                    auto client = app::InnerNetClient_GetClientFromCharacter((InnerNetClient*)(*Game::pAmongUsClient), pctrl, NULL);
                    if (client != nullptr && client->fields.PlatformData != nullptr && pctrl->fields._.OwnerId == client->fields.Id) {
                        platform = GetPlatformName(client->fields.PlatformData->fields.Platform, true);
                    }

                    std::string lcname = name;
                    std::transform(lcname.begin(), lcname.end(), lcname.begin(), ::tolower);
                    bool nameCheck = (std::find(State.LockedNames.begin(), State.LockedNames.end(), lcname) != State.LockedNames.end());

                    bool isCheater = false;
                    std::string cheatName = "";
                    int pid = data->fields.PlayerId;
                    auto modIt = State.modUsers.find(pid);
                    if (modIt != State.modUsers.end()) {
                        std::string modVersionDisplay = modIt->second[1].empty() ? "" : " " + modIt->second[1];
                        cheatName = RemoveHtmlTags(modIt->second[0] + modVersionDisplay);
                        isCheater = true;
                    }

                    if (State.PlayerHistory.size() >= 100)
                        State.PlayerHistory.pop_front();

                    State.PlayerHistory.push_back({ name, fc, puid, level, platform, nameCheck, isCheater, cheatName });
                    changed = true;
                }
                if (changed) State.Save();
            }

            ImGui::Dummy(ImVec2(5, 5) * State.dpiScale);

            if (ImGui::CollapsingHeader("Platform Filters"))
            {
                ImGui::Columns(2, NULL, false);

                for (size_t i = 0; i < PLATFORM_FILTERS.size(); i++)
                {
                    ToggleButton(PLATFORM_FILTERS[i].c_str(), &State.platformFilters[PLATFORM_FILTERS[i]]);

                    if (i == (PLATFORM_FILTERS.size() + 1) / 2 - 1)
                        ImGui::NextColumn();
                }

                ImGui::Columns(1);
            }

            ImGui::Dummy(ImVec2(5, 5)* State.dpiScale);
            }

            if (ImGui::CollapsingHeader("Lobby History", ImGuiTreeNodeFlags_DefaultOpen)) {
                if (State.LobbyHistory.empty()) {
                    ImGui::TextDisabled("No lobbies visited yet.");
                }
                else {
                    SliderIntV2("Lobbies to Show", &State.LobbyHistoryLimit, 1, 50, "%d", ImGuiSliderFlags_NoInput);
                    int displayCount = (int)State.LobbyHistory.size() < State.LobbyHistoryLimit ? (int)State.LobbyHistory.size() : State.LobbyHistoryLimit;
                    ImGui::Text("Last %d/%d lobbies:", displayCount, State.LobbyHistoryLimit);
                    ImGui::Columns(3, "lobbyHistoryCols", false);
                    ImGui::SetColumnWidth(0, 80 * State.dpiScale);
                    ImGui::SetColumnWidth(1, 120 * State.dpiScale);
                    ImGui::SetColumnWidth(2, 160 * State.dpiScale);

                    ImGui::TextDisabled("Code"); ImGui::NextColumn();
                    ImGui::TextDisabled("房主"); ImGui::NextColumn();
                    ImGui::NextColumn();
                    ImGui::Separator();

                    int lobbyCount = 0;
                    for (auto& lobby : State.LobbyHistory) {
                        if (lobbyCount >= State.LobbyHistoryLimit) break;
                        lobbyCount++;
                        ImGui::Text("%s", lobby.Code.c_str());
                        ImGui::NextColumn();
                        ImGui::Text("%s", lobby.HostName.empty() ? "Unknown" : lobby.HostName.c_str());
                        ImGui::NextColumn();
                        if (AnimatedButton(("Copy##" + lobby.Code).c_str()))
                            ImGui::SetClipboardText(lobby.Code.c_str());
                        ImGui::SameLine();
                        if (AnimatedButton(("Join##" + lobby.Code).c_str())) {
                            State.JoinLobbyCode = lobby.Code;
                            State.JoinLobby = true;
                        }
                        ImGui::SameLine();
                        if (AnimatedButton(("Clear##" + lobby.Code).c_str())) {
                            State.LobbyHistory.erase(std::remove_if(State.LobbyHistory.begin(), State.LobbyHistory.end(),
                                [&lobby](const auto& l) { return l.Code == lobby.Code; }), State.LobbyHistory.end());
                            break;
                        }
                        ImGui::NextColumn();
                    }
                    ImGui::Columns(1);

                    ImGui::Dummy(ImVec2(4, 4) * State.dpiScale);
                    if (AnimatedButton("Clear History##lobby"))
                        State.LobbyHistory.clear();
                }
            }
        }

        if (openOptions) {
            if ((IsInGame() || IsInLobby()) && GameOptions().HasOptions()) {
                GameOptions options;
                /*std::string hostText = std::format("Host: {}", RemoveHtmlTags(GetHostUsername()));
                ImGui::Text(const_cast<char*>(hostText.c_str()));*/

                if (options.GetGameMode() == GameModes__Enum::Normal)
                {
                    auto allPlayers = GetAllPlayerControl();
                    RoleRates roleRates = RoleRates(options, (int)allPlayers.size());
                    // this should be all the major ones. if people want more they're simple enough to add.
                    ImGui::Text("Visual Tasks: %s", (options.GetBool(app::BoolOptionNames__Enum::VisualTasks) ? "开" : "关"));
                    switch (options.GetInt(app::Int32OptionNames__Enum::TaskBarMode)) {
                    case 0:
                        ImGui::Text("Task Bar Updates: Always");
                        break;
                    case 1:
                        ImGui::Text("Task Bar Updates: Meetings");
                        break;
                    case 2:
                        ImGui::Text("Task Bar Updates: Never");
                        break;
                    default:
                        ImGui::Text("Task Bar Updates: Other");
                        break;
                    }
                    ImGui::Text("Confirm Ejects: %s", (options.GetBool(app::BoolOptionNames__Enum::ConfirmImpostor) ? "开" : "关"));
                    switch (options.GetInt(app::Int32OptionNames__Enum::KillDistance)) {
                    case 0:
                        ImGui::Text("Kill Distance: Short");
                        break;
                    case 1:
                        ImGui::Text("Kill Distance: Medium");
                        break;
                    case 2:
                        ImGui::Text("Kill Distance: Long");
                        break;
                    default:
                        ImGui::Text("Kill Distance: Other");
                        break;
                    }

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Engineers: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Engineer));
                    ImGui::Text("Engineer Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Engineer));
                    ImGui::Text("Engineer Vent Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::EngineerCooldown, 1.0F));
                    ImGui::Text("Engineer Duration in Vent: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::EngineerInVentMaxTime, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Scientists: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Scientist));
                    ImGui::Text("Scientist Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Scientist));
                    ImGui::Text("Scientist Vitals Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ScientistCooldown, 1.0F));
                    ImGui::Text("Scientist Battery Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ScientistBatteryCharge, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Noisemakers: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Noisemaker));
                    ImGui::Text("Noisemaker Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Noisemaker));
                    ImGui::Text("Noisemaker Alert Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::NoisemakerAlertDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Trackers: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Tracker));
                    ImGui::Text("Tracker Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Tracker));
                    ImGui::Text("Tracking Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::TrackerDuration, 1.0F));
                    ImGui::Text("Tracking Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::TrackerCooldown, 1.0F));
                    ImGui::Text("Tracking Delay: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::TrackerDelay, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Detectives: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Detective));
                    ImGui::Text("Detective Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Detective));
                    ImGui::Text("Detective Suspect Limit: %.2f", options.GetFloat(app::FloatOptionNames__Enum::DetectiveSuspectLimit, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("Max Guardian Angels: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::GuardianAngel));
                    ImGui::Text("Guardian Angel Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::GuardianAngel));
                    ImGui::Text("Guardian Angel Protect Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::GuardianAngelCooldown, 1.0F));
                    ImGui::Text("Guardian Angel Protection Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ProtectionDurationSeconds, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("Max Influencers: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::SpiritGuide));
                    ImGui::Text("Influencer Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::SpiritGuide));
                    ImGui::Text("Influencer Message Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::SpiritGuideCooldownSeconds, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("Max Shapeshifters: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Shapeshifter));
                    ImGui::Text("Shapeshifter Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Shapeshifter));
                    ImGui::Text("Shapeshifter Shift Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ShapeshifterCooldown, 1.0F));
                    ImGui::Text("Shapeshifter Shift Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ShapeshifterDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Phantoms: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Phantom));
                    ImGui::Text("Phantom Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Phantom));
                    ImGui::Text("Phantom Vanish Cooldown: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::PhantomCooldown, 1.0F));
                    ImGui::Text("Phantom Vanish Duration: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::PhantomDuration, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Vipers: %d", roleRates.GetRoleCount(app::RoleTypes__Enum::Viper));
                    ImGui::Text("Viper Chance: %d%", options.GetRoleOptions().GetChancePerGame(RoleTypes__Enum::Viper));
                    ImGui::Text("Viper Dissolve Time: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::ViperDissolveTime, 1.0F));
                }
                else if (options.GetGameMode() == GameModes__Enum::HideNSeek) {

                    int ImpostorId = options.GetInt(app::Int32OptionNames__Enum::ImpostorPlayerID);
                    if (ImpostorId < 0) {
                        ImGui::Text("Impostor: Round-robin");
                    }
                    else {
                        std::string ImpostorName = std::format("Selected Impostor: {}", convert_from_string(NetworkedPlayerInfo_get_PlayerName(GetPlayerDataById(ImpostorId), nullptr)));
                        ImGui::Text(const_cast<char*>(ImpostorName.c_str()));
                    }
                    ImGui::Text("Flashlight Mode: %s", (options.GetBool(app::BoolOptionNames__Enum::UseFlashlight) ? "开" : "关"));
                    ImGui::Text("Show Names: %s", (options.GetBool(app::BoolOptionNames__Enum::ShowCrewmateNames) ? "开" : "关"));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Max Vent Uses: %d", options.GetInt(app::Int32OptionNames__Enum::CrewmateVentUses));
                    ImGui::Text("Duration in Vent: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::CrewmateTimeInVent, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3) * State.dpiScale);

                    ImGui::Text("Hiding Time: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::EscapeTime, 1.0F));
                    ImGui::Text("Final Hiding Time: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::FinalEscapeTime, 1.0F));
                    ImGui::Text("Final Seeker Speed: %.2f s", options.GetFloat(app::FloatOptionNames__Enum::SeekerFinalSpeed, 1.0F));

                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);
                    ImGui::Separator();
                    ImGui::Dummy(ImVec2(3, 3)* State.dpiScale);

                    ImGui::Text("Hider Flashlight Size: % .2fx", options.GetFloat(app::FloatOptionNames__Enum::CrewmateFlashlightSize, 1.0F));
                    ImGui::Text("Seeker Flashlight Size: % .2fx", options.GetFloat(app::FloatOptionNames__Enum::ImpostorFlashlightSize, 1.0F));
                    ImGui::Text("Final Hide Seeker Map: %s", (options.GetBool(app::BoolOptionNames__Enum::SeekerFinalMap) ? "开" : "关"));
                    ImGui::Text("Final Hide Pings: %s", (options.GetBool(app::BoolOptionNames__Enum::SeekerPings) ? "开" : "关"));
                    ImGui::Text("Ping Interval: % .2f s", options.GetFloat(app::FloatOptionNames__Enum::MaxPingTime, 1.0F));
                }
            }
            else CloseOtherGroups(Groups::General);
        }
        ImGui::EndChild();
        ImGui::EndChild();
    }
}
