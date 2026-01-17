#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <unordered_map>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// 1. 定义配置项枚举类型
enum class ConfigKey : uint32_t {
    UNKNOWN = 0,
    KEY_1 = 1,
    KEY_2 = 2,
    KEY_3 = 3,
    KEY_4 = 4,
    KEY_5 = 5,
    KEY_6 = 6,
    KEY_7 = 7,
    KEY_8 = 8,
    KEY_9 = 9,
    KEY_10 = 10,
    NEW_KEY = 100,  // 自定义新键
    MAX_KEY = 255   // 最大键值
};

// 2. 枚举与字符串转换的辅助类
class ConfigKeyConverter {
private:
    static const std::unordered_map<std::string, ConfigKey> stringToEnum;
    static const std::unordered_map<ConfigKey, std::string> enumToString;

public:
    // 字符串转枚举
    static ConfigKey fromString(const std::string& str) {
        auto it = stringToEnum.find(str);
        if (it != stringToEnum.end()) {
            return it->second;
        }

        return ConfigKey::UNKNOWN;
    }

    // 检查键是否有效
    static bool isValidKey(ConfigKey key) {
        uint32_t value = static_cast<uint32_t>(key);
        return (key != ConfigKey::UNKNOWN) &&
               (value <= static_cast<uint32_t>(ConfigKey::MAX_KEY));
    }

    // 获取所有已知键的列表
    static std::vector<ConfigKey> getAllKeys() {
        std::vector<ConfigKey> keys;
        for (const auto& pair : enumToString) {
            keys.push_back(pair.first);
        }
        return keys;
    }
};

// 3. 定义数据结构（使用枚举作为键）
struct StudentConfig {
    std::string name;
    std::map<ConfigKey, int> xxxx;  // 使用ConfigKey枚举作为键
    std::map<ConfigKey, int> yyyy;

    // 便捷访问函数
    int getXxxxValue(ConfigKey key, int defaultValue = 0) const {
        auto it = xxxx.find(key);
        if (it != xxxx.end()) {
            return it->second;
        }
        return defaultValue;
    }

    int getYyyyValue(ConfigKey key, int defaultValue = 0) const {
        auto it = yyyy.find(key);
        if (it != yyyy.end()) {
            return it->second;
        }
        return defaultValue;
    }

    void setXxxxValue(ConfigKey key, int value) {
        if (ConfigKeyConverter::isValidKey(key)) {
            xxxx[key] = value;
        }
    }

    void setYyyyValue(ConfigKey key, int value) {
        if (ConfigKeyConverter::isValidKey(key)) {
            yyyy[key] = value;
        }
    }

    bool hasXxxxKey(ConfigKey key) const {
        return xxxx.find(key) != xxxx.end();
    }

    bool hasYyyyKey(ConfigKey key) const {
        return yyyy.find(key) != yyyy.end();
    }
};

// 4. JSON对象转换函数（使用枚举键）
bool parseJsonObjectToEnumMap(const json& j, std::map<ConfigKey, int>& resultMap) {
    resultMap.clear();

    if (j.is_null() || !j.is_object()) {
        return false;
    }

    bool success = true;

    for (auto it = j.begin(); it != j.end(); ++it) {
        const std::string& strKey = it.key();
        const json& value = it.value();

        // 将字符串键转换为枚举
        ConfigKey enumKey = ConfigKeyConverter::fromString(strKey);
        if (!ConfigKeyConverter::isValidKey(enumKey)) {
            std::cerr << "警告: 无效的配置键: '" << strKey << "'" << std::endl;
            success = false;
            continue;
        }

        // 验证值类型
        if (!value.is_number_integer()) {
            std::cerr << "警告: 键 '" << strKey << "' 的值不是整数类型" << std::endl;
            success = false;
            continue;
        }

        int intValue = 0;
        // 安全获取整数值
        if (value.is_number()) {
            intValue = value.get<int>();
        } else {
            std::cerr << "警告: 无法获取键 '" << strKey << "' 的整数值" << std::endl;
            success = false;
            continue;
        }

        resultMap[enumKey] = intValue;
    }

    return success;
}

// 5. 从JSON转换为StudentConfig
bool fromJson(const json& j, StudentConfig& config) {
    if (j.is_null() || !j.is_object()) {
        std::cerr << "错误: 无效的JSON对象" << std::endl;
        return false;
    }

    // 获取name字段
    if (!j.contains("name") || !j["name"].is_string()) {
        std::cerr << "错误: 缺少name字段或类型错误" << std::endl;
        return false;
    }

    std::string nameStr;
    if (j["name"].is_string()) {
        nameStr = j["name"].get<std::string>();
    }

    if (nameStr.empty()) {
        std::cerr << "错误: name字段为空" << std::endl;
        return false;
    }

    config.name = std::move(nameStr);

    // 解析xxxx对象
    if (j.contains("xxxx")) {
        if (!parseJsonObjectToEnumMap(j["xxxx"], config.xxxx)) {
            std::cerr << "警告: 解析xxxx对象失败" << std::endl;
        }
    }

    // 解析yyyy对象
    if (j.contains("yyyy")) {
        if (!parseJsonObjectToEnumMap(j["yyyy"], config.yyyy)) {
            std::cerr << "警告: 解析yyyy对象失败" << std::endl;
        }
    }

    return true;
}

int main() {
    json data;
    // 2. 检查数据结构
    if (!data.contains("students") || !data["students"].is_array()) {
        return 1;
    }

    const json& studentsArray = data["students"];
    if (studentsArray.empty()) {
        std::cout << "提示: students数组为空" << std::endl;
        return 0;
    }

    // 3. 提取所有学生配置
    std::vector<StudentConfig> students;
    bool hasErrors = false;

    for (size_t i = 0; i < studentsArray.size(); ++i) {
        const json& studentJson = studentsArray[i];

        if (studentJson.is_null() || !studentJson.is_object()) {
            std::cerr << "错误: 第 " << (i + 1) << " 个学生数据格式错误" << std::endl;
            hasErrors = true;
            continue;
        }

        StudentConfig config;
        if (!fromJson(studentJson, config)) {
            std::cerr << "错误: 解析第 " << (i + 1) << " 个学生数据失败" << std::endl;
            hasErrors = true;
            continue;
        }

        // 验证配置
        std::vector<std::string> errors;
        if (!validateConfig(config, errors)) {
            for (const auto& error : errors) {
                std::cerr << "  - " << error << std::endl;
            }
            hasErrors = true;
        }

        students.push_back(std::move(config));
    }

    if (hasErrors && students.empty()) {
        std::cerr << "所有学生数据解析失败，程序退出" << std::endl;
        return 1;
    }

    return 0;
}