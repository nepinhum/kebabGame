#include "levelmanager.h"

#include <algorithm>
#include <cctype>
#include <filesystem>
#include <fstream>

namespace kebab {

static std::string Trim(const std::string& input) {
    size_t start = 0;
    while (start < input.size() && std::isspace(static_cast<unsigned char>(input[start]))) {
        ++start;
    }
    size_t end = input.size();
    while (end > start && std::isspace(static_cast<unsigned char>(input[end - 1]))) {
        --end;
    }
    return input.substr(start, end - start);
}

static bool ParseLine(const std::string& line, std::string& key, std::string& value) {
    size_t pos = line.find('=');
    if (pos == std::string::npos) {
        return false;
    }
    key = Trim(line.substr(0, pos));
    value = Trim(line.substr(pos + 1));
    return !key.empty();
}

static bool ParseFloat(const std::string& input, float& out) {
    try {
        size_t idx = 0;
        float val = std::stof(input, &idx);
        if (idx == 0) {
            return false;
        }
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

static bool ParseInt(const std::string& input, int& out) {
    try {
        size_t idx = 0;
        int val = std::stoi(input, &idx);
        if (idx == 0) {
            return false;
        }
        out = val;
        return true;
    } catch (...) {
        return false;
    }
}

static bool ParseLevelFile(const std::string& path, LevelConfig& out) {
    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }
    std::string line;
    while (std::getline(file, line)) {
        std::string trimmed = Trim(line);
        if (trimmed.empty() || trimmed[0] == '#') {
            continue;
        }
        std::string key;
        std::string value;
        if (!ParseLine(trimmed, key, value)) {
            continue;
        }
        if (key == "id") {
            out.id = value;
        } else if (key == "name") {
            out.name = value;
        } else if (key == "time_limit_sec") {
            float parsed = 0.0f;
            if (ParseFloat(value, parsed)) {
                out.timeLimitSec = parsed;
            }
        } else if (key == "skewer_capacity") {
            int parsed = 0;
            if (ParseInt(value, parsed)) {
                out.skewerCapacity = parsed;
            }
        } else if (key == "spawn_interval_sec") {
            float parsed = 0.0f;
            if (ParseFloat(value, parsed)) {
                out.spawnIntervalSec = parsed;
            }
        } else if (key == "spawn_min_interval_sec") {
            float parsed = 0.0f;
            if (ParseFloat(value, parsed)) {
                out.spawnMinIntervalSec = parsed;
            }
        } else if (key == "spawn_ramp_duration_sec") {
            float parsed = 0.0f;
            if (ParseFloat(value, parsed)) {
                out.spawnRampDurationSec = parsed;
            }
        } else if (key == "gravity") {
            float parsed = 0.0f;
            if (ParseFloat(value, parsed)) {
                out.gravity = parsed;
            }
        }
    }
    if (out.id.empty()) {
        out.id = std::filesystem::path(path).stem().string();
    }
    if (out.name.empty()) {
        out.name = out.id;
    }
    return true;
}

bool LevelManager::LoadFromDir(const std::string& dirPath) {
    levels_.clear();
    if (!std::filesystem::exists(dirPath) || !std::filesystem::is_directory(dirPath)) {
        return false;
    }
    std::vector<std::filesystem::path> files;
    for (const auto& entry : std::filesystem::directory_iterator(dirPath)) {
        if (!entry.is_regular_file()) {
            continue;
        }
        if (entry.path().extension() == ".lvl") {
            files.push_back(entry.path());
        }
    }
    std::sort(files.begin(), files.end());
    for (const auto& file : files) {
        LevelConfig level;
        if (ParseLevelFile(file.string(), level)) {
            levels_.push_back(level);
        }
    }
    return !levels_.empty();
}

int LevelManager::Count() const { return static_cast<int>(levels_.size()); }

const LevelConfig& LevelManager::Get(int index) const { return levels_.at(index); }

} 
