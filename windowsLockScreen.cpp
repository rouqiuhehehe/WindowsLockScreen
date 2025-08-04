//
// Created by Kantu004 on 2024/9/13.
//
#ifndef UNICODE
#define UNICODE
#endif

#include <condition_variable>
#include <qlogging.h>
#include <QDebug>
#include <thread>
#include "windowsLockScreen.h"

using namespace std;

bool WindowsLockScreen::isRunAsAdmin() {
    BOOL fIsRunAsAdmin = FALSE;
    DWORD dwError = ERROR_SUCCESS;
    PSID pAdministratorsGroup = nullptr;
    SID_IDENTIFIER_AUTHORITY NtAuthority = SECURITY_NT_AUTHORITY;
    if (!AllocateAndInitializeSid(
        &NtAuthority, 2, SECURITY_BUILTIN_DOMAIN_RID, DOMAIN_ALIAS_RID_ADMINS, 0, 0, 0, 0,
        0,
        0, &pAdministratorsGroup
    )) {
        dwError = GetLastError();
        goto Cleanup;
    }
    if (!CheckTokenMembership(nullptr, pAdministratorsGroup, &fIsRunAsAdmin)) {
        dwError = GetLastError();
    }
Cleanup:
    if (pAdministratorsGroup) {
        FreeSid(pAdministratorsGroup);
        pAdministratorsGroup = nullptr;
    }
    if (ERROR_SUCCESS != dwError) ErrorMsg::errorMessageBox(dwError);
    return fIsRunAsAdmin;
}

void WindowsLockScreen::task(ThreadHelper &t) {
    std::unique_lock lock(t.mtx);
    int count = 0;
    POINT old_lp {};

    while (!t.thread.get_stop_source().stop_requested()) {
        auto status = cv_status::no_timeout;
        qDebug() << "MOUSE_WAIT_TIME : " << MOUSE_WAIT_TIME;
        while (stop_ || status == cv_status::no_timeout) {
            status = t.cv.wait_for(lock, std::chrono::seconds(MOUSE_WAIT_TIME));
            qDebug() << "notify : " << (int) status;
            if (t.thread.get_stop_source().stop_requested()) goto END;
        }
        if (isScreenSecure()) continue;
        POINT lp;
        GetCursorPos(&lp);

        if (isMoveMouse(old_lp, lp)) {
            if (count % 2 == 0) {
                lp.x += MOUSE_MOVE_DISTANCE;
                lp.y += MOUSE_MOVE_DISTANCE;
            } else {
                lp.x -= MOUSE_MOVE_DISTANCE;
                lp.y -= MOUSE_MOVE_DISTANCE;
            }
            SetCursorPos(lp.x, lp.y);

#ifndef NDEBUG
            qDebug() << "The current position is:" << lp.x << "," << lp.y;
#endif
            // 移动到绝对位置单击左键
            // mouse_event(MOUSEEVENTF_MOVE | MOUSEEVENTF_LEFTDOWN | MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            mouse_event(MOUSEEVENTF_MOVE, 0, 0, 0, 0);
        }

        old_lp = lp;
        ++count;

#ifndef NDEBUG
        qDebug() << "Complete one left click action,the total count is:" << count;
        qDebug() << "------------------------------------------------------";
#endif
    }

END:
    t.isRunning = false;
    qDebug() << "end";
}
