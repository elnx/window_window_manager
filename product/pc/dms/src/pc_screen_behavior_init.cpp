#include "pc_screen_behavior.h"
#include "screen_session_manager.h"

using namespace OHOS::Rosen;
WM_IMPLEMENT_SINGLE_INSTANCE(PcScreenBehavior)
// extern "C"后最近一个定义为C符号
extern "C" attribute((constructor)) void ScreenBehaviorInitFunc()
{
    TLOGI(WmsLogTag::DMS, "jjl startpc");
    ScreenSessionManager::SetInstance(&PcScreenBehavior::GetInstance());
    TLOGE(WmsLogTag::DMS, "PcScreenBehavior registered successfully");
}