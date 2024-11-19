/*
 * Copyright (c) 2023 Huawei Device Co., Ltd.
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
#include "display_manager_adapter_lite.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class DisplayManagerAdapterLiteTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void DisplayManagerAdapterLiteTest::SetUpTestCase()
{
}

void DisplayManagerAdapterLiteTest::TearDownTestCase()
{
}

void DisplayManagerAdapterLiteTest::SetUp()
{
}

void DisplayManagerAdapterLiteTest::TearDown()
{
}

namespace {
/**
 * @tc.name: OnRemoteDied
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, OnRemoteDied, Function | SmallTest | Level2)
{
    sptr<IRemoteObject::DeathRecipient> dmsDeath_ = nullptr;
    dmsDeath_ = new(std::nothrow) DMSDeathRecipientLite(SingletonContainer::Get<DisplayManagerAdapterLite>());
    dmsDeath_->OnRemoteDied(nullptr);
    ASSERT_NE(dmsDeath_, nullptr);
}

/**
 * @tc.name: OnRemoteDied01
 * @tc.desc: test nullptr
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, OnRemoteDied01, Function | SmallTest | Level2)
{
    sptr<IRemoteObject::DeathRecipient> dmsDeath_ = nullptr;
    dmsDeath_ = new(std::nothrow) DMSDeathRecipientLite(SingletonContainer::Get<DisplayManagerAdapterLite>());
    SingletonContainer::Get<DisplayManagerAdapterLite>().InitDMSProxy();
    sptr<IRemoteObject> obj =
        SingletonContainer::Get<DisplayManagerAdapterLite>().displayManagerServiceProxy_->AsObject();
    wptr<IRemoteObject> wptrDeath = obj;
    dmsDeath_->OnRemoteDied(wptrDeath);
    ASSERT_NE(dmsDeath_, nullptr);
}

/**
 * @tc.name: Clear
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, Clear, Function | SmallTest | Level2)
{
    SingletonContainer::Get<DisplayManagerAdapterLite>().InitDMSProxy();
    SingletonContainer::Get<DisplayManagerAdapterLite>().Clear();
    ASSERT_FALSE(SingletonContainer::Get<DisplayManagerAdapterLite>().isProxyValid_);
}

/**
 * @tc.name: Clear01
 * @tc.desc: test success
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, Clear01, Function | SmallTest | Level2)
{
    SingletonContainer::Get<DisplayManagerAdapterLite>().InitDMSProxy();
    SingletonContainer::Get<DisplayManagerAdapterLite>().displayManagerServiceProxy_ = nullptr;
    SingletonContainer::Get<DisplayManagerAdapterLite>().Clear();
    ASSERT_FALSE(SingletonContainer::Get<DisplayManagerAdapterLite>().isProxyValid_);
}

/**
 * @tc.name: WakeUpBegin
 * @tc.desc: test WakeUpBegin
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, WakeUpBegin, Function | SmallTest | Level2)
{
    PowerStateChangeReason reason = PowerStateChangeReason{0};
    bool ret = SingletonContainer::Get<DisplayManagerAdapterLite>().WakeUpBegin(reason);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: WakeUpEnd
 * @tc.desc: test WakeUpEnd
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, WakeUpEnd, Function | SmallTest | Level2)
{
    bool ret = SingletonContainer::Get<DisplayManagerAdapterLite>().WakeUpEnd();
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: SuspendBegin
 * @tc.desc: test SuspendBegin
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, SuspendBegin, Function | SmallTest | Level2)
{
    PowerStateChangeReason reason = PowerStateChangeReason{0};
    bool ret = SingletonContainer::Get<DisplayManagerAdapterLite>().SuspendBegin(reason);
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: SuspendEnd
 * @tc.desc: test SuspendEnd
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, SuspendEnd, Function | SmallTest | Level2)
{
    bool ret = SingletonContainer::Get<DisplayManagerAdapterLite>().SuspendEnd();
    ASSERT_TRUE(ret);
}

/**
 * @tc.name: SetDisplayState
 * @tc.desc: test SetDisplayState
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, SetDisplayState, Function | SmallTest | Level2)
{
    DisplayState state = DisplayState{1};
    bool ret = SingletonContainer::Get<DisplayManagerAdapterLite>().SetDisplayState(state);
    ASSERT_FALSE(ret);
}


/**
 * @tc.name: GetVirtualScreenFlag
 * @tc.desc: test GetVirtualScreenFlag
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerAdapterLiteTest, GetVirtualScreenFlag, Function | SmallTest | Level2)
{
    if (SceneBoardJudgement::IsSceneBoardEnabled()) {
        uint64_t screenId = 0;
        auto ret = SingletonContainer::Get<DisplayManagerAdapterLite>().GetVirtualScreenFlag(screenId);
        ASSERT_EQ(ret, VirtualScreenFlag::DEFAULT);
    }
}

/**
 * @tc.name: GetVirtualScreenFlag
 * @tc.desc: GetVirtualScreenFlag
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerLiteProxyTest, GetVirtualScreenFlag, Function | SmallTest | Level1)
{
    SingletonContainer::Get<DisplayManagerAdapterLite>().InitDMSProxy();
    sptr<IRemoteObject> impl =
        SingletonContainer::Get<DisplayManagerAdapterLite>().displayManagerServiceProxy_->AsObject();
    sptr<DisplayManagerLiteProxy> displayManagerLiteProxy = new DisplayManagerLiteProxy(impl);
    uint64_t screenId = 0;
    auto res = displayManagerLiteProxy->GetVirtualScreenFlag(screenId);
    ASSERT_EQ(res, VirtualScreenFlag::DEFAULT);
}


/**
 * @tc.name: GetVirtualScreenFlag
 * @tc.desc: GetVirtualScreenFlag
 * @tc.type: FUNC
 */
