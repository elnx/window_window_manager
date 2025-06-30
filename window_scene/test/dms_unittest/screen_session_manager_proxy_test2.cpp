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
 
#include <common/rs_rect.h>
#include <gtest/gtest.h>
#include <iremote_broker.h>
#include <transaction/rs_marshalling_helper.h>
 
#include "zidl/screen_session_manager_proxy.h"
#include "mock/mock_message_parcel.h"
#include "iremote_object_mocker.h"
 
using namespace testing;
using namespace testing::ext;
 
namespace OHOS ::Rosen {
class ScreenSessionManagerProxyTest2 : public testing::Test {
public:
    static void SetUpTestSuite();
    void SetUp() override;
    void TearDown() override;
    sptr<ScreenSessionManagerProxy> screenSessionManagerProxy;
};
 
void ScreenSessionManagerProxyTest2::SetUpTestSuite()
{
}
 
void ScreenSessionManagerProxyTest2::SetUp()
{
}
 
void ScreenSessionManagerProxyTest2::TearDown()
{
}
 
namespace {
/**
 * @tc.name: SetPrimaryDisplaySystemDpi
 * @tc.desc: SetPrimaryDisplaySystemDpi
 * @tc.type: FUNC
 */
HWTEST_F(ScreenSessionManagerProxyTest2, SetPrimaryDisplaySystemDpi, Function | SmallTest | Level1)
{
    MockMessageParcel::ClearAllErrorFlag();
    float dpi = 2.2f;
 
    // remote == nullptr
    auto proxy = sptr<ScreenSessionManagerProxy>::MakeSptr(nullptr);
    proxy->SetPrimaryDisplaySystemDpi(dpi);
 
    // WriteInterfaceToken failed
    sptr<MockIRemoteObject> remoteMocker = sptr<MockIRemoteObject>::MakeSptr();
    proxy = sptr<ScreenSessionManagerProxy>::MakeSptr(remoteMocker);
    MockMessageParcel::ClearAllErrorFlag();
    MockMessageParcel::SetWriteInterfaceTokenErrorFlag(true);
    ASSERT_NE(proxy, nullptr);
    auto ret = proxy->SetPrimaryDisplaySystemDpi(dpi);
    EXPECT_EQ(DMError::DM_ERROR_WRITE_INTERFACE_TOKEN_FAILED, ret);
    MockMessageParcel::SetWriteInterfaceTokenErrorFlag(false);
 
    // WriteFloat failed
    MockMessageParcel::SetWriteFloatErrorFlag(true);
    ret = proxy->SetPrimaryDisplaySystemDpi(dpi);
    EXPECT_EQ(ret, DMError::DM_ERROR_IPC_FAILED);
    MockMessageParcel::SetWriteFloatErrorFlag(false);
 
    // SendRequest failed
    ASSERT_NE(proxy, nullptr);
    remoteMocker->SetRequestResult(ERR_INVALID_DATA);
    ret = proxy->SetPrimaryDisplaySystemDpi(dpi);
    EXPECT_EQ(ret, DMError::DM_ERROR_IPC_FAILED);
    remoteMocker->SetRequestResult(ERR_NONE);
 
    // Pass all
    ret = proxy->SetPrimaryDisplaySystemDpi(dpi);
    EXPECT_EQ(ret, DMError::DM_OK);
}
} // namespace
} // namespace OHOS::Rosen