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


#ifndef OHOS_ROSEN_UI_EFFECT_CONTROLLER_COMMON_H
#define OHOS_ROSEN_UI_EFFECT_CONTROLLER_COMMON_H
#include <message_parcel.h>
#include <parcel.h>

#include "effect/include/visual_effect.h"
#include "filter/include/filter.h"
#include "filter/include/filter_water_ripple_para.h"
#include "js_runtime_utils.h"
#include "window_manager_hilog.h"
namespace OHOS::Rosen {

#define NAPI_CHECK(func, msg)                                                                           \
    do {                                                                                                \
        napi_status status = func;                                                                      \
        if (status != napi_status::napi_ok) {                                                           \
            TLOGE(WmsLogTag::DEFAULT, "Failed with reason %{public}s, code:%{public}d", msg, status);   \
            return status;                                                                              \
        }                                                                                               \
    } while (0)

template<typename T>
void WrapObjectDestructor(napi_env env, void* nativeObject, void*) {
    T* obj = static_cast<T*>(nativeObject);
    if (obj) {
        delete obj;
    }
}
const int32_t UIEFFECT_INVALID_ID = -1;
class UIEffectParam : public Parcelable {
public:
    sptr<Filter> backgroundFilter_;
    sptr<VisualEffect> effect_;

    bool Marshalling(Parcel& parcel) const override
    {
        std::vector<std::shared_ptr<FilterPara>> para = backgroundFilter_->GetAllPara();
        parcel.WriteUint32(para.size());
        for (const auto& filterPara :para) {
            if (filterPara->GetParaType() == FilterPara::WATER_RIPPLE) {
                std::shared_ptr<WaterRipplePara> filterWater = std::static_pointer_cast<WaterRipplePara>(filterPara);
                parcel.WriteFloat(filterWater->GetRippleCenterX());
                parcel.WriteFloat(filterWater->GetRippleCenterY());
                parcel.WriteFloat(filterWater->GetProgress());
                parcel.WriteUint32(filterWater->GetWaveCount());
                parcel.WriteUint32(filterWater->GetRippleMode());
            }
        }
        return true;
    }
   
    static UIEffectParam* Unmarshalling(Parcel& parcel)
    {
        UIEffectParam* param = new UIEffectParam();
        param->backgroundFilter_ = sptr<Filter>::MakeSptr();
        size_t length = parcel.ReadUint32();
        for (int i = 0; i < length; i++) {
            std::shared_ptr<WaterRipplePara> oneParam = std::make_shared<WaterRipplePara>();
            oneParam->SetRippleCenterX(parcel.ReadFloat());
            oneParam->SetRippleCenterY(parcel.ReadFloat());
            oneParam->SetProgress(parcel.ReadFloat());
            oneParam->SetWaveCount(parcel.ReadUint32());
            oneParam->SetRippleMode(parcel.ReadUint32());
            param->backgroundFilter_->AddPara(oneParam);
        }
        //param->backgroundFilter = parcel.ReadStrongParcelable();
        // create a new effect to forbid nullptr check
        param->effect_ = sptr<VisualEffect>::MakeSptr();
        //if (param->backgroundFilter == nullptr || param->effect == nullptr) {
        //    delete param;
        //    return nullptr;
        //}
        return param;
    }

    napi_status ConvertToJsValue(napi_env env, napi_value& val);
    napi_status ConvertFromJsValue(napi_env env, napi_value val);
};
}
#endif