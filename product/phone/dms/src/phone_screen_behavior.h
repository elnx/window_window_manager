#ifndef PHONE_SCREEN_BEHAVIOR_H
#define PHONE_SCREEN_BEHAVIOR_H

#include "screen_property.h"
#include "screen_session.h"
#include "screen_session_manager.h"

namespace OHOS {
namespace Rosen {

class ScreenSessionManager;

class PhoneScreenBehavior : public ScreenSessionManager {
    WM_DECLARE_SINGLE_INSTANCE(PhoneScreenBehavior)
};
} // namespace Rosen
} // namespace OHOS
#endif