// Copyright 2010-2021, Google Inc.
// All rights reserved.
//
// Redistribution and use in source and binary forms, with or without
// modification, are permitted provided that the following conditions are
// met:
//
//     * Redistributions of source code must retain the above copyright
// notice, this list of conditions and the following disclaimer.
//     * Redistributions in binary form must reproduce the above
// copyright notice, this list of conditions and the following disclaimer
// in the documentation and/or other materials provided with the
// distribution.
//     * Neither the name of Google Inc. nor the names of its
// contributors may be used to endorse or promote products derived from
// this software without specific prior written permission.
//
// THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
// "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
// LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
// A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
// OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
// SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
// LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
// DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
// THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
// (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
// OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.

#include "session/session_watch_dog.h"

#include <cstddef>
#include <memory>
#include <utility>

#include "absl/synchronization/notification.h"
#include "absl/time/time.h"
#include "base/clock_mock.h"
#include "base/cpu_stats.h"
#include "client/client_mock.h"
#include "testing/gmock.h"
#include "testing/gunit.h"

namespace mozc {
namespace {

using ::testing::Return;

// Only the watchdog thread reads these samples. Its sixth call means that
// the decisions for the first five samples have already completed.
class TestCPUStats : public CPUStatsInterface {
 public:
  TestCPUStats(float load, absl::Notification& processed)
      : load_(load), processed_(processed) {}

  float GetSystemCPULoad() override {
    if (++samples_ <= 5) {
      return load_;
    }
    if (samples_ == 6) {
      processed_.Notify();
    }
    return 1.0f;  // Suppress further cleanups until the watchdog is stopped.
  }

  float GetCurrentProcessCPULoad() override { return 0.0f; }
  size_t GetNumberOfProcessors() const override { return 1; }

 private:
  float load_;
  absl::Notification& processed_;
  int samples_ = 0;
};

void CheckCleanupCount(float load, int expected_cleanups) {
  constexpr absl::Duration kInterval = absl::Seconds(1);
  ScopedClockMock clock(absl::UnixEpoch());
  clock->AutoAdvance(kInterval);
  absl::Notification processed;
  auto client = std::make_unique<client::ClientMock>();
  EXPECT_CALL(*client, Cleanup()).Times(expected_cleanups);
  ON_CALL(*client, Cleanup()).WillByDefault(Return(true));

  SessionWatchDog watchdog(kInterval, std::move(client),
                           std::make_unique<TestCPUStats>(load, processed));
  EXPECT_EQ(watchdog.interval(), kInterval);
  EXPECT_TRUE(processed.WaitForNotificationWithTimeout(absl::Seconds(20)))
      << "Watchdog did not process five CPU samples";
}

}  // namespace

TEST(SessionWatchDogTest, SessionWatchDogTest) {
  CheckCleanupCount(0.0f, 5);
}

TEST(SessionWatchDogTest, SessionWatchDogCPUStatsTest) {
  CheckCleanupCount(0.8f, 0);
}

TEST(SessionWatchDogTest, SessionCanSendCleanupCommandTest) {
  mozc::SessionWatchDog watchdog(absl::Seconds(2));

  // suspend
  EXPECT_FALSE(watchdog.CanSendCleanupCommand(
      {0.0, 0.0}, absl::FromUnixSeconds(5), absl::FromUnixSeconds(0)));

  // not suspend
  EXPECT_TRUE(watchdog.CanSendCleanupCommand(
      {0.0, 0.0}, absl::FromUnixSeconds(1), absl::FromUnixSeconds(0)));

  // error (the same time stamp)
  EXPECT_FALSE(watchdog.CanSendCleanupCommand(
      {0.0, 0.0}, absl::FromUnixSeconds(0), absl::FromUnixSeconds(0)));

  // average CPU loads >= 0.33
  EXPECT_FALSE(watchdog.CanSendCleanupCommand({0.4, 0.5, 0.4, 0.6},
                                              absl::FromUnixSeconds(1),
                                              absl::FromUnixSeconds(0)));

  // recent CPU loads >= 0.66
  EXPECT_FALSE(watchdog.CanSendCleanupCommand({0.1, 0.1, 0.7, 0.7},
                                              absl::FromUnixSeconds(1),
                                              absl::FromUnixSeconds(0)));

  // average CPU loads >= 0.33
  EXPECT_FALSE(watchdog.CanSendCleanupCommand({1.0, 1.0, 1.0, 1.0, 0.1, 0.1},
                                              absl::FromUnixSeconds(1),
                                              absl::FromUnixSeconds(0)));

  EXPECT_TRUE(watchdog.CanSendCleanupCommand({0.1, 0.1, 0.1, 0.1, 0.1},
                                             absl::FromUnixSeconds(1),
                                             absl::FromUnixSeconds(0)));
}

}  // namespace mozc
