#include "stdafx.h"
#include "../Minecraft.World/C4JThread.h"
#include <thread>

C4JThread::Event::Event(EMode mode) : m_mode(mode), m_event(nullptr) {}
C4JThread::Event::~Event() {}
void C4JThread::Event::Set() {}
void C4JThread::Event::Clear() {}
DWORD C4JThread::Event::WaitForSignal(int) { return WAIT_TIMEOUT; }

C4JThread::EventArray::EventArray(int size, EMode mode) : m_size(size), m_mode(mode), m_events(nullptr) {}
void C4JThread::EventArray::Set(int) {}
void C4JThread::EventArray::Clear(int) {}
void C4JThread::EventArray::ClearAll() {}
DWORD C4JThread::EventArray::WaitForAll(int) { return WAIT_TIMEOUT; }
DWORD C4JThread::EventArray::WaitForSingle(int, int) { return WAIT_TIMEOUT; }

C4JThread::C4JThread(C4JThreadStartFunc *startFunc, void *param, const char *threadName, int stackSize)
    : m_threadParam(param), m_startFunc(startFunc), m_stackSize(stackSize), m_isRunning(false),
      m_hasStarted(false), m_exitCode(0), m_lastSleepTime(0) {
    std::snprintf(m_threadName, sizeof(m_threadName), "%s", threadName ? threadName : "");
}
C4JThread::C4JThread(const char *threadName)
    : m_threadParam(nullptr), m_startFunc(nullptr), m_stackSize(0), m_isRunning(false),
      m_hasStarted(true), m_exitCode(0), m_lastSleepTime(0) {
    std::snprintf(m_threadName, sizeof(m_threadName), "%s", threadName ? threadName : "main");
}
C4JThread::~C4JThread() {}
void C4JThread::Run() { m_hasStarted = true; }
void C4JThread::SetProcessor(int) {}
void C4JThread::SetPriority(int) {}
DWORD C4JThread::WaitForCompletion(int) { return WAIT_OBJECT_0; }
int C4JThread::GetExitCode() { return m_exitCode; }
void C4JThread::Sleep(int milliseconds) {
    if (milliseconds > 0) std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
C4JThread *C4JThread::getCurrentThread() { static C4JThread mainThread("macOS main thread"); return &mainThread; }
bool C4JThread::isMainThread() { return true; }
