#include "stdafx.h"
#include "Windows64/4JLibs/inc/4J_Input.h"
#include "Windows64/4JLibs/inc/4J_Profile.h"
#include "Windows64/4JLibs/inc/4J_Storage.h"
#include "Common/Telemetry/TelemetryManager.h"
#include "Common/Leaderboards/LeaderboardManager.h"
#include "Common/UI/IUIScene_CraftingMenu.h"
#include "Common/UI/IUIScene_CreativeMenu.h"
#include "Common/UI/IUIScene_PauseMenu.h"
#include "Common/UI/IUIScene_TradingMenu.h"
#include "Common/UI/UIFontData.h"
#include "TilePos.h"
#include "ZonedChunkStorage.h"
#include "Exceptions.h"
#include <array>

C_4JInput InputManager;
C4JStorage StorageManager;
LeaderboardManager *LeaderboardManager::m_instance = nullptr;

bool C_4JProfile::IsSignedIn(int) { return false; }
BOOL C_4JProfile::AreXUIDSEqual(PlayerUID a, PlayerUID b) { return a == b; }
eAwardType C_4JProfile::GetAwardType(int) { return eAwardType_Achievement; }
bool C_4JProfile::CanBeAwarded(int, int) { return false; }
void C_4JProfile::Award(int, int, bool) {}
bool C_4JProfile::IsSignedInLive(int) { return false; }
bool C_4JProfile::IsGuest(int) { return false; }
UINT C_4JProfile::RequestSignInUI(bool, bool, bool, bool, bool, int (*)(LPVOID, const bool, const int), LPVOID, int) { return 0; }
UINT C_4JProfile::RequestConvertOfflineToGuestUI(int (*)(LPVOID, const bool, const int), LPVOID, int) { return 0; }
int C_4JProfile::GetLockedProfile() { return -1; }
void C_4JProfile::SetLockedProfile(int) {}
char *C_4JProfile::GetGamertag(int) { static char name[] = "Player"; return name; }
wstring C_4JProfile::GetDisplayName(int) { return L"Player"; }
bool C_4JProfile::IsFullVersion() { return true; }
bool C_4JProfile::IsSystemUIDisplayed() { return false; }
bool C_4JProfile::AllowedToPlayMultiplayer(int) { return false; }
void C_4JProfile::SetPrimaryPad(int) {}
bool C_4JProfile::QuerySigninStatus() { return false; }
void C_4JProfile::SetCurrentGameActivity(int, int, bool) {}
void C_4JProfile::AllowedPlayerCreatedContent(int, bool, BOOL *allAllowed, BOOL *friendsAllowed) { if (allAllowed) *allAllowed = FALSE; if (friendsAllowed) *friendsAllowed = FALSE; }
void C_4JProfile::Tick() {}
void C_4JProfile::GetXUID(int, PlayerUID *uid, bool) { if (uid) *uid = 0; }
void C_4JProfile::WriteToProfile(int, bool, bool) {}
void *C_4JProfile::GetGameDefinedProfileData(int) { static std::array<unsigned char, 64 * 1024> profileData{}; return profileData.data(); }

void C_4JInput::Tick() {}
bool C_4JInput::ButtonDown(int, unsigned char) { return false; }
bool C_4JInput::ButtonPressed(int, unsigned char) { return false; }
bool C_4JInput::IsPadConnected(int) { return false; }
unsigned char C_4JInput::GetJoypadMapVal(int) { return 0; }
unsigned int C_4JInput::GetGameJoypadMaps(unsigned char, unsigned char) { return 0; }
float C_4JInput::GetJoypadStick_LX(int, bool) { return 0.0f; }
float C_4JInput::GetJoypadStick_LY(int, bool) { return 0.0f; }
float C_4JInput::GetJoypadStick_RX(int, bool) { return 0.0f; }
float C_4JInput::GetJoypadStick_RY(int, bool) { return 0.0f; }
unsigned int C_4JInput::GetValue(int, unsigned char, bool) { return 0; }
FLOAT C_4JInput::GetIdleSeconds(int) { return 0.0f; }

