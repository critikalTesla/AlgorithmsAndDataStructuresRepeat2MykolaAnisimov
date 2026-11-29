#include <iostream>
#include <map>
#include <string>

int main() {
    std::map<int, std::string> students;

    students[101] = "Anna";
    students[205] = "David";
    students[310] = "Sofia";

    auto result = students.find(205);

    if (result != students.end()) {
        std::cout << result->second << '\n';
    }

    for (const auto& [id, name] : students) {
        std::cout << id << " -> " << name << '\n';
    }
}