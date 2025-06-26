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
#include <gtest/gtest.h>
#include <gmock/gmock.h>
#include <bundle_mgr_interface.h>
#include <filesystem>
#include <fstream>

#include "mock_resource_manager.h"
#include "starting_window.h"

using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace AppExecFwk {
class MockIBundleMgr : public IBundleMgr {
public:
    MockIBundleMgr() = default;
    virtual ~MockIBundleMgr() = default;
    MOCK_METHOD4(QueryAbilityInfo, bool(const Want &want, int32_t flags, int32_t userId, AbilityInfo &abilityInfo));
    virtual OHOS::sptr<OHOS::IRemoteObject> AsObject()
    {
        return nullptr;
    }
};
}

namespace Rosen {
class StartingWindowTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void StartingWindowTest::SetUpTestCase()
{
}

void StartingWindowTest::TearDownTestCase()
{
}

void StartingWindowTest::SetUp()
{
}

void StartingWindowTest::TearDown()
{
}

/**
 * @tc.name: GetBundleManager01
 * @tc.desc: GetBundleManager
 * @tc.type: FUNC
 */
HWTEST_F(StartingWindowTest, GetBundleManager01, TestSize.Level1)
{
    auto bundleMgr = StartingWindow::GetBundleManager();
    EXPECT_NE(bundleMgr, nullptr);
}

/**
 * @tc.name: CreateResourceManager01
 * @tc.desc: CreateResourceManager
 * @tc.type: FUNC
 */
HWTEST_F(StartingWindowTest, CreateResourceManager01, TestSize.Level1)
{
    std::shared_ptr<AppExecFwk::AbilityInfo> abilityInfo = nullptr;
    auto ref = StartingWindow::CreateResourceManager(abilityInfo);
    EXPECT_EQ(ref, nullptr);

    abilityInfo = std::make_shared<AppExecFwk::AbilityInfo>();
    abilityInfo->bundleName = "com.ohos.test.bundleName";
    abilityInfo->moduleName = "com.ohos.test.moduleName";
    abilityInfo->hapPath = "data/resource/testHapPath";

    ref = StartingWindow::CreateResourceManager(abilityInfo);
    EXPECT_NE(ref, nullptr);
    EXPECT_EQ(ref->bundleInfo.first, abilityInfo->bundleName);
    EXPECT_EQ(ref->bundleInfo.second, abilityInfo->moduleName);
}

/**
 * @tc.name: GetAbilityInfoFromBMS01
 * @tc.desc: GetAbilityInfoFromBMS
 * @tc.type: FUNC
 */
HWTEST_F(StartingWindowTest, GetAbilityInfoFromBMS01, TestSize.Level1)
{
    auto ref = StartingWindow::GetAbilityInfoFromBMS(nullptr, nullptr);
    EXPECT_EQ(ref, nullptr);

    sptr<WindowTransitionInfo> winInfo = sptr<WindowTransitionInfo>::MakeSptr();
    sptr<WindowNode> node = StartingWindow::CreateWindowNode(winInfo, 1);
    node->abilityInfo_.abilityName_ = "com.ohos.test.abilityName";
    node->abilityInfo_.bundleName_ = "com.ohos.test.bundleName";
    ASSERT_NE(node, nullptr);
    ref = StartingWindow::GetAbilityInfoFromBMS(node, nullptr);
    EXPECT_EQ(ref, nullptr);

    auto mockBundleMgr = sptr<AppExecFwk::MockIBundleMgr>::MakeSptr();
    EXPECT_CALL(*mockBundleMgr, QueryAbilityInfo(_, _, _, _))
        .Times(1).WillOnce(Return(false));
    ref = StartingWindow::GetAbilityInfoFromBMS(node, mockBundleMgr);
    EXPECT_EQ(ref, nullptr);

    AppExecFwk::AbilityInfo abilityInfo;
    abilityInfo.name = node->abilityInfo_.abilityName_;
    EXPECT_CALL(*mockBundleMgr, QueryAbilityInfo(_, _, _, _))
        .Times(1).WillOnce(DoAll(
            SetArgReferee<3>(abilityInfo),
            Return(true)));
    ref = StartingWindow::GetAbilityInfoFromBMS(node, mockBundleMgr);
    EXPECT_NE(ref, nullptr);
    EXPECT_EQ(ref->name, node->abilityInfo_.abilityName_);
}
} // namespace Rosen
} // namespace OHOS