// kits\ani\window_runtime\window_stage_ani\include\idl_window_common.h

#ifndef OHOS_IDL_WINDOW_COMMOH_H
#define OHOS_IDL_WINDOW_COMMOH_H

#include "window.h"

class IdlWindowCommon {
    static virtual OH_WINDOW_Rect ConvertToIdlWindowRect(OHOS::Rosen::Rect rect) = 0;
    static OH_WINDOW_Rect ConvertToIdlWindowRect(OHOS::Rosen::Rect rect);
};
#endif  // OHOS_IDL_WINDOW_COMMOH_H