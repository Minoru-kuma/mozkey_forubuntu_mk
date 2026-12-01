#include "zenz_scorer/windows_listener_announcement.h"

#include <string>
#include <string_view>

#include "testing/gunit.h"

namespace mozc::zenz {
namespace {

constexpr std::string_view kPrefix =
    "srv  llama_server: listening on http://127.0.0.1:";

TEST(WindowsListenerAnnouncementTest, AcceptsEveryPipeSplit) {
  const std::string record = std::string(kPrefix) + "49152\r\n";
  for (size_t split = 0; split < record.size(); ++split) {
    WindowsListenerAnnouncement parser;
    std::string_view line = record;
    EXPECT_EQ(parser.Consume(line.substr(0, split)), 0);
    EXPECT_EQ(parser.Consume(line.substr(split)), 49152);
  }
}

TEST(WindowsListenerAnnouncementTest, IgnoresOtherEndpointsAndInvalidRecords) {
  WindowsListenerAnnouncement parser;
  EXPECT_EQ(
      parser.Consume("srv  llama_server: listening on http://0.0.0.0:49152\n"),
      0);
  EXPECT_EQ(parser.Consume(
                "srv  llama_server: listening on http://127.0.0.10:49152\n"),
            0);
  for (const char* bad : {"", "0", "80", "-1", "65536", "999999999999",
                          "49152/path", "49152 trailing"}) {
    EXPECT_EQ(parser.Consume(std::string(kPrefix) + bad + "\n"), 0);
  }
  EXPECT_EQ(
      parser.Consume(std::string(4096, 'x') + std::string(kPrefix) + "49152\n"),
      0);
  EXPECT_EQ(parser.Consume("model loaded\n" + std::string(kPrefix) + "65535\n"),
            65535);
}

}  // namespace
}  // namespace mozc::zenz
