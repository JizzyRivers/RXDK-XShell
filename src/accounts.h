// Xbox Live accounts: reading and writing them on the hard disk and memory units,
// signing on, testing the connection and making a test account.
#pragma once

#include <xtl.h>
#include <xonline.h>

#include "popups.h"

// An account as the hard disk and memory units hold it (XONLINE_USER, 0x70 bytes).
extern "C" HRESULT XS_STDCALL ReadUsersOnDisk(void* users, DWORD* count) XS_REPLACE(00029839);
extern "C" HRESULT XS_STDCALL RemoveUserFromDisk(void* user) XS_REPLACE(0002987b);
// Succeeds with `found` clear for a unit with no account.
extern "C" HRESULT XS_STDCALL ReadUserOnUnit(DWORD port, DWORD slot, void* user,
                                             BOOL* found) XS_REPLACE(00029894);
extern "C" HRESULT XS_STDCALL WriteUserToUnit(DWORD unit, void* user) XS_REPLACE(000298ff);
extern "C" HRESULT XS_STDCALL AddUserToDisk(void* user) XS_REPLACE(00029918);
extern "C" HRESULT XS_STDCALL ClearUnitUser(DWORD unit) XS_REPLACE(00029e4a);

// Closes the signing-on task and its event.
extern "C" HRESULT XS_STDCALL EndLogon() XS_REPLACE(00029683);
// Fills 8 hex digits of the console's network address and 7 random letters.
extern "C" HRESULT XS_STDCALL MakeAccountName(char* name) XS_REPLACE(000296df);
extern "C" HRESULT XS_STDCALL MakeWideAccountName(wchar_t* name) XS_REPLACE(00029df8);
// An error's name, or null for one not listed.
extern "C" const wchar_t* XS_STDCALL LiveErrorName(HRESULT hr) XS_REPLACE(00029b64);
// The name of the back end the console talks to.
extern "C" const wchar_t* XS_STDCALL ClusterName() XS_REPLACE(00029e74);

// Signs on with no accounts and drops their subscriptions.
extern "C" BOOL XS_STDCALL ClearSubscriptions() XS_REPLACE(00029c88);
extern "C" BOOL XS_STDCALL WriteDefaultNetworkConfig() XS_REPLACE(0002a11b);
extern "C" BOOL XS_STDCALL DeleteLiveCacheAccounts() XS_REPLACE(0002a1a8);
extern "C" BOOL XS_STDCALL DeleteLiveCacheOther() XS_REPLACE(0002a1f3);

// The next three show their progress in `progress` and stop if it is cancelled.
extern "C" HRESULT XS_STDCALL PumpLiveTask(CProgressControl* progress, XONLINETASK_HANDLE task,
                                           XONLINETASK_HANDLE other, DWORD message,
                                           HANDLE event) XS_REPLACE(0002a23f);
extern "C" HRESULT XS_STDCALL StartLogon(CProgressControl* progress) XS_REPLACE(0002a349);
extern "C" HRESULT XS_STDCALL TestLiveConnection(CProgressControl* progress,
                                                 XNQOSINFO* result) XS_REPLACE(0002a45c);
extern "C" HRESULT XS_STDCALL CreateTestAccount(CProgressControl* progress, XONLINE_USER* user,
                                                DWORD country) XS_REPLACE(0002a5fb);
