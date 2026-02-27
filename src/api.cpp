#include <cpr/cpr.h>
#include <nlohmann/json.hpp>
#include <iostream>
#include <fstream>

using json = nlohmann::json;

bool UploadFile(const std::string& filePath, const std::string& token) {
    // Extract filename from path (e.g., /home/user/test.txt -> test.txt)
    std::string fileName = filePath.substr(filePath.find_last_of("/\\") + 1);
    std::string remotePath = "disk:/" + fileName;

    // STEP 1: Ask Yandex for an upload URL
    auto r = cpr::Get(
        cpr::Url{"https://cloud-api.yandex.net/v1/disk/resources/upload"},
        cpr::Header{{"Authorization", "OAuth " + token}},
        cpr::Parameters{{"path", remotePath}, {"overwrite", "true"}}
    );

    if (r.status_code != 200) {
        std::cerr << "Error getting URL: " << r.text << std::endl;
        return false;
    }

    // Parse the response to get the "href"
    auto j = json::parse(r.text);
    std::string uploadUrl = j["href"];

    // STEP 2: Upload the actual file data
    // We open the file in binary mode
    std::ifstream file(filePath, std::ios::binary);
    std::string content((std::istreambuf_iterator<char>(file)), std::istreambuf_iterator<char>());

    auto uploadRes = cpr::Put(
        cpr::Url{uploadUrl},
        cpr::Body{content},
        cpr::Header{{"Content-Type", "application/octet-stream"}}
    );

    return (uploadRes.status_code == 201);
}