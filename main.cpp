#include <iostream>
#include <string>
#include <stdexcept>
#include <locale>


template<typename T>
class Element {
public:
    T data;
    Element* next;
    Element* prev; 

    
    Element(const T& value) : data(value), next(nullptr), prev(nullptr) {}

    
    Element(const T& value, Element* prevElem) : data(value), next(nullptr), prev(prevElem) {}
};


template<typename T>
class ListIterator {
private:
    Element<T>* current;
    bool isForward; 

public:
    ListIterator(Element<T>* start = nullptr, bool forward = true)
        : current(start), isForward(forward) {
    }

    
    ListIterator& operator++() {
        if (current) {
            current = isForward ? current->next : current->prev;
        }
        return *this;
    }

    
    ListIterator& operator--() {
        if (current) {
            current = isForward ? current->prev : current->next;
        }
        return *this;
    }

    
    ListIterator operator++(int) {
        ListIterator temp = *this;
        ++(*this);
        return temp;
    }

    
    ListIterator operator--(int) {
        ListIterator temp = *this;
        --(*this);
        return temp;
    }

    
    T& operator*() const {
        if (!current) {
            throw std::runtime_error("Dereferencing null iterator");
        }
        return current->data;
    }

    T* operator->() const {
        if (!current) {
            throw std::runtime_error("Arrow operator on null iterator");
        }
        return &(current->data);
    }

    
    bool operator==(const ListIterator& other) const {
        return current == other.current;
    }

    bool operator!=(const ListIterator& other) const {
        return current != other.current;
    }

    
    Element<T>* getCurrent() const {
        return current;
    }
};


template<typename T>
class OneList {
private:
    Element<T>* head;
    Element<T>* tail;
    int listSize;

public:
    
    OneList() : head(nullptr), tail(nullptr), listSize(0) {}

    
    OneList(const OneList& other) : head(nullptr), tail(nullptr), listSize(0) {
        Element<T>* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    
    ~OneList() {
        clear();
    }

    
    OneList& operator=(const OneList& other) {
        if (this != &other) {
            clear();
            Element<T>* current = other.head;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    
    void push_front(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->next = head;
            head = newElem;
        }
        listSize++;
    }

    
    void push_back(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            tail->next = newElem;
            tail = newElem;
        }
        listSize++;
    }

    
    void insert(int position, const T& value) {
        if (position < 0 || position > listSize) {
            throw std::out_of_range("Position out of range");
        }

        if (position == 0) {
            push_front(value);
        }
        else if (position == listSize) {
            push_back(value);
        }
        else {
            Element<T>* newElem = new Element<T>(value);
            Element<T>* current = head;

            for (int i = 0; i < position - 1; i++) {
                current = current->next;
            }

            newElem->next = current->next;
            current->next = newElem;
            listSize++;
        }
    }

    
    void pop_front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = head;
        head = head->next;

        if (!head) {
            tail = nullptr;
        }

        delete temp;
        listSize--;
    }

    
    void pop_back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        if (head == tail) {
            delete head;
            head = tail = nullptr;
        }
        else {
            Element<T>* current = head;
            while (current->next != tail) {
                current = current->next;
            }

            delete tail;
            tail = current;
            tail->next = nullptr;
        }

        listSize--;
    }

    
    void remove(const T& value) {
        Element<T>* current = head;
        Element<T>* prev = nullptr;

        while (current) {
            if (current->data == value) {
                if (current == head) {
                    head = current->next;
                    if (!head) tail = nullptr;
                }
                else if (current == tail) {
                    tail = prev;
                    if (tail) tail->next = nullptr;
                }
                else {
                    prev->next = current->next;
                }

                Element<T>* toDelete = current;
                current = current->next;
                delete toDelete;
                listSize--;
            }
            else {
                prev = current;
                current = current->next;
            }
        }
    }

    
    int size() const {
        return listSize;
    }

    
    T& front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    
    T& back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    
    bool empty() const {
        return listSize == 0;
    }

    
    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    
    ListIterator<T> begin() {
        return ListIterator<T>(head, true);
    }

    
    ListIterator<T> end() {
        return ListIterator<T>(nullptr, true);
    }

    
    void print() const {
        Element<T>* current = head;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->next) std::cout << " -> ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }
};


template<typename T>
class DoubleList {
private:
    Element<T>* head;
    Element<T>* tail;
    int listSize;

public:
    
