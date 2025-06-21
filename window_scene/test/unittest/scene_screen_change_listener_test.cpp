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

#include "scene_screen_change_listener.h"

#include <gtest/gtest.h>

#include "session_info.h"
#include "session_manager/include/scene_session_manager.h"
#include "session/host/include/scene_session.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class SceneScreenChangeListenerTest : public Test {
public:
    void SetUp() override {}
    void TearDown() override {}
};

// TODO：待验证
/**
 * @tc.name: TestOnPropertyChangeWithRelativePositionChange
 * @tc.desc: Verify SceneScreenChangeListener handles relative position change
 * @tc.type: FUNC
 */
HWTEST_F(SceneScreenChangeListenerTest, TestOnPropertyChangeWithRelativePositionChange, TestSize.Level1)
{
    ScreenId screenId = 1001;
    ScreenProperty property;
    property.SetX(1000);
    property.SetY(1000);

    SessionInfo info;
    info.screenId_ = 1001;
    auto session = sptr<SceneSession>::MakeSptr(info, nullptr);
    session->SetScreenId(screenId);

    {
        std::unique_lock<std::shared_mutex> lock(SceneSessionManager::GetInstance().sceneSessionMapMutex_);
        SceneSessionManager::GetInstance().sceneSessionMap_.clear();
        SceneSessionManager::GetInstance().sceneSessionMap_[1] = session;
    }

    SceneScreenChangeListener::GetInstance().OnPropertyChange(
        property, ScreenPropertyChangeReason::RELATIVE_POSITION_CHANGE, screenId);

    // This only verifies that the flow completes without crashing,
    // but does not precisely assert internal behavior or method calls.
    EXPECT_EQ(session->GetScreenId(), screenId);
}
} // namespace Rosen
} // namespace OHOS