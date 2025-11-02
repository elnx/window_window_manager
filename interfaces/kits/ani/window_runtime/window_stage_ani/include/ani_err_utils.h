// kits\ani\window_runtime\window_stage_ani\include\ani_err_utils.h

#ifndef WINDOW_WINDOW_MANAGER_ANI_ERROR_UTILS_H
#define WINDOW_WINDOW_MANAGER_ANI_ERROR_UTILS_H

#include "ani.h"
#include "wm_common.h"

namespace OHOS::Rosen {
class AniErrUtils {
public:
    static ani_status ThrowBusinessError(ani_env* env, WMError error, std::string message = "");
    static ani_status ThrowBusinessError(ani_env* env, WmErrorCode error, std::string message = "");
public:
    static ani_status CreateBusinessError(ani_env* env, int32_t error, std::string message, ani_object* err);
    static std::string GetErrorMsg(WMError error);
    static std::string GetErrorMsg(WmErrorCode error);
};
} // namespace OHOS::Rosen

#endif //WINDOW_WINDOW_MANAGER_ANI_ERROR_UTILS_H
