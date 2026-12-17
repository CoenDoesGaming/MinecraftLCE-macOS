#pragma once

class ShutdownManager {
public:
    enum EThreadId {
        eMainThread, eLeaderboardThread, eCommerceThread, ePostProcessThread, eRunUpdateThread,
        eRenderChunkUpdateThread, eServerThread, eStorageManagerThreads, eConnectionReadThreads,
        eConnectionWriteThreads, eEventQueueThreads, eThreadIdCount
    };
    static void Initialise() {}
    static void StartShutdown() {}
    static void MainThreadHandleShutdown() {}
    static void HasStarted(EThreadId) {}
    static void HasStarted(EThreadId, C4JThread::EventArray *) {}
    static bool ShouldRun(EThreadId) { return true; }
    static void HasFinished(EThreadId) {}
};
