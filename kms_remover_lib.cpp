#include <algorithm>
#include <cstdint>
#include <cstring>
#include <string>
#include <vector>

namespace {

std::string to_lower_ascii(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return out;
}

std::vector<std::string> split_lines(const char* list_text) {
    std::vector<std::string> keys;
    if (!list_text) return keys;
    std::string src(list_text);
    size_t start = 0;
    while (start < src.size()) {
        size_t end = src.find('\n', start);
        if (end == std::string::npos) end = src.size();
        std::string line = src.substr(start, end - start);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        size_t l = line.find_first_not_of(" \t");
        if (l != std::string::npos) {
            size_t r = line.find_last_not_of(" \t");
            std::string term = line.substr(l, r - l + 1);
            if (!term.empty() && term[0] != '#') {
                keys.push_back(term);
            }
        }
        start = end + 1;
    }
    std::sort(keys.begin(), keys.end(), [](const std::string& a, const std::string& b) {
        if (a.size() != b.size()) return a.size() > b.size();
        return a < b;
    });
    keys.erase(std::unique(keys.begin(), keys.end()), keys.end());
    return keys;
}

} // namespace

extern "C" {

int kms_scrub_buffer(
    uint8_t* data,
    size_t data_len,
    const char* keywords_newline_delimited,
    uint8_t fill_byte,
    int case_insensitive
) {
    if (!data || data_len == 0 || !keywords_newline_delimited) return 0;

    auto keys = split_lines(keywords_newline_delimited);
    if (keys.empty()) return 0;

    std::vector<uint8_t> hay;
    if (case_insensitive) {
        hay.resize(data_len);
        for (size_t i = 0; i < data_len; ++i) {
            char c = static_cast<char>(data[i]);
            hay[i] = static_cast<uint8_t>((c >= 'A' && c <= 'Z') ? (c - 'A' + 'a') : c);
        }
    }

    int matches = 0;
    for (const auto& key : keys) {
        if (key.size() < 2) continue;
        std::string needle = case_insensitive ? to_lower_ascii(key) : key;
        const uint8_t* h_ptr = case_insensitive ? hay.data() : data;
        size_t pos = 0;
        while (pos + needle.size() <= data_len) {
            auto it = std::search(
                h_ptr + pos,
                h_ptr + data_len,
                needle.begin(),
                needle.end()
            );
            if (it == h_ptr + data_len) break;
            size_t idx = static_cast<size_t>(it - h_ptr);
            std::memset(data + idx, fill_byte, needle.size());
            if (case_insensitive) {
                std::memset(hay.data() + idx, fill_byte, needle.size());
            }
            ++matches;
            pos = idx + needle.size();
        }
    }
    return matches;
}

const char* kms_remover_version() {
    return "KMS-V8-Remover-SO-1.0";
}

} // extern "C"
