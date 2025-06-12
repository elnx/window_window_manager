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

#include "ui_effect_controller_common.h"
namespace OHOS::Rosen {
napi_status UIEffectParam::ConvertToJsValue(napi_env env, napi_value& final_value)
{
    NAPI_CHECK(napi_create_object(env, &final_value), "obj create failed");
    if (backgroundFilter_ == nullptr || effect_ == nullptr) {
        return napi_status::napi_invalid_arg;
    }
    napi_value jsFilter = nullptr;
    NAPI_CHECK(napi_create_object(env, &jsFilter), "jsFilter create failed");
    Filter* backgroundFilterCopy = new Filter(*backgroundFilter_);
    napi_status status = napi_wrap(env, jsFilter, backgroundFilterCopy, WrapObjectDestructor<Filter>, nullptr, nullptr);
    if (status != napi_status::napi_ok) {
        delete backgroundFilterCopy;
        TLOGE(WmsLogTag::WMS_ANIMATION, "create js filter failed, reason: %{public}d", status);
        return status;
    }
    napi_value jsEffect = nullptr;
    NAPI_CHECK(napi_create_object(env, &jsEffect), "jsEffect create failed");
    VisualEffect* effectCopy = new VisualEffect(*effect_);
    status = napi_wrap(env, jsEffect, effectCopy, WrapObjectDestructor<VisualEffect>, nullptr, nullptr);
    if (status != napi_status::napi_ok) {
        delete effectCopy;
        TLOGE(WmsLogTag::WMS_ANIMATION, "create js effect failed, reason: %{public}d", status);
        return status;
    }
    NAPI_CHECK(napi_set_named_property(env, final_value, "backgroundFilter", jsFilter), "backgroundFilter");
    NAPI_CHECK(napi_set_named_property(env, final_value, "visualEffect", jsEffect), "visualEffect");
    return napi_status::napi_ok;
}

napi_status UIEffectParam::ConvertFromJsValue(napi_env env, napi_value val)
{
    napi_value jsBackgroundFilter = nullptr;
    NAPI_CHECK(napi_get_named_property(env, val, "backgroundFilter", &jsBackgroundFilter), "backgroundFilter");
    Filter* filterObj = nullptr;
    NAPI_CHECK(napi_unwrap(env, jsBackgroundFilter, reinterpret_cast<void**>(&filterObj)), "backgroundFilter unwrap");
    if (filterObj != nullptr) {
        this->backgroundFilter_ = sptr<Filter>::MakeSptr(*filterObj);
    } else {
        return napi_status::napi_invalid_arg;
    }
    napi_value jsUIEffect = nullptr;
    NAPI_CHECK(napi_get_named_property(env, val, "uiEffect", &jsUIEffect), "ui effect");
    VisualEffect* effectObj = nullptr;
    if (jsUIEffect != nullptr &&
        napi_unwrap(env, jsUIEffect, reinterpret_cast<void**>(&effectObj)) == napi_status::napi_ok &&
        effectObj != nullptr) {
        this->effect_ = sptr<VisualEffect>::MakeSptr(*effectObj);
    } else {
        this->effect_ = sptr<VisualEffect>::MakeSptr();
    }
    return napi_status::napi_ok;
}
}