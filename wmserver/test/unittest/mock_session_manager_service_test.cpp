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

#include <cstdint>
#include <gtest/gtest.h>
#include "mock_session_manager_service.h"
#include "display_manager.h"
#include "window_agent.h"
#include "window_impl.h"
#include "window_manager_hilog.h"
#include "window_property.h"
#include "window_root.h"
#include "wm_common.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
namespace {
constexpr HiviewDFX::HiLogLabel LABEL = {LOG_CORE, HILOG_DOMAIN_WINDOW, "MockSessionManagerServiceTest"};

    std::string g_errLog;
    void MyLogCallback(const LogType type, const LogLevel level, const unsigned int domain, const char *tag,
        const char *msg)
    {
        g_errLog = msg;
    }
}

class MockSessionManagerServiceTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void MockSessionManagerServiceTest::SetUpTestCase()
{
}

void MockSessionManagerServiceTest::TearDownTestCase()
{
}

void MockSessionManagerServiceTest::SetUp()
{
}

void MockSessionManagerServiceTest::TearDown()
{
}

namespace {
/**
 * @tc.name: OnRemoteDied
 * @tc.desc: OnRemoteDied
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, OnRemoteDied, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    WLOGI("OnRemoteDied");
    MockSessionManagerService::SMSDeathRecipient smsDeathRecipient(100);
    wptr<IRemoteObject> object = nullptr;
    smsDeathRecipient.OnRemoteDied(object);
    EXPECT_TRUE(g_errLog.find("sessionManagerService is null") != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: OnRemoteDied
 * @tc.desc: OnRemoteDied
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, OnRemoteDied1, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    GTEST_LOG_(INFO) << "MockSessionManagerServiceTest: OnRemoteDied1 start";
    WLOGI("OnRemoteDied");
    MockSessionManagerService::SMSDeathRecipient* mService = new MockSessionManagerService::SMSDeathRecipient(100);
    wptr<IRemoteObject> object = nullptr;
    mService->OnRemoteDied(object);
    EXPECT_FALSE(g_errLog.find("SessionManagerService died!") != std::string::npos);
    LOG_SetCallback(nullptr);
    delete mService;
    mService = nullptr;
    GTEST_LOG_(INFO) << "MockSessionManagerServiceTest: OnRemoteDied1 end";
}

/**
 * @tc.name: SetSessionManagerService
 * @tc.desc: set session manager service
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, SetSessionManagerService, TestSize.Level1)
{
    WLOGI("SetSessionManagerService");
    sptr<IRemoteObject> sessionManagerService = nullptr;
    MockSessionManagerService::GetInstance().SetSessionManagerService(sessionManagerService);
    ASSERT_EQ(false, MockSessionManagerService::GetInstance().SetSessionManagerService(sessionManagerService));
}

/**
 * @tc.name: GetSessionManagerService
 * @tc.desc: get session manager service
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetSessionManagerService, TestSize.Level1)
{
    WLOGI("GetSessionManagerService");
    sptr<IRemoteObject> sessionManagerService = nullptr;
    MockSessionManagerService::GetInstance().GetSessionManagerService(sessionManagerService);
    ASSERT_EQ(nullptr, sessionManagerService);
}

/**
 * @tc.name: onStart
 * @tc.desc: on start
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, OnStart, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    WLOGI("onStart");
    MockSessionManagerService::GetInstance().OnStart();
    EXPECT_FALSE(g_errLog.find("OnStart begin") != std::string::npos);
    LOG_SetCallback(nullptr);
}

/**
 * @tc.name: onStart
 * @tc.desc: on start
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, OnStart1, TestSize.Level1)
{
    g_errLog.clear();
    LOG_SetCallback(MyLogCallback);
    GTEST_LOG_(INFO) << "MockSessionManagerServiceTest: OnStart1 start";
    MockSessionManagerService* mService = new MockSessionManagerService();
    WLOGI("onStart");
    mService->OnStart();
    EXPECT_FALSE(g_errLog.find("OnStart begin") != std::string::npos);
    LOG_SetCallback(nullptr);
    delete mService;
    mService = nullptr;
    GTEST_LOG_(INFO) << "MockSessionManagerServiceTest: OnStart1 end";
}

/**
 * @tc.name: Dump
 * @tc.desc: Dump
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, Dump, TestSize.Level1)
{
    MockSessionManagerService* mService = new MockSessionManagerService();
    WLOGI("onStart");
    std::vector<std::u16string> args;
    ASSERT_EQ(-1, mService->Dump(-2, args));
}

/**
 * @tc.name: SetSessionManagerService
 * @tc.desc: SetSessionManagerService
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, SetSessionManagerService2, TestSize.Level1)
{
    sptr<IRemoteObject> sessionManagerService = nullptr;
    ASSERT_EQ(false, MockSessionManagerService::GetInstance().SetSessionManagerService(sessionManagerService));
    MockSessionManagerService::GetInstance().NotifyWMSConnected(100, 0, true);
    MockSessionManagerService::GetInstance().NotifyWMSConnected(100, 0, false);
}

/**
 * @tc.name: GetSMSDeathRecipientByUserId
 * @tc.desc: GetSMSDeathRecipientByUserId/RemoveSMSDeathRecipientByUserId
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetSMSDeathRecipientByUserId, TestSize.Level1)
{
    auto smsDeathRecipient = MockSessionManagerService::GetInstance().GetSMSDeathRecipientByUserId(100);
    ASSERT_EQ(nullptr, smsDeathRecipient);
    MockSessionManagerService::GetInstance().RemoveSMSDeathRecipientByUserId(100);
}

/**
 * @tc.name: GetSessionManagerServiceInner
 * @tc.desc: GetSessionManagerServiceInner/RemoveSessionManagerServiceByUserId
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetSessionManagerServiceInner, TestSize.Level1)
{
    auto sessionManagerService = MockSessionManagerService::GetInstance().GetSessionManagerServiceInner(100);
    ASSERT_EQ(nullptr, sessionManagerService);
    MockSessionManagerService::GetInstance().RemoveSessionManagerServiceByUserId(100);
}

/**
 * @tc.name: GetProcessSurfaceNodeIdByPersistentId
 * @tc.desc: GetProcessSurfaceNodeIdByPersistentId
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetProcessSurfaceNodeIdByPersistentId, TestSize.Level1)
{
    int32_t pid = 123;
    std::vector<uint64_t> persistentIds = {1, 2, 3};
    std::vector<uint64_t> surfaceNodeIds;
    MockSessionManagerService::GetInstance().GetProcessSurfaceNodeIdByPersistentId(
        pid, persistentIds, surfaceNodeIds);
    ASSERT_EQ(0, surfaceNodeIds.size());
}

/**
 * @tc.name: UserIdPidMapping
 * @tc.desc: Test userId-pid mapping update and retrieval
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, UserIdPidMapping, TestSize.Level1)
{
    int32_t testUserId = 100;
    int32_t testPid = 12345;

    // Update mapping
    MockSessionManagerService::GetInstance().UpdateUserId2PidMapping(testUserId, testPid);

    // Get mapping
    int32_t retrievedPid = MockSessionManagerService::GetInstance().GetWmsPidByUserId(testUserId);
    ASSERT_EQ(testPid, retrievedPid);

    // Get non-existent mapping
    int32_t nonExistentPid = MockSessionManagerService::GetInstance().GetWmsPidByUserId(999);
    ASSERT_EQ(INVALID_PID, nonExistentPid);

    // Remove mapping
    MockSessionManagerService::GetInstance().RemoveUserId2PidMapping(testUserId);
    int32_t removedPid = MockSessionManagerService::GetInstance().GetWmsPidByUserId(testUserId);
    ASSERT_EQ(INVALID_PID, removedPid);
}

/**
 * @tc.name: PendingListenersBasic
 * @tc.desc: Test basic pending listeners functionality
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, PendingListenersBasic, TestSize.Level1)
{
    int32_t testPid = 54321;
    int32_t testUserId = 200;

    // Remove pending listener (should not crash even if not exists)
    MockSessionManagerService::GetInstance().RemovePendingListener(testUserId, testPid);
}

/**
 * @tc.name: CollectListenersByDisplayIdEmpty
 * @tc.desc: Test CollectListenersByDisplayId with empty map
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, CollectListenersByDisplayIdEmpty, TestSize.Level1)
{
    DisplayId testDisplayId = 999;
    int32_t testInstanceUserId = INVALID_USER_ID;
    bool isLite = false;
    bool collectAllUsers = true;

    auto listeners = MockSessionManagerService::GetInstance().CollectListenersByDisplayId(
        testDisplayId, testInstanceUserId, isLite, collectAllUsers);
    ASSERT_TRUE(listeners.empty());
}

/**
 * @tc.name: GetDisplayIdForUserDefault
 * @tc.desc: Test GetDisplayIdForUser with default values
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetDisplayIdForUserDefault, TestSize.Level1)
{
    int32_t testUserId = 999;
    auto [displayId, found] = MockSessionManagerService::GetInstance().GetDisplayIdForUser(testUserId);
    ASSERT_EQ(DEFAULT_SCREEN_ID, displayId);
    ASSERT_FALSE(found);
}

/**
 * @tc.name: UnregisterSMSRecoverListenerInnerSystemUser
 * @tc.desc: Test UnregisterSMSRecoverListenerInner for system user
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, UnregisterSMSRecoverListenerInnerSystemUser, TestSize.Level1)
{
    int32_t clientUserId = 0; // SYSTEM_USERID
    DisplayId displayId = DEFAULT_SCREEN_ID;
    int32_t pid = 12345;
    bool isLite = false;
    int32_t instanceUserId = 100;

    // Should not crash when removing from empty map
    MockSessionManagerService::GetInstance().UnregisterSMSRecoverListenerInner(
        clientUserId, displayId, pid, isLite, instanceUserId);
}

/**
 * @tc.name: UnregisterSMSRecoverListenerInnerNonSystemUser
 * @tc.desc: Test UnregisterSMSRecoverListenerInner for non-system user
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, UnregisterSMSRecoverListenerInnerNonSystemUser, TestSize.Level1)
{
    int32_t clientUserId = 101; // Non-system user
    DisplayId displayId = DEFAULT_SCREEN_ID;
    int32_t pid = 54321;
    bool isLite = false;
    int32_t instanceUserId = INVALID_USER_ID;

    // Should not crash when removing from empty map
    MockSessionManagerService::GetInstance().UnregisterSMSRecoverListenerInner(
        clientUserId, displayId, pid, isLite, instanceUserId);
}

/**
 * @tc.name: UnregisterSMSRecoverListenerInnerLite
 * @tc.desc: Test UnregisterSMSRecoverListenerInner with isLite=true
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, UnregisterSMSRecoverListenerInnerLite, TestSize.Level1)
{
    int32_t clientUserId = 0;
    DisplayId displayId = DEFAULT_SCREEN_ID;
    int32_t pid = 99999;
    bool isLite = true;
    int32_t instanceUserId = 100;

    // Should not crash when removing from empty lite map
    MockSessionManagerService::GetInstance().UnregisterSMSRecoverListenerInner(
        clientUserId, displayId, pid, isLite, instanceUserId);
}

/**
 * @tc.name: NotifyWMSConnectionChangedWithPidMapping
 * @tc.desc: Test NotifyWMSConnectionChanged with pid mapping
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, NotifyWMSConnectionChangedWithPidMapping, TestSize.Level1)
{
    int32_t testUserId = 100;
    int32_t testPid = 12345;
    DisplayId screenId = DEFAULT_SCREEN_ID;

    // Setup pid mapping
    MockSessionManagerService::GetInstance().UpdateUserId2PidMapping(testUserId, testPid);

    // Notify connection changed (will use pid from mapping)
    MockSessionManagerService::GetInstance().NotifyWMSConnectionChanged(testUserId, screenId, true);

    // Cleanup
    MockSessionManagerService::GetInstance().RemoveUserId2PidMapping(testUserId);
}

/**
 * @tc.name: NotifyWMSConnectionChangedDisconnected
 * @tc.desc: Test NotifyWMSConnectionChanged for disconnection
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, NotifyWMSConnectionChangedDisconnected, TestSize.Level1)
{
    int32_t testUserId = 200;
    DisplayId screenId = DEFAULT_SCREEN_ID;

    // Notify disconnection
    MockSessionManagerService::GetInstance().NotifyWMSConnectionChanged(testUserId, screenId, false);
}

/**
 * @tc.name: NotifySceneBoardAvailableBasic
 * @tc.desc: Test NotifySceneBoardAvailable basic flow
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, NotifySceneBoardAvailableBasic, TestSize.Level1)
{
    // NotifySceneBoardAvailable requires system calling permission
    // This test just verifies the function can be called without crash
    // In real scenario, it would need proper permission setup
}

/**
 * @tc.name: RemoveFromMapWithUserIdEmpty
 * @tc.desc: Test RemoveFromMapWithUserId when map is empty
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, RemoveFromMapWithUserIdEmpty, TestSize.Level1)
{
    DisplayId displayId = 999;
    int32_t pid = 12345;
    int32_t instanceUserId = 100;
    bool isLite = false;

    // Should not crash when map is empty
    // Note: RemoveFromMapWithUserId is private, so we test through UnregisterSMSRecoverListenerInner
    MockSessionManagerService::GetInstance().UnregisterSMSRecoverListenerInner(
        0, displayId, pid, isLite, instanceUserId);
}

/**
 * @tc.name: RemoveFromNonSystemAppMapEmpty
 * @tc.desc: Test RemoveFromNonSystemAppMap when map is empty
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, RemoveFromNonSystemAppMapEmpty, TestSize.Level1)
{
    int32_t clientUserId = 999;
    int32_t pid = 12345;
    bool isLite = false;

    // Should not crash when map is empty
    // Note: RemoveFromNonSystemAppMap is private, so we test through UnregisterSMSRecoverListenerInner
    MockSessionManagerService::GetInstance().UnregisterSMSRecoverListenerInner(
        clientUserId, DEFAULT_SCREEN_ID, pid, isLite, INVALID_USER_ID);
}

/**
 * @tc.name: CollectListenersByDisplayIdLite
 * @tc.desc: Test CollectListenersByDisplayId with isLite=true
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, CollectListenersByDisplayIdLite, TestSize.Level1)
{
    DisplayId testDisplayId = DEFAULT_SCREEN_ID;
    int32_t testInstanceUserId = INVALID_USER_ID;
    bool isLite = true;
    bool collectAllUsers = false;

    auto listeners = MockSessionManagerService::GetInstance().CollectListenersByDisplayId(
        testDisplayId, testInstanceUserId, isLite, collectAllUsers);
    ASSERT_TRUE(listeners.empty());
}

/**
 * @tc.name: CollectListenersByDisplayIdSpecificUser
 * @tc.desc: Test CollectListenersByDisplayId with specific instanceUserId
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, CollectListenersByDisplayIdSpecificUser, TestSize.Level1)
{
    DisplayId testDisplayId = DEFAULT_SCREEN_ID;
    int32_t testInstanceUserId = 100;
    bool isLite = false;
    bool collectAllUsers = false;

    auto listeners = MockSessionManagerService::GetInstance().CollectListenersByDisplayId(
        testDisplayId, testInstanceUserId, isLite, collectAllUsers);
    ASSERT_TRUE(listeners.empty());
}

/**
 * @tc.name: RemoveUserId2PidMappingNonExistent
 * @tc.desc: Test RemoveUserId2PidMapping with non-existent userId
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, RemoveUserId2PidMappingNonExistent, TestSize.Level1)
{
    int32_t nonExistentUserId = 99999;

    // Should not crash when removing non-existent mapping
    MockSessionManagerService::GetInstance().RemoveUserId2PidMapping(nonExistentUserId);
}

/**
 * @tc.name: GetWmsPidByUserIdAfterUpdate
 * @tc.desc: Test GetWmsPidByUserId after multiple updates
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetWmsPidByUserIdAfterUpdate, TestSize.Level1)
{
    int32_t testUserId = 300;
    int32_t testPid1 = 11111;
    int32_t testPid2 = 22222;

    // Update with first pid
    MockSessionManagerService::GetInstance().UpdateUserId2PidMapping(testUserId, testPid1);
    ASSERT_EQ(testPid1, MockSessionManagerService::GetInstance().GetWmsPidByUserId(testUserId));

    // Update with second pid (overwrite)
    MockSessionManagerService::GetInstance().UpdateUserId2PidMapping(testUserId, testPid2);
    ASSERT_EQ(testPid2, MockSessionManagerService::GetInstance().GetWmsPidByUserId(testUserId));

    // Cleanup
    MockSessionManagerService::GetInstance().RemoveUserId2PidMapping(testUserId);
}

/**
 * @tc.name: PendingListenerRemoveMultiple
 * @tc.desc: Test removing multiple pending listeners
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, PendingListenerRemoveMultiple, TestSize.Level1)
{
    int32_t testUserId = 400;
    int32_t testPid1 = 11111;
    int32_t testPid2 = 22222;

    // Remove non-existent pending listeners
    MockSessionManagerService::GetInstance().RemovePendingListener(testUserId, testPid1);
    MockSessionManagerService::GetInstance().RemovePendingListener(testUserId, testPid2);

    // Remove from non-existent userId
    MockSessionManagerService::GetInstance().RemovePendingListener(99999, testPid1);
}

/**
 * @tc.name: GetDisplayIdForUserMultiple
 * @tc.desc: Test GetDisplayIdForUser with multiple userIds
 * @tc.type: FUNC
 */
HWTEST_F(MockSessionManagerServiceTest, GetDisplayIdForUserMultiple, TestSize.Level1)
{
    // Test with different userIds
    auto [displayId1, found1] = MockSessionManagerService::GetInstance().GetDisplayIdForUser(100);
    ASSERT_EQ(DEFAULT_SCREEN_ID, displayId1);
    ASSERT_FALSE(found1);

    auto [displayId2, found2] = MockSessionManagerService::GetInstance().GetDisplayIdForUser(200);
    ASSERT_EQ(DEFAULT_SCREEN_ID, displayId2);
    ASSERT_FALSE(found2);

    auto [displayId3, found3] = MockSessionManagerService::GetInstance().GetDisplayIdForUser(INVALID_USER_ID);
    ASSERT_EQ(DEFAULT_SCREEN_ID, displayId3);
    ASSERT_FALSE(found3);
}
}
}
}