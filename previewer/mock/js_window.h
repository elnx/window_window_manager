/*
 * Copyright (c) 2025 Huawei Device Co., Ltd.
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */
#ifndef OHOS_JS_WINDOW_H
#define OHOS_JS_WINDOW_H
#include "js_window_register_manager.h"
#include "native_engine/native_value.h"

namespace OHOS {
namespace Rosen {
napi_value CreateJsWindowObject(napi_env env, sptr<Window>& window);
std::shared_ptr<NativeReference> FindJsWindowObject(const std::string& windowName);
napi_value NapiGetUndefined(napi_env env);
napi_valuetype GetType(napi_env env, napi_value value);
napi_value NapiThrowError(napi_env env, WmErrorCode errCode);
napi_value NapiThrowError(napi_env env, WmErrorCode errCode, const std::string& msg);
bool NapiIsCallable(napi_env env, napi_value value);
void BindFunctions(napi_env env, napi_value object, const char* moduleName) {}
class JsWindow final {
public:
    explicit JsWindow(const sptr<Window>& window);
    ~JsWindow();
    static void Finalizer(napi_env env, void* data, void* hint);
private:
    const std::string& GetWindowName() const;
    std::string windowName_;
    sptr<Window> windowToken_ = nullptr;
    std::unique_ptr<JsWindowRegisterManager> registerManager_ = nullptr;
};
}  // namespace Rosen
}  // namespace OHOS
#endif