#ifndef PC_SCREEN_BEHAVIOR_H
#define PC_SCREEN_BEHAVIOR_H

#include "screen_property.h"
#include "screen_session.h"
#include "screen_session_manager.h"

namespace OHOS {
namespace Rosen {

class ScreenSessionManager;

class PcScreenBehavior : public ScreenSessionManager {
    WM_DECLARE_SINGLE_INSTANCE(PcScreenBehavior)
public:
    sptr GetPhysicalScreenSession(ScreenId screenId, ScreenId defScreenId, ScreenProperty property);
    sptr GetPhysicalScreenSession(ScreenId screenId) const; 

    void FreeDisplayMirrorNodeInner(const sptr<ScreenSession> mirrorSession);
};
} // namespace Rosen
} // namespace OHOS
#endif