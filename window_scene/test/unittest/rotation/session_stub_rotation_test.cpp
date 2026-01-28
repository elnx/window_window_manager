/*
 * Copyright (c) 2026 Huawei Device Co., Ltd.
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

#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <ipc_types.h>
#include <pointer_event.h>
#include <ui/rs_surface_node.h>
#include "ability_start_setting.h"
#include "iremote_object_mocker.h"
#include "mock/mock_session_stage.h"
#include "mock/mock_session_stub.h"
#include "mock/mock_window_event_channel.h"
#include "mock_message_parcel.h"
#include "parcel/accessibility_event_info_parcel.h"
#include "session/host/include/zidl/session_ipc_interface_code.h"
#include "session/host/include/zidl/session_stub.h"
#include "transaction/rs_transaction.h"
#include "want.h"
#include "wm_common.h"
#include "ws_common.h"
#include "feature/window_keyframe/rs_window_keyframe_node.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class SessionStubRotationTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;

private:
    sptr<SessionStub> session_ = nullptr;
};

void SessionStubRotationTest::SetUpTestCase() {}

void SessionStubRotationTest::TearDownTestCase() {}

void SessionStubRotationTest::SetUp()
{
    session_ = sptr<SessionStubMocker>::MakeSptr();
    EXPECT_NE(nullptr, session_);
}

void SessionStubRotationTest::TearDown()
{
    session_ = nullptr;
}

namespace {
/**
 * @tc.name: HandleUpdateRotationChangeListenerRegistered
 * @tc.desc: sessionStub HandleUpdateRotationChangeListenerRegistered
 * @tc.type: FUNC
 */
HWTEST_F(SessionStubRotationTest, HandleUpdateRotationChangeListenerRegistered, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    data.WriteUint32(0);
    data.WriteBool(false);
    auto result = session_->HandleUpdateRotationChangeListenerRegistered(data, reply);
    ASSERT_EQ(result, ERR_NONE);
    result = session_->HandleUpdateRotationChangeListenerRegistered(data, reply);
    ASSERT_EQ(result, ERR_INVALID_DATA);
}
} // namespace
} // namespace Rosen
} // namespace OHOS
