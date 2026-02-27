#include <fstream>
void load_dotenv() {
    std::ifstream file(".env");
    std::string line;

    while (std::getline(file, line)) {
        auto pos = line.find('=');
        if (pos == std::string::npos) continue;

        std::string key = line.substr(0, pos);
        std::string val = line.substr(pos + 1);

        setenv(key.c_str(), val.c_str(), 1);
    }
}