#pragma once

// Compatibility spellings used by the legacy shared sources. Keep these out
// of the Windows build, where the compiler already provides the native types.
#if defined(__APPLE__) && !defined(_MSC_VER)
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <cfloat>
#include <pthread.h>
#include <chrono>
#include <ctime>
#include <codecvt>
#include <fcntl.h>
#include <locale>
#include <sys/stat.h>
#include <sys/mman.h>
#include <glob.h>
#include <dirent.h>
#include <unistd.h>
#ifndef __int64
#define __int64 long long
#endif
#ifndef WINAPI
#define WINAPI
#endif
#ifndef __int32
#define __int32 int
#endif
using BYTE = std::uint8_t;
using S32 = std::int32_t;
using U32 = std::uint32_t;
using rrbool = std::int32_t;
using __uint64 = std::uint64_t;
using PBYTE = BYTE *;
using DWORD = std::uint32_t;
using LPDWORD = DWORD *;
using WORD = std::uint16_t;
using SHORT = std::int16_t;
using UINT = unsigned int;
using CHAR = char;
using WCHAR = wchar_t;
using LPBYTE = BYTE *;
using LPSTR = char *;
using LPCSTR = const char *;
using ULONGLONG = std::uint64_t;
using ULONG_PTR = std::uintptr_t;
using SIZE_T = std::size_t;
using HRESULT = std::int32_t;
using LONG = std::int32_t;
using PLONG = LONG *;
using LONG64 = std::int64_t;
using LONGLONG = std::int64_t;
using BOOL = bool;
using boolean = bool;
#ifndef TRUE
#define TRUE 1
#define FALSE 0
#endif
using LPCWSTR = const wchar_t *;
using LPWSTR = wchar_t *;
using LPVOID = void *;
using LPCVOID = const void *;
using PVOID = void *;
using INT = int;
using HANDLE = void *;
using VOID = void;
#ifndef MAX_CREDIT_STRINGS
#define MAX_CREDIT_STRINGS 100
#endif
#ifndef RADLINK
#define RADLINK
#endif
#ifndef CONST
#define CONST const
#endif
struct LARGE_INTEGER { union { std::int64_t QuadPart; struct { DWORD LowPart; LONG HighPart; }; }; };
inline BOOL QueryPerformanceCounter(LARGE_INTEGER *value) {
    value->QuadPart = std::chrono::duration_cast<std::chrono::nanoseconds>(
        std::chrono::steady_clock::now().time_since_epoch()).count();
    return 1;
}
inline BOOL QueryPerformanceFrequency(LARGE_INTEGER *value) { value->QuadPart = 1000000000; return 1; }
using FLOAT = float;
using D3DPRIMITIVETYPE = std::uint32_t;
using F32 = float;
using HMSOUNDBANK = void *;
using HDIGDRIVER = void *;
using HSTREAM = void *;
struct FILETIME { union { DWORD low; DWORD dwLowDateTime; }; union { DWORD high; DWORD dwHighDateTime; }; };
struct ULARGE_INTEGER { union { std::uint64_t QuadPart; struct { DWORD LowPart; DWORD HighPart; }; }; };
struct SYSTEMTIME { WORD wYear, wMonth, wDayOfWeek, wDay, wHour, wMinute, wSecond, wMilliseconds; };
#ifndef MEM_RESERVE
#define MEM_RESERVE 0x2000
#define MEM_COMMIT 0x1000
#define MEM_DECOMMIT 0x4000
#endif
#ifndef FILE_FLAG_RANDOM_ACCESS
#define FILE_FLAG_RANDOM_ACCESS 0x10000000
#endif
#ifndef RESERVE_ALLOCATION
#define RESERVE_ALLOCATION MEM_RESERVE
#endif
struct MEMORYSTATUS { DWORD dwLength; DWORD dwMemoryLoad; SIZE_T dwTotalPhys, dwAvailPhys, dwTotalPageFile, dwAvailPageFile, dwTotalVirtual, dwAvailVirtual; };
inline void GlobalMemoryStatus(MEMORYSTATUS *status) { if (status) { status->dwMemoryLoad = 0; status->dwAvailPhys = 0; status->dwAvailVirtual = 0; } }
inline void *VirtualAlloc(void *address, SIZE_T size, DWORD allocationType, DWORD) {
    if (allocationType & MEM_RESERVE) {
        const int protection = (allocationType & MEM_COMMIT) ? (PROT_READ | PROT_WRITE) : PROT_NONE;
        void *memory = mmap(address, size, protection, MAP_PRIVATE | MAP_ANON, -1, 0);
        return memory == MAP_FAILED ? nullptr : memory;
    }
    if ((allocationType & MEM_COMMIT) && address && mprotect(address, size, PROT_READ | PROT_WRITE) == 0) return address;
    return nullptr;
}
inline BOOL VirtualFree(void *address, SIZE_T size, DWORD freeType) {
    if (!address) return FALSE;
    if (freeType == MEM_DECOMMIT) {
        if (mprotect(address, size, PROT_NONE) != 0) return FALSE;
#ifdef MADV_DONTNEED
        madvise(address, size, MADV_DONTNEED);
#endif
        return TRUE;
    }
    return munmap(address, size) == 0;
}
inline void GetSystemTime(SYSTEMTIME *value) {
    if (!value) return;
    const std::time_t now = std::time(nullptr);
    std::tm utc{};
    gmtime_r(&now, &utc);
    value->wYear = static_cast<WORD>(utc.tm_year + 1900);
    value->wMonth = static_cast<WORD>(utc.tm_mon + 1);
    value->wDayOfWeek = static_cast<WORD>(utc.tm_wday);
    value->wDay = static_cast<WORD>(utc.tm_mday);
    value->wHour = static_cast<WORD>(utc.tm_hour);
    value->wMinute = static_cast<WORD>(utc.tm_min);
    value->wSecond = static_cast<WORD>(utc.tm_sec);
    value->wMilliseconds = 0;
}
inline BOOL SystemTimeToFileTime(const SYSTEMTIME *value, FILETIME *result) {
    if (!value || !result) return 0;
    std::tm utc{};
    utc.tm_year = static_cast<int>(value->wYear) - 1900;
    utc.tm_mon = static_cast<int>(value->wMonth) - 1;
    utc.tm_mday = static_cast<int>(value->wDay);
    utc.tm_hour = static_cast<int>(value->wHour);
    utc.tm_min = static_cast<int>(value->wMinute);
    utc.tm_sec = static_cast<int>(value->wSecond);
    const std::uint64_t ticks = (static_cast<std::uint64_t>(timegm(&utc)) + 11644473600ULL) * 10000000ULL + static_cast<std::uint64_t>(value->wMilliseconds) * 10000ULL;
    result->dwLowDateTime = static_cast<DWORD>(ticks);
    result->dwHighDateTime = static_cast<DWORD>(ticks >> 32);
    return 1;
}
inline BOOL FileTimeToSystemTime(const FILETIME *value, SYSTEMTIME *result) {
    if (!value || !result) return 0;
    const std::uint64_t ticks = (static_cast<std::uint64_t>(value->dwHighDateTime) << 32) | value->dwLowDateTime;
    const std::time_t seconds = static_cast<std::time_t>(ticks / 10000000ULL) - 11644473600LL;
    std::tm utc{};
    gmtime_r(&seconds, &utc);
    result->wYear = static_cast<WORD>(utc.tm_year + 1900);
    result->wMonth = static_cast<WORD>(utc.tm_mon + 1);
    result->wDayOfWeek = static_cast<WORD>(utc.tm_wday);
    result->wDay = static_cast<WORD>(utc.tm_mday);
    result->wHour = static_cast<WORD>(utc.tm_hour);
    result->wMinute = static_cast<WORD>(utc.tm_min);
    result->wSecond = static_cast<WORD>(utc.tm_sec);
    result->wMilliseconds = static_cast<WORD>((ticks / 10000ULL) % 1000ULL);
    return 1;
}
inline void *GetModuleHandle(const char *) { return nullptr; }
inline void OutputDebugStringW(const wchar_t *) {}
inline wchar_t *_itow(int value, wchar_t *buffer, int radix) {
    const wchar_t *digits = L"0123456789abcdefghijklmnopqrstuvwxyz";
    unsigned int n = value < 0 ? static_cast<unsigned int>(-static_cast<long long>(value)) : static_cast<unsigned int>(value);
    wchar_t reversed[40]; int count = 0; do { reversed[count++] = digits[n % static_cast<unsigned int>(radix)]; n /= static_cast<unsigned int>(radix); } while (n && count < 39);
    int out = 0; if (value < 0 && radix == 10) buffer[out++] = L'-'; while (count) buffer[out++] = reversed[--count]; buffer[out] = 0; return buffer;
}
inline void Sleep(DWORD) {}
inline LONG64 InterlockedCompareExchangeRelease64(volatile LONG64 *destination, LONG64 exchange, LONG64 comparand) {
    LONG64 expected = comparand;
    __atomic_compare_exchange_n(destination, &expected, exchange, false, __ATOMIC_RELEASE, __ATOMIC_RELAXED);
    return expected;
}
inline DWORD GetTickCount() { return static_cast<DWORD>(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count());}
struct ID3D11Device;
struct ID3D11DeviceContext;
struct ID3D11Buffer;
struct ID3D11RenderTargetView;
struct ID3D11DepthStencilView;
struct ID3D11ShaderResourceView;
struct IDXGISwapChain;
struct D3D11_RECT { LONG left, top, right, bottom; };
#define ZeroMemory(p, n) std::memset((p), 0, (n))
constexpr DWORD THREAD_PRIORITY_ABOVE_NORMAL = 1;
constexpr DWORD WAIT_TIMEOUT = 258;
constexpr DWORD WAIT_OBJECT_0 = 0;
constexpr int D3D11_BLEND_SRC_ALPHA = 1;
constexpr int D3D11_BLEND_INV_SRC_ALPHA = 2;
constexpr int D3D11_BLEND_ONE = 3;
constexpr int D3D11_BLEND_ZERO = 4;
constexpr int D3D11_BLEND_DEST_ALPHA = 5;
constexpr int D3D11_BLEND_SRC_COLOR = 6;
constexpr int D3D11_BLEND_DEST_COLOR = 7;
constexpr int D3D11_BLEND_INV_DEST_COLOR = 8;
constexpr int D3D11_BLEND_INV_SRC_COLOR = 9;
constexpr int D3D11_BLEND_BLEND_FACTOR = 10;
constexpr int D3D11_BLEND_INV_BLEND_FACTOR = 11;
constexpr int D3D11_COMPARISON_GREATER = 1;
constexpr int D3D11_COMPARISON_EQUAL = 2;
constexpr int D3D11_COMPARISON_LESS_EQUAL = 3;
constexpr int D3D11_COMPARISON_GREATER_EQUAL = 4;
constexpr int D3D11_COMPARISON_ALWAYS = 5;
constexpr HRESULT S_OK = 0;
constexpr ULONG_PTR MAXULONG_PTR = ~static_cast<ULONG_PTR>(0);
constexpr DWORD PAGE_READWRITE = 0x04;
constexpr DWORD MEM_LARGE_PAGES = 0x20000000;
constexpr DWORD GENERIC_READ = 1;
constexpr DWORD GENERIC_WRITE = 2;
constexpr DWORD OPEN_EXISTING = 3;
constexpr DWORD OPEN_ALWAYS = 4;
constexpr DWORD FILE_FLAG_SEQUENTIAL_SCAN = 0x08000000;
constexpr DWORD ERROR_IO_PENDING = 997;
constexpr DWORD FILE_ATTRIBUTE_NORMAL = 0x80;
constexpr DWORD FILE_BEGIN = 0;
constexpr DWORD FILE_CURRENT = 1;
constexpr DWORD FILE_END = 2;
constexpr DWORD INVALID_SET_FILE_POINTER = 0xffffffffu;
#define INVALID_HANDLE_VALUE reinterpret_cast<HANDLE>(static_cast<intptr_t>(-1))
inline HANDLE MacOpenFile(const char *path, DWORD access, DWORD disposition) {
    int flags = (access & GENERIC_WRITE) ? ((access & GENERIC_READ) ? O_RDWR : O_WRONLY) : O_RDONLY;
    if (disposition == OPEN_ALWAYS) flags |= O_CREAT;
    int fd = open(path, flags, 0666);
    return fd < 0 ? INVALID_HANDLE_VALUE : reinterpret_cast<HANDLE>(static_cast<intptr_t>(fd));
}
inline HANDLE CreateFile(const char *path, DWORD access, DWORD, void *, DWORD disposition, DWORD, void *) {
    return MacOpenFile(path, access, disposition);
}
inline HANDLE CreateFile(const wchar_t *path, DWORD access, DWORD, void *, DWORD disposition, DWORD, void *) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> convert;
    const auto utf8 = convert.to_bytes(path);
    return MacOpenFile(utf8.c_str(), access, disposition);
}
inline DWORD SetFilePointer(HANDLE file, LONG distance, LONG *high, DWORD method) {
    const off_t offset = static_cast<off_t>(distance) + (high ? (static_cast<off_t>(*high) << 32) : 0);
    const int whence = method == FILE_BEGIN ? SEEK_SET : method == FILE_END ? SEEK_END : SEEK_CUR;
    const off_t result = lseek(static_cast<int>(reinterpret_cast<intptr_t>(file)), offset, whence);
    return result < 0 || result > 0xffffffff ? INVALID_SET_FILE_POINTER : static_cast<DWORD>(result);
}
inline BOOL ReadFile(HANDLE file, void *buffer, DWORD bytes, LPDWORD readBytes, void *) {
    const ssize_t result = read(static_cast<int>(reinterpret_cast<intptr_t>(file)), buffer, bytes);
    if (readBytes) *readBytes = result < 0 ? 0 : static_cast<DWORD>(result);
    return result >= 0;
}
inline BOOL WriteFile(HANDLE file, const void *buffer, DWORD bytes, LPDWORD writtenBytes, void *) {
    const ssize_t result = write(static_cast<int>(reinterpret_cast<intptr_t>(file)), buffer, bytes);
    if (writtenBytes) *writtenBytes = result < 0 ? 0 : static_cast<DWORD>(result);
    return result >= 0;
}
inline BOOL CloseHandle(HANDLE file) { return close(static_cast<int>(reinterpret_cast<intptr_t>(file))) == 0; }
inline DWORD GetLastError() { return static_cast<DWORD>(errno); }
inline DWORD GetFileSize(HANDLE file, LPDWORD high) {
    struct stat info{};
    if (fstat(static_cast<int>(reinterpret_cast<intptr_t>(file)), &info) != 0) return INVALID_SET_FILE_POINTER;
    if (high) *high = static_cast<DWORD>(static_cast<std::uint64_t>(info.st_size) >> 32);
    return static_cast<DWORD>(info.st_size);
}

