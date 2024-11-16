/*
 * Copyright (c) 2024 Huawei Device Co., Ltd.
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
 
#include <cmath>
#include <hisysevent.h>
#include <parameters.h>
#include <vector>
 
#include "dm_common.h"
 
#include "fold_screen_controller/grl_fold_sensor_manager.h"
#include "fold_screen_controller/grl_fold_state_manager.h"
#include "window_manager_hilog.h"
#include "screen_session_manager.h"
 
namespace OHOS {
 
namespace Rosen {
namespace {
constexpr int32_t POSTURE_INTERVAL = 100000000;
} // namespace

GrlFoldSensorManager &GrlFoldSensorManager::GetInstance()
{
    static GrlFoldSensorManager GrlFoldSensorManager;
    return GrlFoldSensorManager;
}

static void SensorPostureDataCallback(SensorEvent *event)
{
    OHOS::Rosen::GrlFoldSensorManager::GetInstance().HandlePostureData(event);
}

static void SensorHallDataCallback(SensorEvent *event)
{
    OHOS::Rosen::GrlFoldSensorManager::GetInstance().HandleHallData(event);
}

void GrlFoldSensorManager::RegisterPostureCallback()
{
    postureUser.callback = SensorPostureDataCallback;
    int32_t subscribeRet = SubscribeSensor(SENSOR_TYPE_ID_POSTURE, &postureUser);
    int32_t setBatchRet = SetBatch(SENSOR_TYPE_ID_POSTURE, &postureUser, POSTURE_INTERVAL, POSTURE_INTERVAL);
    int32_t activateRet = ActivateSensor(SENSOR_TYPE_ID_POSTURE, &postureUser);
    TLOGI(WmsLogTag::DMS,
        "subscribeRet: %{public}d, setBatchRet: %{public}d, activateRet: %{public}d",
        subscribeRet, setBatchRet, activateRet);
}

void GrlFoldSensorManager::UnregisterPostureCallback()
{
}

void GrlFoldSensorManager::RegisterHallCallback()
{
    hallUser.callback = SensorHallDataCallback;
    int32_t subscribeRet = SubscribeSensor(SENSOR_TYPE_ID_HALL, &hallUser);
    TLOGI(WmsLogTag::DMS, "subscribeRet: %{public}d", subscribeRet);
    int32_t setBatchRet = SetBatch(SENSOR_TYPE_ID_HALL, &hallUser, POSTURE_INTERVAL, POSTURE_INTERVAL);
    TLOGI(WmsLogTag::DMS, "setBatchRet: %{public}d", setBatchRet);
    int32_t activateRet = ActivateSensor(SENSOR_TYPE_ID_HALL, &hallUser);
    TLOGI(WmsLogTag::DMS, "activateRet: %{public}d", activateRet);
}

void GrlFoldSensorManager::UnregisterHallCallback()
{
}

void GrlFoldSensorManager::HandlePostureData(const SensorEvent * const event)
{
    TLOGI(WmsLogTag::DMS, "%{public}s", __func__);
    NotifyFoldAngleChanged(0);
}

void GrlFoldSensorManager::NotifyFoldAngleChanged(float foldAngle)
{
    TLOGI(WmsLogTag::DMS, "%{public}s", __func__);
    std::vector<float> foldAngles {foldAngle};
    ScreenSessionManager::GetInstance().NotifyFoldAngleChanged(foldAngles);
    GrlFoldStatusChangeEvents events = GrlFoldStatusChangeEvents::UNDEFINED;
    HandleGrlSensorChange(events);
}

void GrlFoldSensorManager::HandleHallData(const SensorEvent * const event)
{
    TLOGI(WmsLogTag::DMS, "%{public}s", __func__);
    NotifyHallChanged(0);
}

void GrlFoldSensorManager::NotifyHallChanged(uint16_t Hall)
{
    TLOGI(WmsLogTag::DMS, "%{public}s", __func__);
    GrlFoldStatusChangeEvents events = GrlFoldStatusChangeEvents::UNDEFINED;
    HandleGrlSensorChange(events);
}

void GrlFoldSensorManager::HandleGrlSensorChange(GrlFoldStatusChangeEvents events)
{
    TLOGI(WmsLogTag::DMS, "%{public}s", __func__);
    // trigger events
    // GrlFoldStateManager::GetInstance().HandleGrlFoldStatusChange(events);

}

GrlFoldSensorManager::GrlFoldSensorManager() {}

GrlFoldSensorManager::~GrlFoldSensorManager() {}
} // Rosen
} // OHOS