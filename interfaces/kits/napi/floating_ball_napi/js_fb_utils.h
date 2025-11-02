// kits\napi\floating_ball_napi\js_fb_utils.h

#ifndef OHOS_JS_FB_UTILS_H
#define OHOS_JS_FB_UTILS_H

#include "js_runtime_utils.h"

namespace OHOS {
namespace Rosen {
napi_value NapiGetUndefined(napi_env env);
napi_value NapiThrowInvalidParam(napi_env env, const std::string& msg);
napi_valuetype GetType(napi_env env, napi_value value);
bool NapiIsCallable(napi_env env, napi_value value);
napi_status InitFbEnums(napi_env env, napi_value exports);
}
}
#endif //OHOS_JS_FB_UTILS_H
