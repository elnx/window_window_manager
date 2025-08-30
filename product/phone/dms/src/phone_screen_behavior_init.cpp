#include "phone_screen_behavior.h"
#include "screen_session_manager.h"

using namespace OHOS::Rosen;
WM_IMPLEMENT_SINGLE_INSTANCE(PhoneScreenBehavior)

// extern "C"后最近一个定义为C符号
extern "C" attribute((constructor)) void ScreenBehaviorInitFunc()
{
    TLOGI(WmsLogTag::DMS, "jjl startphone");
    ScreenSessionManager::SetInstance(&PhoneScreenBehavior::GetInstance());
    TLOGI(WmsLogTag::DMS, "PhoneScreenBehavior registered successfully");
}