    DoubleList() : head(nullptr), tail(nullptr), listSize(0) {}

    
    DoubleList(const DoubleList& other) : head(nullptr), tail(nullptr), listSize(0) {
        Element<T>* current = other.head;
        while (current) {
            push_back(current->data);
            current = current->next;
        }
    }

    
    ~DoubleList() {
        clear();
    }

    
    DoubleList& operator=(const DoubleList& other) {
        if (this != &other) {
            clear();
            Element<T>* current = other.head;
            while (current) {
                push_back(current->data);
                current = current->next;
            }
        }
        return *this;
    }

    
    void push_front(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->next = head;
            head->prev = newElem;
            head = newElem;
        }
        listSize++;
    }

    
    void push_back(const T& value) {
        Element<T>* newElem = new Element<T>(value);
        if (empty()) {
            head = tail = newElem;
        }
        else {
            newElem->prev = tail;
            tail->next = newElem;
            tail = newElem;
        }
        listSize++;
    }

    
    void insert(int position, const T& value) {
        if (position < 0 || position > listSize) {
            throw std::out_of_range("Position out of range");
        }

        if (position == 0) {
            push_front(value);
        }
        else if (position == listSize) {
            push_back(value);
        }
        else {
            Element<T>* newElem = new Element<T>(value);
            Element<T>* current;

            
            if (position < listSize / 2) {
                
                current = head;
                for (int i = 0; i < position - 1; i++) {
                    current = current->next;
                }
            }
            else {
                
                current = tail;
                for (int i = listSize - 1; i > position; i--) {
                    current = current->prev;
                }
                current = current->prev;
            }

            newElem->next = current->next;
            newElem->prev = current;
            current->next->prev = newElem;
            current->next = newElem;

            listSize++;
        }
    }

    
    void pop_front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = head;
        head = head->next;

        if (head) {
            head->prev = nullptr;
        }
        else {
            tail = nullptr;
        }

        delete temp;
        listSize--;
    }

    
    void pop_back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }

        Element<T>* temp = tail;
        tail = tail->prev;

        if (tail) {
            tail->next = nullptr;
        }
        else {
            head = nullptr;
        }

        delete temp;
        listSize--;
    }

    
    void remove(const T& value) {
        Element<T>* current = head;

        while (current) {
            if (current->data == value) {
                Element<T>* toDelete = current;

                if (current->prev) {
                    current->prev->next = current->next;
                }
                else {
                    head = current->next;
                }

                if (current->next) {
                    current->next->prev = current->prev;
                }
                else {
                    tail = current->prev;
                }

                current = current->next;
                delete toDelete;
                listSize--;
            }
            else {
                current = current->next;
            }
        }
    }

    
    int size() const {
        return listSize;
    }

    
    T& front() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    const T& front() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return head->data;
    }

    
    T& back() {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    const T& back() const {
        if (empty()) {
            throw std::runtime_error("List is empty");
        }
        return tail->data;
    }

    
    bool empty() const {
        return listSize == 0;
    }

    
    void clear() {
        while (!empty()) {
            pop_front();
        }
    }

    
    ListIterator<T> begin() {
        return ListIterator<T>(head, true);
    }

    
    ListIterator<T> end() {
        return ListIterator<T>(nullptr, true);
    }

    
    ListIterator<T> rbegin() {
        return ListIterator<T>(tail, false);
    }

    
    ListIterator<T> rend() {
        return ListIterator<T>(nullptr, false);
    }

    
    void print() const {
        Element<T>* current = head;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->next) std::cout << " <-> ";
            current = current->next;
        }
        std::cout << "]" << std::endl;
    }

    
    void printReverse() const {
        Element<T>* current = tail;
        std::cout << "[";
        while (current) {
            std::cout << current->data;
            if (current->prev) std::cout << " <-> ";
            current = current->prev;
        }
        std::cout << "]" << std::endl;
    }
};


bool isVowel(char c) {
    c = tolower(c);
    return (c == 'a' || c == 'e' || c == 'i' || c == 'o' || c == 'u' ||
        c == 'y' || c == 'а' || c == 'е' || c == 'и' || c == 'о' ||
        c == 'у' || c == 'ы' || c == 'э' || c == 'ю' || c == 'я');
}


void processOneListString(OneList<char>& list) {
    if (list.empty()) return;

    
    OneList<char> result;

    
    for (auto it = list.begin(); it != list.end(); ++it) {
        char c = *it;
        if (!isVowel(c)) {
            result.push_back(c);
        }
    }

    
    list = result;
}


void processDoubleListString(DoubleList<char>& list) {
    if (list.empty()) return;

    
    DoubleList<char> result;

    
    for (auto it = list.begin(); it != list.end(); ++it) {
        char c = *it;
        if (!isVowel(c)) {
            result.push_back(c);
        }
    }

    
    list = result;
}


