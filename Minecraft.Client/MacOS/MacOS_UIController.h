#pragma once

#include "PlatformGraphics.h"
#include "Common/UI/IUIController.h"
#include "Common/UI/UIStructs.h"

// Early macOS UI entry point. It deliberately has no dependency on the
// Windows ConsoleUIController or the D3D11 GDraw adapter.
class MacOS_UIController : public IUIController {
public:
    bool initialize(MacOSPlatformDeviceHandle device,
                    MacOSPlatformContextHandle context,
                    MacOSPlatformColorTargetHandle colorTarget,
                    MacOSPlatformDepthTargetHandle depthTarget,
                    int width, int height);
    void tick();
    void render();
    void shutdown();

    UIScene *GetTopScene(int, EUILayer) { return nullptr; }
    void ReloadSkin() {}
    void StartReloadSkinThread() override;
    bool IsReloadingSkin() override;
    void CleanUpSkinReload() override;
    bool NavigateToScene(int, EUIScene, void * = nullptr, EUILayer = eUILayer_Scene, EUIGroup = eUIGroup_PAD) override;
    bool NavigateBack(int, bool = false, EUIScene = eUIScene_COUNT, EUILayer = eUILayer_COUNT) override;
    void CloseUIScenes(int, bool = false) override;
    void CloseAllPlayersScenes() override;
    bool IsPauseMenuDisplayed(int) override;
    bool IsContainerMenuDisplayed(int) override;
    bool IsIgnorePlayerJoinMenuDisplayed(int) override;
    bool IsIgnoreAutosaveMenuDisplayed(int) override;
    void SetIgnoreAutosaveMenuDisplayed(int, bool) override;
    bool IsSceneInStack(int, EUIScene) override;
    bool GetMenuDisplayed(int) override;
    void CheckMenuDisplayed() override;
    void SetTooltipText(unsigned int, unsigned int, int) override;
    void SetEnableTooltips(unsigned int, BOOL) override;
    void ShowTooltip(unsigned int, unsigned int, bool) override;
    void SetTooltips(unsigned int, int, int = -1, int = -1, int = -1, int = -1, int = -1, int = -1, int = -1, int = -1, bool = false) override;
    void EnableTooltip(unsigned int, unsigned int, bool) override;
    void RefreshTooltips(unsigned int) override;
    void PlayUISFX(ESoundEffect) override;
    void DisplayGamertag(unsigned int, bool) override;
    void SetSelectedItem(unsigned int, const std::wstring &) override;
    void UpdateSelectedItemPos(unsigned int) override;
    void HandleDLCMountingComplete() override;
    void HandleDLCInstalled(int) override;
    void HandleTMSDLCFileRetrieved(int) override;
    void HandleTMSBanFileRetrieved(int) override;
    void HandleInventoryUpdated(int) override;
    void HandleGameTick() override;
    void SetTutorialDescription(int, TutorialPopupInfo *) override;
    void SetTutorial(int, Tutorial *) {}
    void RemoveInteractSceneReference(int, UIScene *) {}
    void SetTutorialVisible(int, bool) override;
    bool IsTutorialVisible(int) override;
    void UpdatePlayerBasePositions() override;
    void SetEmptyQuadrantLogo(int) override;
    void HideAllGameUIElements() override;
    void ShowOtherPlayersBaseScene(unsigned int, bool) override;
    void ShowTrialTimer(bool) override;
    void SetTrialTimerLimitSecs(unsigned int) override;
    void UpdateTrialTimer(unsigned int) override;
    void ReduceTrialTimerValue() override;
    void ShowAutosaveCountdownTimer(bool) override;
    void UpdateAutosaveCountdownTimer(unsigned int) override;
    void ShowSavingMessage(unsigned int, C4JStorage::ESavingMessage) override;
    bool PressStartPlaying(unsigned int) override;
    void ShowPressStart(unsigned int) override;
    void SetWinUserIndex(unsigned int) override;
    void HidePressStart();
    template <typename... Args> C4JStorage::EMessageResult RequestMessageBox(Args &&...) { return C4JStorage::EMessage_Undefined; }
    template <typename... Args> void RequestUGCMessageBox(Args &&...) {}

private:
    MacOSPlatformDeviceHandle device_ = nullptr;
    MacOSPlatformContextHandle context_ = nullptr;
    MacOSPlatformColorTargetHandle colorTarget_ = nullptr;
    MacOSPlatformDepthTargetHandle depthTarget_ = nullptr;
    int width_ = 0;
    int height_ = 0;
};

extern MacOS_UIController ui;
