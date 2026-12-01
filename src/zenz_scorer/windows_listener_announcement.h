#ifndef MOZC_ZENZ_SCORER_WINDOWS_LISTENER_ANNOUNCEMENT_H_
#define MOZC_ZENZ_SCORER_WINDOWS_LISTENER_ANNOUNCEMENT_H_

#include <charconv>
#include <cstddef>
#include <string>
#include <string_view>
#include <system_error>

namespace mozc::zenz {

// Read only the pinned llama-server startup record from its private pipe.
// Pipe reads can split records anywhere, including between CR and LF.
class WindowsListenerAnnouncement {
 public:
  int Consume(std::string_view chunk) {
    for (char c : chunk) {
      if (c == '\n') {
        const int port = ParseLine();
        line_.clear();
        if (port != 0) {
          return port;
        }
      } else if (line_.size() < kMaxLine) {
        line_.push_back(c);
      }
    }
    return 0;
  }

 private:
  static constexpr std::size_t kMaxLine = 128;

  int ParseLine() const {
    constexpr std::string_view prefix =
        "srv  llama_server: listening on http://127.0.0.1:";
    std::string_view line = line_;
    if (!line.starts_with(prefix) || line.size() == kMaxLine) {
      return 0;
    }
    line.remove_prefix(prefix.size());
    if (line.ends_with('\r')) {
      line.remove_suffix(1);
    }
    int port = 0;
    const char* end = line.data() + line.size();
    const auto result = std::from_chars(line.data(), end, port);
    if (result.ec != std::errc{} || result.ptr != end || port < 1024 ||
        port > 65535) {
      return 0;
    }
    return port;
  }

  std::string line_;
};

}  // namespace mozc::zenz
#endif  // MOZC_ZENZ_SCORER_WINDOWS_LISTENER_ANNOUNCEMENT_H_