#ifndef MAX_PATH
#define MAX_PATH 260
#endif
constexpr DWORD FILE_ATTRIBUTE_DIRECTORY = 0x10;
constexpr DWORD FILE_ATTRIBUTE_ARCHIVE = 0x20;
constexpr DWORD FILE_ATTRIBUTE_READONLY = 0x1;
constexpr DWORD FILE_ATTRIBUTE_INVALID = 0xffffffffu;
constexpr DWORD GetFileExInfoStandard = 0;
struct WIN32_FIND_DATA { DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime; DWORD nFileSizeHigh, nFileSizeLow; DWORD dwReserved0, dwReserved1; CHAR cFileName[MAX_PATH]; CHAR cAlternateFileName[14]; };
struct WIN32_FILE_ATTRIBUTE_DATA { DWORD dwFileAttributes; FILETIME ftCreationTime, ftLastAccessTime, ftLastWriteTime; DWORD nFileSizeHigh, nFileSizeLow; };
inline std::string MacPathUtf8(const char *path) { return path ? std::string(path) : std::string(); }
inline std::string MacPathUtf8(const wchar_t *path) { if (!path) return {}; std::wstring_convert<std::codecvt_utf8<wchar_t>> convert; return convert.to_bytes(path); }
inline DWORD MacAttributes(const std::string &path, WIN32_FIND_DATA *data = nullptr) {
    struct stat info{};
    if (stat(path.c_str(), &info) != 0) return FILE_ATTRIBUTE_INVALID;
    DWORD attributes = S_ISDIR(info.st_mode) ? FILE_ATTRIBUTE_DIRECTORY : FILE_ATTRIBUTE_ARCHIVE;
    if (!(info.st_mode & S_IWUSR)) attributes |= FILE_ATTRIBUTE_READONLY;
    if (data) {
        data->dwFileAttributes = attributes;
        data->nFileSizeHigh = static_cast<DWORD>(static_cast<std::uint64_t>(info.st_size) >> 32);
        data->nFileSizeLow = static_cast<DWORD>(info.st_size);
        const std::string base = path.substr(path.find_last_of('/') == std::string::npos ? 0 : path.find_last_of('/') + 1);
        std::strncpy(data->cFileName, base.c_str(), MAX_PATH - 1);
        data->cFileName[MAX_PATH - 1] = 0;
    }
    return attributes;
}
inline BOOL DeleteFile(const char *path) { return unlink(path) == 0; }
inline BOOL DeleteFile(const wchar_t *path) { return unlink(MacPathUtf8(path).c_str()) == 0; }
inline BOOL CreateDirectory(const char *path, void *) { return mkdir(path, 0777) == 0; }
inline BOOL CreateDirectory(const wchar_t *path, void *) { return mkdir(MacPathUtf8(path).c_str(), 0777) == 0; }
inline DWORD GetFileAttributes(const char *path) { return MacAttributes(path); }
inline DWORD GetFileAttributes(const wchar_t *path) { return MacAttributes(MacPathUtf8(path)); }
inline BOOL MoveFile(const char *from, const char *to) { return rename(from, to) == 0; }
inline BOOL MoveFile(const wchar_t *from, const wchar_t *to) { return rename(MacPathUtf8(from).c_str(), MacPathUtf8(to).c_str()) == 0; }
inline BOOL GetFileAttributesEx(const char *path, DWORD, WIN32_FILE_ATTRIBUTE_DATA *data) {
    WIN32_FIND_DATA find{}; const DWORD attrs = MacAttributes(path, &find); if (attrs == FILE_ATTRIBUTE_INVALID) return FALSE;
    data->dwFileAttributes = attrs; data->nFileSizeHigh = find.nFileSizeHigh; data->nFileSizeLow = find.nFileSizeLow; return TRUE;
}
inline BOOL GetFileAttributesEx(const wchar_t *path, DWORD type, WIN32_FILE_ATTRIBUTE_DATA *data) { return GetFileAttributesEx(MacPathUtf8(path).c_str(), type, data); }
struct MacFindHandle { glob_t *matches; std::size_t index; };
inline BOOL MacFindNext(MacFindHandle *handle, WIN32_FIND_DATA *data) {
    if (!handle || !data || handle->index >= handle->matches->gl_pathc) return FALSE;
    std::memset(data, 0, sizeof(*data)); MacAttributes(handle->matches->gl_pathv[handle->index++], data); return TRUE;
}
inline HANDLE FindFirstFile(const char *pattern, WIN32_FIND_DATA *data) {
    auto *handle = new MacFindHandle{static_cast<glob_t *>(std::calloc(1, sizeof(glob_t))), 0};
    if (glob(pattern, 0, nullptr, handle->matches) != 0 || !MacFindNext(handle, data)) { globfree(handle->matches); std::free(handle->matches); delete handle; return INVALID_HANDLE_VALUE; }
    return handle;
}
inline HANDLE FindFirstFile(const wchar_t *pattern, WIN32_FIND_DATA *data) { return FindFirstFile(MacPathUtf8(pattern).c_str(), data); }
inline BOOL FindNextFile(HANDLE handle, WIN32_FIND_DATA *data) { return MacFindNext(static_cast<MacFindHandle *>(handle), data); }
inline BOOL FindClose(HANDLE handle) { auto *find = static_cast<MacFindHandle *>(handle); if (!find || handle == INVALID_HANDLE_VALUE) return FALSE; globfree(find->matches); std::free(find->matches); delete find; return TRUE; }