C4JStorage::C4JStorage() = default;
void C4JStorage::Tick() {}
C4JStorage::ESaveGameState C4JStorage::DoesSaveExist(bool *exists) { if (exists) *exists = false; return C4JStorage::ESaveGame_Idle; }
bool C4JStorage::GetSaveUniqueNumber(INT *value) { if (value) *value = 0; return false; }
unsigned int C4JStorage::GetSaveSize() { return 0; }
void C4JStorage::GetSaveData(void *data, unsigned int *bytes) { if (data) std::memset(data, 0, bytes ? *bytes : 0); if (bytes) *bytes = 0; }
PVOID C4JStorage::AllocateSaveData(unsigned int bytes) { return bytes ? std::malloc(bytes) : nullptr; }
DWORD C4JStorage::MountInstalledDLC(int, DWORD, int (*)(LPVOID, int, DWORD, DWORD), LPVOID, LPCSTR) { return 0; }
DWORD C4JStorage::UnmountInstalledDLC(LPCSTR) { return 0; }
bool C4JStorage::GetSaveDisabled() { return true; }
bool C4JStorage::GetSaveUniqueFilename(char *name) { if (name) name[0] = '\0'; return false; }

DWORD XEnableGuestSignin(BOOL) { return 0; }
void XMemCpy(void *destination, const void *source, size_t size) { std::memcpy(destination, source, size); }

#include "../Minecraft.World/x64headers/extraX64.h"
HRESULT XMemCompress(XMEMCOMPRESSION_CONTEXT, void *, SIZE_T *, const void *, SIZE_T) { return static_cast<HRESULT>(-1); }
HRESULT XMemDecompress(XMEMDECOMPRESSION_CONTEXT, void *, SIZE_T *, const void *, SIZE_T) { return static_cast<HRESULT>(-1); }
HRESULT XMemCreateCompressionContext(XMEMCODEC_TYPE, const void *, DWORD, XMEMCOMPRESSION_CONTEXT *context) { if (context) *context = nullptr; return static_cast<HRESULT>(-1); }
HRESULT XMemCreateDecompressionContext(XMEMCODEC_TYPE, const void *, DWORD, XMEMDECOMPRESSION_CONTEXT *context) { if (context) *context = nullptr; return static_cast<HRESULT>(-1); }
void XMemDestroyCompressionContext(XMEMCOMPRESSION_CONTEXT) {}
void XMemDestroyDecompressionContext(XMEMDECOMPRESSION_CONTEXT) {}
void XMemSet128(void *destination, int value, unsigned long size) { if (destination) std::memset(destination, value, size); }
void *XPhysicalAlloc(unsigned long size, unsigned long, unsigned long, unsigned int) { return std::malloc(size); }
void XPhysicalFree(void *memory) { std::free(memory); }
RuntimeException::RuntimeException(const wstring &) {}
DWORD MinecraftDynamicConfigurations::GetTrialTime() { return DYNAMIC_CONFIG_DEFAULT_TRIAL_TIME; }
bool IUIScene_CraftingMenu::isItemSelected(int) { return false; }
void IUIScene_CreativeMenu::staticCtor() {}
void IUIScene_PauseMenu::_ExitWorld(LPVOID) {}
shared_ptr<Merchant> IUIScene_TradingMenu::getMerchant() { return shared_ptr<Merchant>(); }
unsigned short SFontData::Codepoints[FONTSIZE] = {};
const int ZonedChunkStorage::BIT_TERRAIN_POPULATED = 1;
const int ZonedChunkStorage::CHUNKS_PER_ZONE_BITS = 5;
const int ZonedChunkStorage::CHUNKS_PER_ZONE = 1 << ZonedChunkStorage::CHUNKS_PER_ZONE_BITS;
const int ZonedChunkStorage::CHUNK_WIDTH = 16;
const int ZonedChunkStorage::CHUNK_HEADER_SIZE = 256;
const int ZonedChunkStorage::CHUNK_SIZE = 16 * 16 * 128;
const int ZonedChunkStorage::CHUNK_LAYERS = 3;
const int ZonedChunkStorage::CHUNK_SIZE_BYTES = ZonedChunkStorage::CHUNK_SIZE * ZonedChunkStorage::CHUNK_LAYERS + ZonedChunkStorage::CHUNK_HEADER_SIZE;
const ByteOrder ZonedChunkStorage::BYTEORDER = BIGENDIAN;
