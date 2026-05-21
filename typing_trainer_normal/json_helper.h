#pragma once
#include <string>
#include <map>
#include <fstream>
#include <sstream>

class SimpleJSON {
public:
    std::map<std::wstring, std::wstring> data;
    
    bool LoadFromFile(const std::wstring& filename) {
        std::wifstream file(filename);
        if (!file.is_open()) return false;
        
        std::wstring line;
        while (std::getline(file, line)) {
            size_t pos = line.find(L':');
            if (pos != std::wstring::npos) {
                std::wstring key = line.substr(0, pos);
                std::wstring value = line.substr(pos + 1);
                // Remove quotes and spaces
                key.erase(0, key.find_first_not_of(L" \t\"{"));
                key.erase(key.find_last_not_of(L" \t\",") + 1);
                value.erase(0, value.find_first_not_of(L" \t\""));
                value.erase(value.find_last_not_of(L" \t\",}") + 1);
                data[key] = value;
            }
        }
        file.close();
        return true;
    }
    
    bool SaveToFile(const std::wstring& filename) {
        std::wofstream file(filename);
        if (!file.is_open()) return false;
        
        file << L"{\n";
        bool first = true;
        for (const auto& pair : data) {
            if (!first) file << L",\n";
            file << L"  \"" << pair.first << L"\": \"" << pair.second << L"\"";
            first = false;
        }
        file << L"\n}\n";
        file.close();
        return true;
    }
    
    std::wstring Get(const std::wstring& key, const std::wstring& defaultValue = L"0") {
        auto it = data.find(key);
        return (it != data.end()) ? it->second : defaultValue;
    }
    
    void Set(const std::wstring& key, const std::wstring& value) {
        data[key] = value;
    }
    
    int GetInt(const std::wstring& key, int defaultValue = 0) {
        try {
            return std::stoi(Get(key, std::to_wstring(defaultValue)));
        } catch (...) {
            return defaultValue;
        }
    }
    
    double GetDouble(const std::wstring& key, double defaultValue = 0.0) {
        try {
            return std::stod(Get(key, std::to_wstring(defaultValue)));
        } catch (...) {
            return defaultValue;
        }
    }
};
