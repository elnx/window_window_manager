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
#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include "scene_system_ability_listener.h"
#include "system_ability_definition.h"
#include "res_type.h"
using namespace testing;
using namespace testing::ext;
namespace OHOS {
namespace Rosen {
class MockSceneSystemAbilityListener : public SceneSystemAbilityListener {
public:
    explicit MockSceneSystemAbilityListener(const SCBThreadInfo& info) : SceneSystemAbilityListener(info) {};
    MOCK_METHOD(void, ReportDataAdapter, (uint32_t resType, int64_t value, \
        (const std::unordered_map<std::string, std::string>& mapPayload)), (override));
};

class SceneSystemAbilityListenerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    void SetUp() override;
    void TearDown() override;
};

void SceneSystemAbilityListenerTest::SetUpTestCase()
{
}

void SceneSystemAbilityListenerTest::TearDownTestCase()
{
}

void SceneSystemAbilityListenerTest::SetUp()
{
}

void SceneSystemAbilityListenerTest::TearDown()
{
}

HWTEST_F(SceneSystemAbilityListenerTest, OnAddSystemAbilityTest, Function | SmallTest | Level2)
{
    std::string scbUid = std::to_string(12);
    std::string scbPid = std::to_string(34);
    std::string scbTid = std::to_string(56);
    std::string ssmTid = std::to_string(78);
    std::string scbBundleName = "scb";
    std::string ssmThreadName = "ssm";
    OHOS::Rosen::SCBThreadInfo threadInfo = {.scbUid_ = scbUid, .scbPid_ = scbPid, .scbTid_ = scbTid,
        .ssmTid_ = ssmTid, .scbBundleName_ = scbBundleName, .ssmThreadName_ = ssmThreadName};
    MockSceneSystemAbilityListener listener(threadInfo);
    EXPECT_CALL(listener, ReportDataAdapter(_, _, _)).Times(0);
    listener.OnAddSystemAbility(RENDER_SERVICE, "");
    std::unordered_map<std::string, std::string> payload1 {
        { "pid", scbPid },
        { "tid", scbTid },
        { "uid", scbUid },
        { "bundleName", scbBundleName },
    };
    std::unordered_map<std::string, std::string> payload2 = {
        {"pid", scbPid},
        {"tid", ssmTid},
        {"uid", scbUid},
        {"extType", "10002"},
        {"cgroupPrio", "1"},
        {"isSa", "0"},
        {"threadName", ssmThreadName}};
    EXPECT_CALL(listener, \
        ReportDataAdapter(OHOS::ResourceSchedule::ResType::RES_TYPE_REPORT_SCENE_BOARD, 0, payload1)).Times(1);
    EXPECT_CALL(listener, \
        ReportDataAdapter(OHOS::ResourceSchedule::ResType::RES_TYPE_KEY_PERF_SCENE, 2, payload2)).Times(1);
    listener.OnAddSystemAbility(RES_SCHED_SYS_ABILITY_ID, "");
}
}
}