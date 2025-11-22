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
#include <thread>
#include <chrono>
#include "rate_limited_logger.h"

using namespace testing;
using namespace testing::ext;

namespace OHOS {
namespace Rosen {
class RateLimitedLoggerTest : public testing::Test {
public:
    static void SetUpTestCase();
    static void TearDownTestCase();
    virtual void SetUp() override;
    virtual void TearDown() override;
};

void RateLimitedLoggerTest::SetUpTestCase() {}

void RateLimitedLoggerTest::TearDownTestCase() {}

void RateLimitedLoggerTest::SetUp() override {
    // Clear log records before each test
    RateLimitedLogger::getInstance().clear();
    RateLimitedLogger::getInstance().setEnabled(true);
}

void RateLimitedLoggerTest::TearDown() override {
    // Clear log records after each test
    RateLimitedLogger::getInstance().clear();
}

namespace {
// Test Case 1: First call should allow logging
TEST_F(RateLimitedLoggerTest, FirstCallShouldAllowLogging) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000; // 1 second
    int maxCount = 5;
    std::string message = "Test message";
    
    // When
    bool result = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then
    EXPECT_TRUE(result);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 1);
}

// Test Case 2: Should allow logging within the limit
TEST_F(RateLimitedLoggerTest, ShouldAllowLoggingWithinLimit) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000; // 1 second
    int maxCount = 3;
    std::string message = "Test message";
    
    // When - Log 3 times (reach the limit)
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - All calls should succeed
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    EXPECT_TRUE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 3);
}

// Test Case 3: Should reject logging when exceeding the limit
TEST_F(RateLimitedLoggerTest, ShouldRejectLoggingWhenExceedLimit) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000; // 1 second
    int maxCount = 2;
    std::string message = "Test message";
    
    // When - Log 3 times (exceed the limit)
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - First two should succeed, third should fail
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    EXPECT_FALSE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 2);
}

// Test Case 4: Should reset count after time window expires
TEST_F(RateLimitedLoggerTest, ShouldResetCountAfterTimeWindow) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 100; // 100 milliseconds (short window for testing)
    int maxCount = 2;
    std::string message = "Test message";
    
    // When - Log 2 times (reach the limit)
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - First two should succeed
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    
    // When - Wait for time window to expire
    std::this_thread::sleep_for(std::chrono::milliseconds(timeWindowMs + 10));
    
    // Then - Should be able to log again
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    EXPECT_TRUE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 1);
}

// Test Case 5: Different functions should have independent counts
TEST_F(RateLimitedLoggerTest, DifferentFunctionsShouldHaveSeparateCounts) {
    // Given
    std::string functionName1 = "function1";
    std::string functionName2 = "function2";
    int timeWindowMs = 1000;
    int maxCount = 2;
    std::string message = "Test message";
    
    // When - Log 2 times for each function
    bool result1_1 = RateLimitedLogger::getInstance().logFunction(functionName1, timeWindowMs, maxCount, message);
    bool result1_2 = RateLimitedLogger::getInstance().logFunction(functionName1, timeWindowMs, maxCount, message);
    bool result2_1 = RateLimitedLogger::getInstance().logFunction(functionName2, timeWindowMs, maxCount, message);
    bool result2_2 = RateLimitedLogger::getInstance().logFunction(functionName2, timeWindowMs, maxCount, message);
    
    // Then - All calls should succeed
    EXPECT_TRUE(result1_1);
    EXPECT_TRUE(result1_2);
    EXPECT_TRUE(result2_1);
    EXPECT_TRUE(result2_2);
    
    // Each function should have independent count
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName1), 2);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName2), 2);
}

// Test Case 6: Should reject all logging when disabled
TEST_F(RateLimitedLoggerTest, ShouldRejectAllLoggingWhenDisabled) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000;
    int maxCount = 5;
    std::string message = "Test message";
    
    // When - Disable logging
    RateLimitedLogger::getInstance().setEnabled(false);
    bool result = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - Should reject logging
    EXPECT_FALSE(result);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 0);
    
    // Restore enabled state
    RateLimitedLogger::getInstance().setEnabled(true);
}

// Test Case 7: Same function name with different messages should be treated as same function
TEST_F(RateLimitedLoggerTest, SameFunctionNameDifferentMessagesShouldBeTreatedAsSameFunction) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000;
    int maxCount = 2;
    std::string message1 = "Message 1";
    std::string message2 = "Message 2";
    
    // When - Log with same function name but different messages
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message1);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message2);
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, "Message 3");
    
    // Then - First two should succeed, third should fail (same function name)
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    EXPECT_FALSE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 2);
}

// Test Case 8: Edge case - should reject all logging when maxCount is zero
TEST_F(RateLimitedLoggerTest, ShouldRejectAllLoggingWhenMaxCountIsZero) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 1000;
    int maxCount = 0; // No logging allowed
    std::string message = "Test message";
    
    // When
    bool result = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then
    EXPECT_FALSE(result);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 0);
}

// Test Case 9: Edge case - time window zero should always allow logging
TEST_F(RateLimitedLoggerTest, ShouldAlwaysAllowLoggingWhenTimeWindowIsZero) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = 0; // No time limit
    int maxCount = 2;
    std::string message = "Test message";
    
    // When - Log multiple times
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - All calls should succeed (limit not effective with zero time window)
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    EXPECT_TRUE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 3);
}

// Test Case 10: Edge case - negative time window should be treated as zero
TEST_F(RateLimitedLoggerTest, ShouldTreatNegativeTimeWindowAsZero) {
    // Given
    std::string functionName = "testFunction";
    int timeWindowMs = -1000; // Negative time window
    int maxCount = 2;
    std::string message = "Test message";
    
    // When - Log multiple times
    bool result1 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result2 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    bool result3 = RateLimitedLogger::getInstance().logFunction(functionName, timeWindowMs, maxCount, message);
    
    // Then - All calls should succeed (negative time window treated as zero)
    EXPECT_TRUE(result1);
    EXPECT_TRUE(result2);
    EXPECT_TRUE(result3);
    EXPECT_EQ(RateLimitedLogger::getInstance().getCurrentCount(functionName), 3);
}

} // namespace
} // Rosen
} // OHOS