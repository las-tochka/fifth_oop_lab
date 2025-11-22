#include <iostream>
#include <string>
#include "fixed_block_memory_resource.hpp"
#include "pmr_stack.hpp"

struct Person {
    std::string name;
    int age;
    double height;

    Person(std::string n, int a, double h)
        : name(std::move(n)), age(a), height(h) {}
};

void menuInt(pmr_stack<int>& st) {
    int choice;
    do {
        std::cout << "\n--- Stack<int> ---\n";
        std::cout << "1. Добавить элемент\n";
        std::cout << "2. Показать стек\n";
        std::cout << "3. Удалить верхний элемент\n";
        std::cout << "0. Назад\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        switch(choice) {
            case 1: {
                int x;
                std::cout << "Введите число: ";
                std::cin >> x;
                try {
                    st.push(x);
                    std::cout << x << " добавлено в стек.\n";
                } catch (std::bad_alloc&) {
                    std::cout << "Ошибка: недостаточно памяти!\n";
                }
                break;
            }
            case 2:
                std::cout << "Стек (top -> bottom): ";
                for (int x : st)
                
                    std::cout << x << " ";
                std::cout << "\n";
                break;
            case 3:
                if (!st.empty()) {
                    std::cout << "Удален верхний элемент: " << st.top() << "\n";
                    st.pop();
                } else {
                    std::cout << "Стек пуст!\n";
                }
                break;
            case 0: 
                while (!st.empty()) st.pop();
                std::cout << "Стек очищен.\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
        }
    } while(choice != 0);
}

void menuPerson(pmr_stack<Person>& st) {
    int choice;
    do {
        std::cout << "\n--- Stack<Person> ---\n";
        std::cout << "1. Добавить человека\n";
        std::cout << "2. Показать стек\n";
        std::cout << "3. Удалить верхнего человека\n";
        std::cout << "0. Назад\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        switch(choice) {
            case 1: {
                Person p{"",0,0.0};
                std::cout << "Имя: "; std::cin >> p.name;
                std::cout << "Возраст: "; std::cin >> p.age;
                std::cout << "Рост (м): "; std::cin >> p.height;
                try {
                    st.push(p);
                    std::cout << p.name << " добавлен в стек.\n";
                } catch (std::bad_alloc&) {
                    std::cout << "Ошибка: недостаточно памяти!\n";
                }
                break;
            }
            case 2:
                std::cout << "Стек (top -> bottom):\n";
                for (auto& p : st)
                    std::cout << p.name << " (" << p.age << ", " << p.height << "м)\n";
                break;
            case 3:
                if (!st.empty()) {
                    std::cout << "Удален верхний элемент: " << st.top().name << "\n";
                    st.pop();
                } else {
                    std::cout << "Стек пуст!\n";

                }
                break;
            case 0:
                while (!st.empty()) st.pop();
                std::cout << "Стек очищен.\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
        }
    } while(choice != 0);
}

int main() {
    FixedBlockMemoryResource mem(128, 20);

    pmr_stack<int> s_int(&mem);
    pmr_stack<Person> s_person(&mem);

    int choice;
    do {
        std::cout << "\n=== Главное меню ===\n";
        std::cout << "1. Stack<int>\n";
        std::cout << "2. Stack<Person>\n";
        std::cout << "0. Выход\n";
        std::cout << "Выберите действие: ";
        std::cin >> choice;

        switch(choice) {
            case 1: menuInt(s_int); break;

            case 2: menuPerson(s_person); break;
            case 0: std::cout << "Выход...\n"; break;
            default: std::cout << "Неверный выбор!\n";
        }
    } while(choice != 0);
    return 0;
}