using CRITICAL_SECTION = pthread_mutex_t;
inline void *&MacOSLegacyTlsValue() { static thread_local void *value = nullptr; return value; }
inline DWORD TlsAlloc() { return 1; }
inline void *TlsGetValue(DWORD) { return MacOSLegacyTlsValue(); }
inline BOOL TlsSetValue(DWORD, void *next) {
    MacOSLegacyTlsValue() = next;
    return 1;
}
inline void InitializeCriticalSection(CRITICAL_SECTION *section) { pthread_mutex_init(section, nullptr); }
inline void EnterCriticalSection(CRITICAL_SECTION *section) { pthread_mutex_lock(section); }
inline BOOL TryEnterCriticalSection(CRITICAL_SECTION *section) { return pthread_mutex_trylock(section) == 0; }
inline void LeaveCriticalSection(CRITICAL_SECTION *section) { pthread_mutex_unlock(section); }
#define __debugbreak() __builtin_trap()
#define INFINITE 0xffffffffu
#define ERROR_SUCCESS 0
inline void DeleteCriticalSection(CRITICAL_SECTION *section) { pthread_mutex_destroy(section); }
inline BOOL InitializeCriticalSectionAndSpinCount(CRITICAL_SECTION *section, DWORD) {
    return pthread_mutex_init(section, nullptr) == 0;
}
#endif
