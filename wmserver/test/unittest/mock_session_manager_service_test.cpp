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
* @tc.name: GetSceneSessionManagerInner02
* @tc.desc: test the function of GetSceneSessionManagerInner
* @tc.type: FUNC
*/
HWTEST_F(MockSessionManagerServiceTest, GetSceneSessionManagerInner02, TestSize.Level1)
{
   MockSessionManagerService mockMockSms;
   int32_t userId = 100;
   bool isLite = true;
   mockMockSms.scenSessionManagerLiteMap_.clear();
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId)).WillOnce(Return(nullptr));
   sptr<IRemoteObject> result = mockMockSms.MockSessionManagerService::GetSceneSessionManagerInner(userId, isLite);
   EXPECT_EQ(result, nullptr);

   // GetSceneSessionManagerInner 不为 nullptr，但 iface_cast 失败
   sptr<IRemoteObject> mockSessionMangerService = sptr<IRemoteObjectMocker>::MakeSptr();
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId)).WillOnce(Return(mockSessionMangerService));
   result = mockMockSms.MockSessionManagerService::GetSceneSessionManagerInner(userId, isLite);
   EXPECT_EQ(result, nullptr);
}

/**
* @tc.name: GetSceneSessionManagerByUserIdImpl
* @tc.desc: test the function of GetSceneSessionManagerByUserIdImpl
* @tc.type: FUNC
*/
HWTEST_F(MockSessionManagerServiceTest, GetSceneSessionManagerByUserIdImpl, TestSize.Level1)
{
   MockSessionManagerService mockMockSms;
   int32_t userId = 100;
   bool isLite = true;
   bool checkClient = true;
   sptr<ISceneSessionMangerLite> result;
   // checkClient 为 true， CheckClientIsSystemUser 返回错误码
   EXPECT_CALL(mockMockSms, CheckClientIsSystemUser()).WillOnce(Return(ERR_INVALID_VALUE));
   ErrCode err = mockMockSms.GetSceneSessionManagerByUserIdImpl(userId, result, isLite, checkClient);
   EXPECT_EQ(err, ERR_INVALID_VALUE);
   EXPECT_EQ(result, nullptr);
   checkClient = false;

   // GetSceneSessionManagerInner 返回 nullptr
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId, isLite)).WillOnce(Return(nullptr));
   err = mockMockSms.GetSceneSessionManagerByUserIdImpl(userId, result, isLite, checkClient);
   EXPECT_EQ(err, ERR_DEAD_OBJECT);
   EXPECT_EQ(result, nullptr);

   sptr<IRemoteObject> mockRemoteObject = SceneSessionManagerLite::GetInstance().AsObject();
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId, isLite)).WillOnce(Return(mockRemoteObject));
   err = mockMockSms.GetSceneSessionManagerByUserIdImpl<ISceneSessionMangerLite>(userId, result, isLite, checkClient);
   EXPECT_EQ(result, ERR_OK);
}

/**
* @tc.name: GetSceneSessionManagerByClient
* @tc.desc: test the function of GetSceneSessionManagerByClient
* @tc.type: FUNC
*/
HWTEST_F(MockSessionManagerServiceTest, GetSceneSessionManagerByClient, TestSize.Level1)
{
   MockMockSessionManagerService mockMockSms;
   int32_t userId = 100;
   sptr<IRemoteObject> sceneSessionManger = nullptr;
   // 调用者不是系统用户， 返回错误码
   EXPECT_CALL(mockMockSms, CheckClientIsSystemUser()).WillOnce(Return(ERR_INVALID_VALUE));
   ErrCode result = mockMockSms.GetSceneSessionManagerByClient(userId, sceneSessionManger);

   EXPECT_EQ(result, ERR_INVALID_VALUE);
   EXPECT_EQ(sceneSessionManger, nullptr);
   // 调用者是系统用户， GetSceneSessionManagerByClient 返回 nullptr
   EXPECT_CALL(mockMockSms, CheckClientIsSystemUser()).WillOnce(Return(ERR_OK));

   sptr<IRemoteObject> mockRemoteObject = sptr<IRemoteObjectMocker>::MakeSptr();
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId, false)).WillOnce(Return(mockRemoteObject));
   result = mockMockSms.GetSceneSessionManagerByClient(userId, sceneSessionManger);
   EXPECT_EQ(result, ERR_OK);
   EXPECT_EQ(sceneSessionManger, nullptr);
}

/**
* @tc.name: GetSceneSessionManagerLiteByClient
* @tc.desc: test the function of GetSceneSessionManagerLiteByClient
* @tc.type: FUNC
*/
HWTEST_F(MockSessionManagerServiceTest, GetSceneSessionManagerLiteByClient, TestSize.Level1)
{
   MockMockSessionManagerService mockMockSms;
   int32_t userId = 100;
   sptr<IRemoteObject> sceneSessionManger = nullptr;
   // 调用者不是系统用户， 返回错误码
   EXPECT_CALL(mockMockSms, CheckClientIsSystemUser()).WillOnce(Return(ERR_INVALID_VALUE));
   ErrCode result = mockMockSms.GetSceneSessionManagerLiteByClient(userId, sceneSessionManger);

   EXPECT_EQ(result, ERR_INVALID_VALUE);
   EXPECT_EQ(sceneSessionManger, nullptr);
   // 调用者是系统用户， GetSceneSessionManagerLiteByClient 返回 nullptr
   EXPECT_CALL(mockMockSms, CheckClientIsSystemUser()).WillOnce(Return(ERR_OK));
   sptr<IRemoteObject> mockRemoteObject = sptr<IRemoteObjectMocker>::MakeSptr();
   EXPECT_CALL(mockMockSms, GetSceneSessionManagerInner(userId, false)).WillOnce(Return(mockRemoteObject));
   result = mockMockSms.GetSceneSessionManagerLiteByClient(userId, sceneSessionManger);
   EXPECT_EQ(result, ERR_OK);
   EXPECT_EQ(sceneSessionManger, nullptr);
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
* @tc.name: GetSessionManagerServiceByUserId
* @tc.desc: GetSessionManagerServiceByUserId/RemoveSessionManagerServiceByUserId
* @tc.type: FUNC
*/
HWTEST_F(MockSessionManagerServiceTest, GetSessionManagerServiceByUserId, TestSize.Level1)
{
   auto sessionManagerService = MockSessionManagerService::GetInstance().GetSessionManagerServiceByUserId(100);
   ASSERT_EQ(nullptr, sessionManagerService);
   MockSessionManagerService::GetInstance().RemoveSessionManagerServiceByUserId(100);
}

/**
* @tc.name: GetSessionManagerServiceByUserId
* @tc.desc: GetSessionManagerServiceByUserId/RemoveSessionManagerServiceByUserId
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
}
}
}