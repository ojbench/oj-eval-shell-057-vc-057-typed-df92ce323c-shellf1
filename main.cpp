#include <algorithm>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

struct Student {
    std::string id;
    std::string name;
    int score;
    int order;
};

static void print_student(const Student& s) {
    std::cout << s.id << ' ' << s.name << ' ' << s.score << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::vector<Student> students;
    students.reserve(10000);
    std::unordered_map<std::string, std::size_t> by_id;
    std::unordered_map<std::string, std::size_t> by_name;

    int cmd;
    while (std::cin >> cmd) {
        if (cmd == 1) {
            Student s;
            std::cin >> s.id >> s.name >> s.score;
            if (by_id.find(s.id) != by_id.end()) {
                std::cout << "FAILED\n";
                continue;
            }
            s.order = static_cast<int>(students.size());
            students.push_back(s);
            by_id.emplace(students.back().id, students.size() - 1);
            by_name.emplace(students.back().name, students.size() - 1);
            std::cout << "SUCCESS\n";
        } else if (cmd == 2) {
            for (const auto& s : students) {
                print_student(s);
            }
        } else if (cmd == 3) {
            std::string id;
            std::cin >> id;
            print_student(students[by_id[id]]);
        } else if (cmd == 4) {
            std::string name;
            std::cin >> name;
            print_student(students[by_name[name]]);
        } else if (cmd == 5) {
            std::vector<const Student*> order;
            order.reserve(students.size());
            for (const auto& s : students) order.push_back(&s);
            std::sort(order.begin(), order.end(), [](const Student* a, const Student* b) {
                return a->id < b->id;
            });
            for (const auto* s : order) print_student(*s);
        } else if (cmd == 6) {
            std::vector<const Student*> order;
            order.reserve(students.size());
            for (const auto& s : students) order.push_back(&s);
            std::sort(order.begin(), order.end(), [](const Student* a, const Student* b) {
                if (a->score != b->score) return a->score > b->score;
                return a->order < b->order;
            });
            for (const auto* s : order) print_student(*s);
        } else if (cmd == 7) {
            std::cout << "END\n";
            break;
        }
    }

    return 0;
}
