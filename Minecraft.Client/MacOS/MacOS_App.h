#pragma once

#include <string>
#include <vector>
#include <cstdarg>
#include "Common/DLC/DLCManager.h"
#include "Common/GameRules/GameRuleManager.h"
#include "MacOS_ShutdownManager.h"


class MacOSApp {
public:
    DLCManager m_dlcManager;
    GameRuleManager m_gameRules;
    std::vector<std::wstring> vSkinNames;
    std::vector<FEATURE_DATA *> m_vTerrainFeatures;
    bool IsFileInMemoryTextures(const std::wstring &) const { return false; }
    void GetMemFileDetails(const std::wstring &, unsigned char **data, unsigned int *size) const {
        if (data) *data = nullptr;
        if (size) *size = 0;
    }
    void SetGameStarted(bool) {}
    void SetUniqueMapName(char *) {}
    void SetRequiredTexturePackID(unsigned int) {}
    void SetTrialTimerStart() {}
    void setLevelGenerationOptions(LevelGenerationOptions *) {}
    LevelGenerationOptions *getLevelGenerationOptions() { return nullptr; }
    void SetRichPresenceContext(int, int) {}
    void SetGameMode(eGameMode) {}
    void SetGameHostOption(eGameHostOption, unsigned int) {}
    void SetGameHostOption(unsigned int &, eGameHostOption, unsigned int) {}
    unsigned int GetGameHostOption(eGameHostOption) const { return 0; }
    unsigned int GetGameHostOption(unsigned int, eGameHostOption) const { return 0; }
    eXuiServerAction GetXuiServerAction(int) const { return eXuiServerAction_Idle; }
    void SetXuiServerAction(int, eXuiServerAction, void * = nullptr) {}
    void *GetXuiServerActionParam(int) const { return nullptr; }
    void EnterSaveNotificationSection() {}
    void LeaveSaveNotificationSection() {}
    DisconnectPacket::eDisconnectReason GetDisconnectReason() const { return DisconnectPacket::eDisconnect_None; }
    bool GetChangingSessionType() const { return false; }
    void SetChangingSessionType(bool) {}
    void SetReallyChangingSessionType(bool) {}
    bool CanRecordStatsAndAchievements() const { return false; }
    void SetRichPresenceContext(int, int, int) {}
    template <typename... Args> bool LoadSignEntryMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadContainerMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadCrafting3x3Menu(Args &&...) { return false; }
    template <typename... Args> bool LoadEnchantingMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadRepairingMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadFurnaceMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadBrewingStandMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadTrapMenu(Args &&...) { return false; }
    template <typename... Args> bool LoadTradingMenu(Args &&...) { return false; }
    template <typename... Args> void ProcessInvite(Args &&...) {}
    template <typename... Args> void StartInstallDLCProcess(Args &&...) {}
    template <typename... Args> void AddMemoryTextureFile(Args &&...) {}
    void SetAdditionalSkinBoxes(DWORD, SKIN_BOX *, DWORD) {}
    template <typename T> std::vector<ModelPart *> *SetAdditionalSkinBoxes(DWORD, T *) { return nullptr; }
    std::vector<ModelPart *> *GetAdditionalModelParts(DWORD) { return nullptr; }
    template <typename... Args> void SetAnimOverrideBitmask(Args &&...) {}
    unsigned int GetAnimOverrideBitmask(DWORD) const { return 0; }
    std::vector<SKIN_BOX *> *GetAdditionalSkinBoxes(DWORD) { return nullptr; }
    std::wstring GetPlayerSkinName(int) const { return L""; }
    std::wstring GetPlayerCapeName(int) const { return L""; }
    MOJANG_DATA *GetMojangDataForXuid(PlayerUID) { return nullptr; }
    unsigned long long getAppTime() const {
        using clock = std::chrono::steady_clock;
        return static_cast<unsigned long long>(std::chrono::duration_cast<std::chrono::milliseconds>(clock::now().time_since_epoch()).count());
    }
    void ReadBannedList(int, eTMSAction = static_cast<eTMSAction>(0), bool = false) {}
    DWORD GetPlayerSkinId(int) const { return 0; }
    DWORD GetPlayerCapeId(int) const { return 0; }
    void UpdatePlayerInfo(BYTE, SHORT, unsigned int) {}
    DWORD GetPlayerPrivileges(BYTE) const { return 0; }
    LPCWSTR GetGameRulesString(const std::wstring &) const { return L""; }
    void SetSpecialTutorialCompletionFlag(int, int) {}
    void SetGlobalXuiAction(eXuiAction) {}
    std::wstring getEntityName(eINSTANCEOF) const { return std::wstring(); }
    bool GetTMSGlobalFileListRead() const { return false; }
    void SetTMSAction(int, eTMSAction) {}
    bool GetMobsDontAttackEnabled() const { return false; }
    bool GetMobsDontTickEnabled() const { return false; }
    bool GetResetNether() const { return false; }
    bool GetFreezePlayers() const { return false; }
    int GetHTMLColour(eMinecraftColour) const { return 0xFFFFFF; }
    LevelRuleset *getGameRuleDefinitions() { return nullptr; }
    int getArchiveFileSize(const std::wstring &) const { return 0; }
    std::wstring getFilePath(DWORD, std::wstring, bool) const { return std::wstring(); }
    void getLocale(std::vector<std::wstring> &locales) const { locales.clear(); }
    bool GetTerrainFeaturePosition(int, int *x, int *z) const { if (x) *x = 0; if (z) *z = 0; return false; }
    void AddTerrainFeaturePosition(int, int, int) {}
    bool GetDLCFullOfferIDForSkinID(const std::wstring &, ULONGLONG *offer) const { if (offer) *offer = 0; return false; }
    void processSchematics(void *) {}
    void processSchematicsLighting(void *) {}
    template <typename... Args> bool AlreadySeenCreditText(Args &&...) const { return false; }
    template <typename... Args> void AddCreditText(Args &&...) {}
    template <typename... Args> int CreateImageTextData(Args &&...) { return 0; }
    bool hasArchiveFile(const std::wstring &) const { return false; }
    byteArray getArchiveFile(const std::wstring &) const { return byteArray(); }
    int GetGameSettings(int, int) const { return 0; }
    int GetGameSettings(int) const { return 0; }
    unsigned int GetGameSettingsDebugMask() const { return 0; }
    unsigned int GetGameSettingsDebugMask(int) const { return 0; }
    unsigned int GetGameHostOption(int) const { return 0; }
    int GetLocalPlayerCount() const { return 1; }
    bool isXuidDeadmau5(unsigned long long) const { return false; }
    const wchar_t *GetString(int) const { return L""; }
    int GetXuiAction(int) const { return 0; }
    int GetOpacityTimer() const { return 0; }
    void FatalLoadError() const {}
    void SetDisconnectReason(DisconnectPacket::eDisconnectReason) {}
    bool GetGameStarted() const { return false; }
    bool GetTutorialMode() const { return false; }
    bool AutosaveDue() const { return false; }
    unsigned int SecondsToAutosave() const { return 0; }
    bool GetBanListCheck(int) const { return false; }
    void SetBanListCheck(int, bool) {}
    bool DLCInstallProcessCompleted() const { return false; }
    bool DLCInstallPending() const { return false; }
    bool IsLocalMultiplayerAvailable() const { return false; }
    bool GetUseDPadForDebug() const { return false; }
    void SetOpacityTimer(int) {}
    void SetAction(int, int, void * = nullptr) {}
    void *GetStringTable() const { return nullptr; }
    template <typename... Args> void RequestPlatformAction(Args &&...) {}
    void HandleButtonPresses() {}
    void CaptureSaveThumbnail() {}
    bool IsAppPaused() const { return false; }
    void TickOpacityTimer(int) {}
    template <typename T> bool LoadInventoryMenu(int, T, bool = false) { return false; }
    template <typename T> bool LoadCreativeMenu(int, T, bool = false) { return false; }
    template <typename T> bool LoadCrafting2x2Menu(int, T) { return false; }
    DWORD getSkinIdFromPath(const std::wstring &) const { return 0; }
    std::wstring getSkinPathFromId(DWORD) const { return std::wstring(); }
    bool DefaultCapeExists() const { return false; }
    bool isXuidNotch(PlayerUID) const { return false; }
    void SetGameSettingsDebugMask(int, unsigned int) {}
    unsigned int GetGameSettingsDebugMask(int, bool) const { return 0; }
    void loadDefaultGameRules() {}
    void SetTutorialMode(bool) {}
    bool DebugSettingsOn() const { return false; }
    void DebugPrintf(const char *, ...) const {}
};

extern MacOSApp app;