HWTEST_F(DisplayManagerTest, GetVirtualScreenFlag, Function | SmallTest | Level1)
{
    uint64_t screenId = 0;
    auto ret = DisplayManagerLite::GetInstance().GetVirtualScreenFlag(screenId);
    ASSERT_EQ(ret, VirtualScreenFlag::DEFAULT);
}

/**
 * @tc.name: OnRemoteRequest136
 * @tc.desc: normal function, TRANS_ID_GET_SCREEN_POWER
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest136, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1115;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
 
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_GET_SCREEN_POWER);
 
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest137
 * @tc.desc: normal function, TRANS_ID_SET_VIRTUAL_SCREEN_CANVAS_ROTATION
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest137, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1116;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    data.WriteBool(false);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SET_VIRTUAL_SCREEN_CANVAS_ROTATION);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest138
 * @tc.desc: normal function, TRANS_ID_SET_RESOLUTION
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest138, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1117;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    uint32_t width = 1080;
    data.WriteUint32(width);
    uint32_t height = 2560;
    data.WriteUint32(height);
    float virtualPixelRatio = 64;
    data.WriteFloat(virtualPixelRatio);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SET_RESOLUTION);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest139
 * @tc.desc: normal function, TRANS_ID_GET_DENSITY_IN_CURRENT_RESOLUTION
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest139, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1118;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_GET_DENSITY_IN_CURRENT_RESOLUTION);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest140
 * @tc.desc: normal function, TRANS_ID_SCREEN_SET_COLOR_GAMUT
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest140, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1119;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    int32_t colorGamutIdx = 64;
    data.WriteInt32(colorGamutIdx);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_COLOR_GAMUT);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest141
 * @tc.desc: normal function, TRANS_ID_SCREEN_SET_GAMUT_MAP
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest141, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1119;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    uint32_t colorGamutIdx = 64;
    data.WriteUint32(colorGamutIdx);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_GAMUT_MAP);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest142
 * @tc.desc: normal function, TRANS_ID_SCREEN_SET_COLOR_TRANSFORM
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest142, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1121;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_COLOR_TRANSFORM);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest143
 * @tc.desc: normal function, TRANS_ID_SCREEN_SET_PIXEL_FORMAT
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest143, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1122;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    int32_t pixelFormat = 64;
    data.WriteInt32(pixelFormat);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_PIXEL_FORMAT);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest144
 * @tc.desc: normal function, TRANS_ID_SCREEN_SET_HDR_FORMAT
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest144, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1123;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    int32_t modeIdx = 120;
    data.WriteInt32(modeIdx);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_HDR_FORMAT);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
 
/**
 * @tc.name: OnRemoteRequest145
 * @tc.desc: normal function
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerStubTest, OnRemoteRequest145, Function | SmallTest | Level2)
{
    MessageParcel data;
    MessageParcel reply;
    MessageOption option;
 
    data.WriteInterfaceToken(ScreenSessionManagerStub::GetDescriptor());
    ScreenId testScreenId = 1123;
    data.WriteUint64(static_cast<uint64_t>(testScreenId));
    int32_t colorSpace = 32;
    data.WriteInt32(colorSpace);
    uint32_t code = static_cast<uint32_t>(DisplayManagerMessage::TRANS_ID_SCREEN_SET_COLOR_SPACE);
    int res = stub_->OnRemoteRequest(code, data, reply, option);
    EXPECT_EQ(res, 0);
}
}
}
}