template<typename ListType>
void inputStringToList(ListType& list) {
    setlocale(LC_ALL, "RUS");
    std::cout << "Введите строку (для завершения введите точку '.'):\n";

    char ch;
    std::cin.get(ch); 
    while (ch != '.' && ch != '\n') {
        list.push_back(ch);
        std::cin.get(ch);
    }
}


int main() {
    int choice;
    setlocale(LC_ALL, "RUS");

    do {
        std::cout << "\n==========================================";
        std::cout << "\nМеню программы:";
        std::cout << "\n1. Работа с односвязным списком";
        std::cout << "\n2. Работа с двусвязным списком";
        std::cout << "\n3. Тестирование операций списков";
        std::cout << "\n0. Выход";
        std::cout << "\nВыберите действие: ";
        std::cin >> choice;
        std::cin.ignore(); 

        switch (choice) {
        case 1: {
            
            OneList<char> stringList;

            std::cout << "\n=== Обработка строки в односвязном списке ===\n";
            inputStringToList(stringList);

            std::cout << "\nИсходная строка в списке: ";
            stringList.print();
            std::cout << "Размер списка: " << stringList.size() << std::endl;

            if (!stringList.empty()) {
                std::cout << "Первый символ: " << stringList.front() << std::endl;
                std::cout << "Последний символ: " << stringList.back() << std::endl;
            }

            
            processOneListString(stringList);

            std::cout << "\nРезультат (без гласных): ";
            stringList.print();
            std::cout << "Размер после обработки: " << stringList.size() << std::endl;

            
            if (!stringList.empty()) {
                std::cout << "\nОбход списка с помощью итератора: ";
                for (auto it = stringList.begin(); it != stringList.end(); ++it) {
                    std::cout << *it << " ";
                }
                std::cout << std::endl;
            }
            break;
        }

        case 2: {
            
            DoubleList<char> stringList;

            std::cout << "\n=== Обработка строки в двусвязном списке ===\n";
            inputStringToList(stringList);

            std::cout << "\nИсходная строка в списке: ";
            stringList.print();
            std::cout << "Размер списка: " << stringList.size() << std::endl;

            if (!stringList.empty()) {
                std::cout << "Первый символ: " << stringList.front() << std::endl;
                std::cout << "Последний символ: " << stringList.back() << std::endl;

                std::cout << "\nОбход в прямом порядке: ";
                stringList.print();

                std::cout << "Обход в обратном порядке: ";
                stringList.printReverse();
            }

            
            processDoubleListString(stringList);

            std::cout << "\nРезультат (без гласных): ";
            stringList.print();
            std::cout << "Размер после обработки: " << stringList.size() << std::endl;

            
            if (!stringList.empty()) {
                std::cout << "\nОбход в прямом порядке с итератором: ";
                for (auto it = stringList.begin(); it != stringList.end(); ++it) {
                    std::cout << *it << " ";
                }
                std::cout << std::endl;

                std::cout << "Обход в обратном порядке с итератором: ";
                for (auto it = stringList.rbegin(); it != stringList.rend(); --it) {
                    std::cout << *it << " ";
                }
                std::cout << std::endl;
            }
            break;
        }

        case 3: {
            
            std::cout << "\n=== Тестирование операций списков ===\n";

            
            std::cout << "\n1. Тест односвязного списка (OneList<int>):\n";
            OneList<int> oneList;

            oneList.push_back(1);
            oneList.push_back(2);
            oneList.push_back(3);
            oneList.push_front(0);
            oneList.insert(2, 10);

            std::cout << "Список после добавления элементов: ";
            oneList.print();

            oneList.remove(2);
            std::cout << "После удаления элемента 2: ";
            oneList.print();

            oneList.pop_front();
            oneList.pop_back();
            std::cout << "После pop_front() и pop_back(): ";
            oneList.print();

            
            std::cout << "\n2. Тест двусвязного списка (DoubleList<int>):\n";
            DoubleList<int> doubleList;

            doubleList.push_back(1);
            doubleList.push_back(2);
            doubleList.push_back(3);
            doubleList.push_front(0);
            doubleList.insert(2, 10);

            std::cout << "Список после добавления элементов: ";
            doubleList.print();

            doubleList.remove(10);
            std::cout << "После удаления элемента 10: ";
            doubleList.print();

            doubleList.pop_front();
            doubleList.pop_back();
            std::cout << "После pop_front() и pop_back(): ";
            doubleList.print();

            std::cout << "\nОбход в обратном порядке: ";
            doubleList.printReverse();
            break;
        }

        case 0:
            std::cout << "Выход из программы." << std::endl;
            break;

        default:
            std::cout << "Неверный выбор! Попробуйте снова." << std::endl;
        }

    } while (choice != 0);

    return 0;
}