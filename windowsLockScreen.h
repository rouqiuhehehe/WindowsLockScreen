//
// Created by Kantu004 on 2024/9/13.
//

#ifndef WINDOWSLOCKSCREEN_H
#define WINDOWSLOCKSCREEN_H

#include <thread>
#include <condition_variable>
#include <QFile>
#include <windows.h>
#include <QMessageBox>
#include <wtsapi32.h>

using namespace std;

class WindowsLockScreen {
    struct ThreadHelper;

    static void task(ThreadHelper &);

    static bool isRunAsAdmin();

    static inline bool isScreenSecure();

    struct ThreadHelper {
        std::mutex mtx {};
        std::condition_variable cv;
        std::jthread thread;
        bool isRunning = false;

        ThreadHelper() {
            thread = std::jthread(task, std::ref(*this));
            thread.detach();
            isRunning = true;
        }
    };

    static inline int MOUSE_WAIT_TIME = numeric_limits <int>::max();
    static constexpr int MOUSE_MOVE_DISTANCE = 10;
    static inline wstring msg;
    static constexpr wstring_view MSG_TITLE = L"提示";
    static constexpr wstring_view NO_ADMIN_ERROR = L"请以管理员权限运行该程序。";

    static inline bool stop_ = false;

    static inline ThreadHelper threadHelper_;

    static bool isMoveMouse(const POINT &old, const POINT &now) {
        return old.x == now.x && old.y == now.y;
    }

    class ErrorMsg {
        static inline HHOOK hHook {};
        static constexpr wstring_view ERROR_TITLE = L"错误";

        static LRESULT __stdcall CBTHookProc(const long nCode, WPARAM wParam, LPARAM lParam) {
            if (nCode == HCBT_ACTIVATE) {
                SetDlgItemText(reinterpret_cast<HWND>(wParam), IDOK, TEXT("退出")); //YSE改为123
                UnhookWindowsHookEx(hHook);
            }
            return 0;
        }

    public:
        static void errorMessageBox(const DWORD dwMessageId, const wstring_view msg = wstring_view {}) {
            wchar_t buf[256] {};
            const auto size = FormatMessageW(
                FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS,
                nullptr, dwMessageId, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT),
                buf, (sizeof(buf) / sizeof(wchar_t)), nullptr
            );
            if (!msg.empty()) memcpy(buf + size, msg.data(), msg.size() * sizeof(wchar_t));

            errorMessageBox(buf);
        }

        static void errorMessageBox(const LPCWSTR buf) {
            hHook = SetWindowsHookEx(WH_CBT, reinterpret_cast<HOOKPROC>(CBTHookProc), nullptr, GetCurrentThreadId());

            QMessageBox::critical(nullptr, QString::fromStdWString(ERROR_TITLE.data()), QString::fromStdWString(buf));
            // MessageBoxW(nullptr, buf, ERROR_TITLE.data(), MB_OK | MB_ICONERROR | MB_SYSTEMMODAL);

            ::exit(EXIT_FAILURE);
        }
    };

public:
    static inline void setSec(int);

    static inline void run();

    static inline void stop();

    static inline void exit();

    static inline void checkAdmin();
};

void WindowsLockScreen::setSec(const int sec) {
    MOUSE_WAIT_TIME = sec;
    msg = L"检测到" + to_wstring(MOUSE_WAIT_TIME) + L"秒无鼠标移动后,每隔" + to_wstring(MOUSE_WAIT_TIME) +
          L"秒移动一次鼠标.";
}

void WindowsLockScreen::checkAdmin() {
//    if (!isRunAsAdmin()) ErrorMsg::errorMessageBox(ERROR_ACCESS_DENIED, NO_ADMIN_ERROR);
}

void WindowsLockScreen::run() {
    qDebug() << "run";
    stop_ = false;
    // 重新唤醒线程, 状态为NO_TIMEOUT, 重新开始计时
    threadHelper_.cv.notify_one();
}

void WindowsLockScreen::stop() {
    stop_ = true;
}

void WindowsLockScreen::exit() {
    threadHelper_.thread.request_stop();
    qDebug() << "exit";
    threadHelper_.cv.notify_one();

    while (threadHelper_.isRunning) std::this_thread::sleep_for(std::chrono::milliseconds(100));
}

bool WindowsLockScreen::isScreenSecure() {
//    WTSINFOEXW* pInfo = nullptr;
//    WTS_INFO_CLASS wtsic = WTSSessionInfoEx;
//    LPTSTR ppBuffer = nullptr;
//    DWORD dwBytesReturned = 0;
//    LONG sessionFlags = WTS_SESSIONSTATE_UNKNOWN; // until we know otherwise. Prevents a false positive since WTS_SESSIONSTATE_LOCK == 0
//
//    DWORD dwSessionID = WTSGetActiveConsoleSessionId();
//
//    if (WTSQuerySessionInformation(WTS_CURRENT_SERVER_HANDLE, dwSessionID, wtsic, &ppBuffer, &dwBytesReturned))
//    {
//        if (dwBytesReturned > 0)
//        {
//            pInfo = (WTSINFOEXW*)ppBuffer;
//            if (pInfo->Level == 1)
//            {
//                sessionFlags = pInfo->Data.WTSInfoExLevel1.SessionFlags;
//            }
//        }
//        WTSFreeMemory(ppBuffer);
//        ppBuffer = nullptr;
//    }
//
//    return (sessionFlags == WTS_SESSIONSTATE_LOCK);
    return false;
}

#endif //WINDOWSLOCKSCREEN_H
