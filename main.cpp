#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <nlohmann/json.hpp>

using json = nlohmann::json;

// Function to decode a value from a given base
long long decodeValue(const std::string& value, int base) {
    return std::stoll(value, nullptr, base);
}

int main() {
    try {
        // Step 1: Read the Test Case from a JSON file
        std::ifstream inputFile("test_case.json");
        if (!inputFile.is_open()) {
            std::cerr << "Error: Could not open the file." << std::endl;
            return 1;
        }

        json jsonObject;
        inputFile >> jsonObject;

        int n = jsonObject["keys"]["n"];
        int k = jsonObject["keys"]["k"];

        std::vector<long long> decodedValues;

        // Step 2: Decode the Y Values
        for (int i = 1; i <= n; i++) {
            if (jsonObject.contains(std::to_string(i))) {
                auto root = jsonObject[std::to_string(i)];
                int base = root["base"];
                std::string value = root["value"];

                long long decodedValue = decodeValue(value, base);
                decodedValues.push_back(decodedValue);
            }
        }

        // Step 3: Find the Secret (C)
        // For simplicity, let's just print the decoded values
        std::cout << "Decoded Values: ";
        for (const auto& val : decodedValues) {
            std::cout << val << " ";
        }
        std::cout << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
