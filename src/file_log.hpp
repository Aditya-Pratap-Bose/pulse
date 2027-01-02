#pragma once

#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>

class FileLog
{
public:
    // Level 1 uses a new or empty file; reopening existing records is Level 2.
    explicit FileLog(std::filesystem::path path);

    std::uint64_t append(std::string_view message);
    std::optional<std::string> read(std::uint64_t offset) const;

private:
    std::filesystem::path path_;
    std::uint64_t next_offset_{};
};
