#include "stdafx.h"
#include "MacOS_UIController.h"

MacOS_UIController ui;

bool MacOS_UIController::initialize(MacOSPlatformDeviceHandle device,
                                    MacOSPlatformContextHandle context,
                                    MacOSPlatformColorTargetHandle colorTarget,
                                    MacOSPlatformDepthTargetHandle depthTarget,
                                    int width, int height) {
    if (width <= 0 || height <= 0) return false;
    device_ = device;
    context_ = context;
    colorTarget_ = colorTarget;
    depthTarget_ = depthTarget;
    width_ = width;
    height_ = height;
    return true;
}

void MacOS_UIController::tick() {}
void MacOS_UIController::render() {}

void MacOS_UIController::StartReloadSkinThread() {}
bool MacOS_UIController::IsReloadingSkin() { return false; }
void MacOS_UIController::CleanUpSkinReload() {}
bool MacOS_UIController::NavigateToScene(int, EUIScene, void *, EUILayer, EUIGroup) { return false; }
bool MacOS_UIController::NavigateBack(int, bool, EUIScene, EUILayer) { return false; }
void MacOS_UIController::CloseUIScenes(int, bool) {}
void MacOS_UIController::CloseAllPlayersScenes() {}
bool MacOS_UIController::IsPauseMenuDisplayed(int) { return false; }
bool MacOS_UIController::IsContainerMenuDisplayed(int) { return false; }
bool MacOS_UIController::IsIgnorePlayerJoinMenuDisplayed(int) { return false; }
bool MacOS_UIController::IsIgnoreAutosaveMenuDisplayed(int) { return false; }
void MacOS_UIController::SetIgnoreAutosaveMenuDisplayed(int, bool) {}
bool MacOS_UIController::IsSceneInStack(int, EUIScene) { return false; }
bool MacOS_UIController::GetMenuDisplayed(int) { return false; }
void MacOS_UIController::CheckMenuDisplayed() {}
void MacOS_UIController::SetTooltipText(unsigned int, unsigned int, int) {}
void MacOS_UIController::SetEnableTooltips(unsigned int, BOOL) {}
void MacOS_UIController::ShowTooltip(unsigned int, unsigned int, bool) {}
void MacOS_UIController::SetTooltips(unsigned int, int, int, int, int, int, int, int, int, int, bool) {}
void MacOS_UIController::EnableTooltip(unsigned int, unsigned int, bool) {}
void MacOS_UIController::RefreshTooltips(unsigned int) {}
void MacOS_UIController::PlayUISFX(ESoundEffect) {}
void MacOS_UIController::DisplayGamertag(unsigned int, bool) {}
void MacOS_UIController::SetSelectedItem(unsigned int, const std::wstring &) {}
void MacOS_UIController::UpdateSelectedItemPos(unsigned int) {}
void MacOS_UIController::HandleDLCMountingComplete() {}
void MacOS_UIController::HandleDLCInstalled(int) {}
void MacOS_UIController::HandleTMSDLCFileRetrieved(int) {}
void MacOS_UIController::HandleTMSBanFileRetrieved(int) {}
void MacOS_UIController::HandleInventoryUpdated(int) {}
void MacOS_UIController::HandleGameTick() {}
void MacOS_UIController::SetTutorialDescription(int, TutorialPopupInfo *) {}
void MacOS_UIController::SetTutorialVisible(int, bool) {}
bool MacOS_UIController::IsTutorialVisible(int) { return false; }
void MacOS_UIController::UpdatePlayerBasePositions() {}
void MacOS_UIController::SetEmptyQuadrantLogo(int) {}
void MacOS_UIController::HideAllGameUIElements() {}
void MacOS_UIController::ShowOtherPlayersBaseScene(unsigned int, bool) {}
void MacOS_UIController::ShowTrialTimer(bool) {}
void MacOS_UIController::SetTrialTimerLimitSecs(unsigned int) {}
void MacOS_UIController::UpdateTrialTimer(unsigned int) {}
void MacOS_UIController::ReduceTrialTimerValue() {}
void MacOS_UIController::ShowAutosaveCountdownTimer(bool) {}
void MacOS_UIController::UpdateAutosaveCountdownTimer(unsigned int) {}
void MacOS_UIController::ShowSavingMessage(unsigned int, C4JStorage::ESavingMessage) {}
bool MacOS_UIController::PressStartPlaying(unsigned int) { return false; }
void MacOS_UIController::ShowPressStart(unsigned int) {}
void MacOS_UIController::SetWinUserIndex(unsigned int) {}
void MacOS_UIController::HidePressStart() {}

void MacOS_UIController::shutdown() {
    device_ = nullptr;
    context_ = nullptr;
    colorTarget_ = nullptr;
    depthTarget_ = nullptr;
    width_ = height_ = 0;
}
