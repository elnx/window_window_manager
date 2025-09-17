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
 
#include <memory>
 
#include "hilog_tag_wrapper.h"
#include "zidl/get_snapshot_callback_stub.h"
#include "window_manager_hilog.h"
#include "pixel_map.h"
#include "../../utils/include/marshalling_helper.h"
 
namespace OHOS::Rosen {
 
int GetSnapshotCallbackStub::OnRemoteRequest(
    uint32_t code, MessageParcel& data, MessageParcel& reply, MessageOption& option)
{
    TLOGI(WmsLogTag::WMS_LIFE, "HJJ 31");
    if (data.ReadInterfaceToken() != GetDescriptor()) {
        TLOGE(WmsLogTag::WMS_LIFE, "local descriptor not equal to remote.");
        return ERR_INVALID_STATE;
    }
    return HandleOnReceived(data, reply);
}
 
int GetSnapshotCallbackStub::HandleOnReceived(MessageParcel& data, MessageParcel& reply)
{
    TLOGD(WmsLogTag::WMS_LIFE, "in");
    TLOGI(WmsLogTag::WMS_LIFE, "HJJ 32");
    std::vector<std::shared_ptr<OHOS::Media::PixelMap>> pixelMaps;
    int32_t errCode = 0;
    int32_t len = 0;
    if (!data.ReadInt32(errCode)) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "read errcode failed");
        return ERR_INVALID_DATA;
    }
    if (!data.ReadInt32(len)) {
        TLOGE(WmsLogTag::WMS_ATTRIBUTE, "read len failed");
        return ERR_INVALID_DATA;
    }
    if (len <= 0) {
        OnReceived(static_cast<WMError>(errCode), pixelMaps);
        return 0;
    }
 
    size_t readAbleSize = data.GetReadableBytes();
    size_t size = static_cast<size_t>(len);
    if ((size > readAbleSize) || (size > pixelMaps.max_size())) {
        TLOGE(WmsLogTag::WMS_LIFE, "HJJ 34");
        return ERR_INVALID_DATA;
    }
    pixelMaps.resize(size);
    size_t minDesireCapacity = sizeof(int32_t);
    for (size_t i = 0; i < size; i++) {
        readAbleSize = data.GetReadableBytes();
        if (minDesireCapacity > readAbleSize) {
            TLOGE(WmsLogTag::WMS_LIFE, "HJJ 36 ..");
            return ERR_INVALID_DATA;
        }
        pixelMaps[i] = std::shared_ptr<OHOS::Media::PixelMap>(OHOS::Media::PixelMap::Unmarshalling(data));
        if (pixelMaps[i] == nullptr) {
            TLOGE(WmsLogTag::WMS_LIFE, "HJJ 37 ..");
            continue;
        }
    }
    OnReceived(static_cast<WMError>(errCode), pixelMaps);
    return 0;
}
}