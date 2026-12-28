// The Xbox Live network quality test: a control that names the back end, runs
// the test behind a progress bar and shows what it measured. Written from the
// console's binary.
#include "accounts.h"
#include "dialogs.h"
#include "popups.h"

extern "C" void* const CQosTest_vtable[] XS_ORIGINAL(0007cb10);
extern "C" void* const CQosTestControl_vtable[] XS_ORIGINAL(0007cb2c);
extern "C" char TypeTextControl[] XS_ORIGINAL(001a76e0);

// The control is 4 bytes into the object; the object itself answers to the
// menu system for it.
class CQosTest {
public:
    CQosTest* Construct() XS_REPLACE(00023adb);
    void Destruct() XS_REPLACE(00023d0d);
    void* DeletingDestructor(unsigned flags) XS_REPLACE(00023cea);
    void Finish(void* context) XS_REPLACE(00023a0a);
    void UnusedBody(int value) XS_REPLACE(00023b0f);
    bool HandleButtonBody(int button) XS_REPLACE(00023d5b);
    int GetButtonHintBody(int kind) XS_REPLACE(00023aaa);
    void RefreshBody() XS_REPLACE(00023bb4);
    void ShowResult(HRESULT result) XS_REPLACE(00023bde);
    static HRESULT XS_STDCALL Create(void* context, const ControlDescription* description,
                                     CCompositeControl** created) XS_REPLACE(00023b12);

    CCompositeControl* Control()
    {
        return reinterpret_cast<CCompositeControl*>(m_control);
    }

    void* const* m_table;                      // 00
    BYTE m_control[sizeof(CCompositeControl)];  // 04
    CTextControl* m_text;                      // 68
    BYTE m_unknown6c;                          // 6c
    DWORD m_unknown70;                         // 70
    XNQOSINFO m_measured;                      // 74
};

static_assert(sizeof(CQosTest) == 0x8C);

extern "C" int XS_STDCALL QosWork(void* progress, void* context) XS_REPLACE(00023abf);
extern "C" int XS_STDCALL QosWork(void* progress, void* context)
{
    return TestLiveConnection(static_cast<CProgressControl*>(progress),
                              &static_cast<CQosTest*>(context)->m_measured);
}

extern "C" void XS_STDCALL QosDone(int result, void* context) XS_REPLACE(00023cd6);
extern "C" void XS_STDCALL QosDone(int result, void* context)
{
    static_cast<CQosTest*>(context)->ShowResult(result);
}

extern "C" void XS_STDCALL QosDismissed(int result, void* context) XS_REPLACE(00023ad8);
extern "C" void XS_STDCALL QosDismissed(int, void*) {}

CQosTest* CQosTest::Construct()
{
    Control()->Construct();
    *reinterpret_cast<void* const**>(m_control) = CQosTestControl_vtable;
    m_text = nullptr;
    m_unknown6c = 0;
    m_unknown70 = 0;
    m_table = CQosTest_vtable;
    return this;
}

void CQosTest::Destruct()
{
    Control()->CCompositeControl::Destruct();
}

void* CQosTest::DeletingDestructor(unsigned flags)
{
    Destruct();
    if (flags & 1)
        xs_delete(this);
    return this;
}

void CQosTest::Finish(void* context)
{
    m_text = ControlAs<CTextControl>(Control()->FindChild(0x3E8, 1), TypeTextControl);
    if (!m_text)
        return;
    wchar_t text[0x100];
    PrintWide(text, 0x100, LookupString(context, 0x90), ClusterName());
    text[0xFF] = 0;
    m_text->SetText(text, 0);
}

void CQosTest::UnusedBody(int) {}

bool CQosTest::HandleButtonBody(int button)
{
    if (button != 0 && button != 10)
        return false;
    ShowProgress(g_menuSystem, g_progressDescription, LocalisedString(0x91), nullptr,
                 LocalisedString(0x92), 1, reinterpret_cast<void*>(QosWork), this, this, QosDone);
    return true;
}

int CQosTest::GetButtonHintBody(int kind) { return kind == 0 ? 0x44 : 0; }

void CQosTest::RefreshBody()
{
    g_menuSystem->SetHelpText(LocalisedString(0x36C1), 0, 0xFFCCCCB0);
}

void CQosTest::ShowResult(HRESULT result)
{
    const wchar_t* cluster = ClusterName();
    const int dismissed = reinterpret_cast<int>(QosDismissed);
    if (result < 0) {
        ShowMessage(g_menuSystem, g_messageDescription, 0x94, 0, 0, dismissed, cluster,
                    LiveErrorName(result), result);
        return;
    }
    ShowMessage(g_menuSystem, g_messageDescription, 0x95, 0, 0, dismissed, cluster,
                m_measured.cProbesXmit, m_measured.cProbesRecv, m_measured.wRttMinInMsecs,
                m_measured.wRttMedInMsecs, m_measured.dwDnBitsPerSec * 0.001,
                m_measured.dwUpBitsPerSec * 0.001);
}

HRESULT XS_STDCALL CQosTest::Create(void* context, const ControlDescription* description,
                                    CCompositeControl** created)
{
    *created = nullptr;
    void* memory = xs_new(sizeof(CQosTest));
    CQosTest* test = memory ? static_cast<CQosTest*>(memory)->Construct() : nullptr;
    if (!test)
        return E_OUTOFMEMORY;

    CCompositeControl* control = test->Control();
    HRESULT hr = control->Init(&description->params);
    if (SUCCEEDED(hr))
        hr = control->CreateChildren(context, description->childrenA, description->childrenB);
    if (SUCCEEDED(hr)) {
        test->Finish(context);
        *created = control;
    } else {
        control->Destroy(1);
    }
    return hr;
}
