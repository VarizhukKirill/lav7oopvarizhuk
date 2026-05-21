

#include <iostream>
#include <cstring>



template <typename T>
void swapMinMax(T* arr, int n)
{
    if (n <= 0) return;

    int minIdx = 0, maxIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (arr[i] < arr[minIdx]) minIdx = i;
        if (arr[i] > arr[maxIdx]) maxIdx = i;
    }

    if (minIdx != maxIdx) {
        T tmp = arr[minIdx];
        arr[minIdx] = arr[maxIdx];
        arr[maxIdx] = tmp;
    }
}

// Специфікація  для char*
template <>
void swapMinMax<char*>(char** arr, int n)
{
    if (n <= 0) return;

    int minIdx = 0, maxIdx = 0;
    for (int i = 1; i < n; ++i) {
        if (std::strcmp(arr[i], arr[minIdx]) < 0) minIdx = i;
        if (std::strcmp(arr[i], arr[maxIdx]) > 0) maxIdx = i;
    }

    if (minIdx != maxIdx) {
        char* tmp = arr[minIdx];
        arr[minIdx] = arr[maxIdx];
        arr[maxIdx] = tmp;
    }
}


void demo_task1()
{
    std::cout << "\n========== Задача 1.3: swap min/max ==========\n";

    // int
    int intArr[] = {3, 7, 1, 9, 4, 2};
    int n = 6;
    std::cout << "int до: ";
    for (int i = 0; i < n; ++i) std::cout << intArr[i] << ' ';
    swapMinMax(intArr, n);
    std::cout << "\nint після: ";
    for (int i = 0; i < n; ++i) std::cout << intArr[i] << ' ';
    std::cout << '\n';

    // double
    double dArr[] = {3.5, 0.1, 8.8, 2.2};
    int nd = 4;
    std::cout << "double до: ";
    for (int i = 0; i < nd; ++i) std::cout << dArr[i] << ' ';
    swapMinMax(dArr, nd);
    std::cout << "\ndouble після: ";
    for (int i = 0; i < nd; ++i) std::cout << dArr[i] << ' ';
    std::cout << '\n';

    // char* (спеціалізація)
    const char* tmp[] = {"banana", "apple", "cherry", "date"};
    char* strArr[] = {
        const_cast<char*>(tmp[0]),
        const_cast<char*>(tmp[1]),
        const_cast<char*>(tmp[2]),
        const_cast<char*>(tmp[3])
    };
    int ns = 4;
    std::cout << "char* до: ";
    for (int i = 0; i < ns; ++i) std::cout << strArr[i] << ' ';
    swapMinMax(strArr, ns);
    std::cout << "\nchar* після: ";
    for (int i = 0; i < ns; ++i) std::cout << strArr[i] << ' ';
    std::cout << '\n';
}



template <typename T>
void insertionSort(T* arr, int n)
{
    for (int i = 1; i < n; ++i) {
        T key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}

// Специфікація для char
template <>
void insertionSort<char*>(char** arr, int n)
{
    for (int i = 1; i < n; ++i) {
        char* key = arr[i];
        int j = i - 1;
        while (j >= 0 && std::strcmp(arr[j], key) > 0) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
}


void demo_task2()
{
    std::cout << "\n========== Задача 2.3: insertionSort ==========\n";

    // int
    int intArr[] = {5, 3, 8, 1, 9, 2};
    int n = 6;
    std::cout << "int до: ";
    for (int i = 0; i < n; ++i) std::cout << intArr[i] << ' ';
    insertionSort(intArr, n);
    std::cout << "\nint після: ";
    for (int i = 0; i < n; ++i) std::cout << intArr[i] << ' ';
    std::cout << '\n';

    // float
    float fArr[] = {4.4f, 1.1f, 3.3f, 2.2f};
    int nf = 4;
    std::cout << "float до: ";
    for (int i = 0; i < nf; ++i) std::cout << fArr[i] << ' ';
    insertionSort(fArr, nf);
    std::cout << "\nfloat після: ";
    for (int i = 0; i < nf; ++i) std::cout << fArr[i] << ' ';
    std::cout << '\n';

    // char* (спеціалізація)
    const char* tmp[] = {"mango", "apple", "kiwi", "banana"};
    char* strArr[] = {
        const_cast<char*>(tmp[0]),
        const_cast<char*>(tmp[1]),
        const_cast<char*>(tmp[2]),
        const_cast<char*>(tmp[3])
    };
    int ns = 4;
    std::cout << "char* до: ";
    for (int i = 0; i < ns; ++i) std::cout << strArr[i] << ' ';
    insertionSort(strArr, ns);
    std::cout << "\nchar* після: ";
    for (int i = 0; i < ns; ++i) std::cout << strArr[i] << ' ';
    std::cout << '\n';
}




template <typename T>
class Queue
{
private:
    struct Node {
        T data;
        Node* next;
        Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* head_;   // front
    Node* tail_;   // back
    int   size_;

public:
    Queue() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~Queue() { clear(); }

    // Заборонити копіювання
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // Додати елемент в кінець
    void enqueue(const T& val)
    {
        Node* nd = new Node(val);
        if (!tail_) {
            head_ = tail_ = nd;
        } else {
            tail_->next = nd;
            tail_ = nd;
        }
        ++size_;
    }

    // Видалити елемент з початку
    T dequeue()
    {
        if (isEmpty()) {
            std::cerr << "[Queue] Черга порожня!\n";
            // повертаємо дефолтне значення
            return T{};
        }
        Node* old = head_;
        T val = old->data;
        head_ = head_->next;
        if (!head_) tail_ = nullptr;
        delete old;
        --size_;
        return val;
    }

    // Переглянути перший елемент
    T& front()
    {
        if (isEmpty()) {
            std::cerr << "[Queue] Черга порожня!\n";
            static T dummy{};
            return dummy;
        }
        return head_->data;
    }

    bool isEmpty() const { return size_ == 0; }
    int  size()    const { return size_; }

    void clear()
    {
        while (!isEmpty()) dequeue();
    }

    void print() const
    {
        Node* cur = head_;
        std::cout << "Queue[" << size_ << "]: ";
        while (cur) {
            std::cout << cur->data;
            if (cur->next) std::cout << " <- ";
            cur = cur->next;
        }
        std::cout << '\n';
    }
};


void demo_task3()
{
    std::cout << "\n========== Задача 3.3: Параметризована черга ==========\n";

    Queue<int> qi;
    qi.enqueue(10);
    qi.enqueue(20);
    qi.enqueue(30);
    qi.print();
    std::cout << "dequeue -> " << qi.dequeue() << '\n';
    qi.print();
    std::cout << "front   -> " << qi.front()   << '\n';

    Queue<std::string> qs;
    qs.enqueue("hello");
    qs.enqueue("world");
    qs.enqueue("C++");
    qs.print();
    std::cout << "dequeue -> " << qs.dequeue() << '\n';
    qs.print();
}



template <typename T>
class DoublyLinkedList
{
public:
    struct Node {
        T     data;
        Node* prev;
        Node* next;
        Node(const T& val) : data(val), prev(nullptr), next(nullptr) {}
    };

private:
    Node* head_;
    Node* tail_;
    int   size_;

public:
    DoublyLinkedList() : head_(nullptr), tail_(nullptr), size_(0) {}

    ~DoublyLinkedList() { clear(); }

    // Заборонити копіювання
    DoublyLinkedList(const DoublyLinkedList&) = delete;
    DoublyLinkedList& operator=(const DoublyLinkedList&) = delete;

    //  Модифікатори

    void pushBack(const T& val)
    {
        Node* nd = new Node(val);
        if (!tail_) {
            head_ = tail_ = nd;
        } else {
            nd->prev = tail_;
            tail_->next = nd;
            tail_ = nd;
        }
        ++size_;
    }

    void pushFront(const T& val)
    {
        Node* nd = new Node(val);
        if (!head_) {
            head_ = tail_ = nd;
        } else {
            nd->next = head_;
            head_->prev = nd;
            head_ = nd;
        }
        ++size_;
    }

    void popBack()
    {
        if (!tail_) return;
        Node* old = tail_;
        tail_ = tail_->prev;
        if (tail_) tail_->next = nullptr;
        else        head_ = nullptr;
        delete old;
        --size_;
    }

    void popFront()
    {
        if (!head_) return;
        Node* old = head_;
        head_ = head_->next;
        if (head_) head_->prev = nullptr;
        else        tail_ = nullptr;
        delete old;
        --size_;
    }

    void clear()
    {
        while (head_) popFront();
    }


    int   size()    const { return size_; }
    bool  isEmpty() const { return size_ == 0; }
    Node* getHead() const { return head_; }
    Node* getTail() const { return tail_; }


    class Iterator
    {
    private:
        Node* current_;
    public:
        explicit Iterator(Node* node) : current_(node) {}

        T& operator*()  { return current_->data; }
        T* operator->() { return &current_->data; }

        // Префіксний ++
        Iterator& operator++()
        {
            if (current_) current_ = current_->next;
            return *this;
        }
        // Постфіксний ++
        Iterator operator++(int)
        {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        // Префіксний --
        Iterator& operator--()
        {
            if (current_) current_ = current_->prev;
            return *this;
        }
        // Постфіксний --
        Iterator operator--(int)
        {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return current_ != other.current_; }
    };

    // Зворотний ітератор
    class ReverseIterator
    {
    private:
        Node* current_;
    public:
        explicit ReverseIterator(Node* node) : current_(node) {}

        T& operator*()  { return current_->data; }
        T* operator->() { return &current_->data; }

        ReverseIterator& operator++()
        {
            if (current_) current_ = current_->prev;
            return *this;
        }
        ReverseIterator operator++(int)
        {
            ReverseIterator tmp = *this;
            ++(*this);
            return tmp;
        }

        bool operator==(const ReverseIterator& o) const { return current_ == o.current_; }
        bool operator!=(const ReverseIterator& o) const { return current_ != o.current_; }
    };

    // Фабрики ітераторів
    Iterator        begin()  { return Iterator(head_); }
    Iterator        end()    { return Iterator(nullptr); }
    ReverseIterator rbegin() { return ReverseIterator(tail_); }
    ReverseIterator rend()   { return ReverseIterator(nullptr); }
};

// ---- Демонстрація задачі 4 ----
void demo_task4()
{
    std::cout << "\n========== Задача 4.3: Двозв'язний список + ітератор ==========\n";

    DoublyLinkedList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushBack(30);
    list.pushFront(5);
    list.pushFront(1);

    // Прямий прохід ітератором
    std::cout << "Прямий прохід: ";
    for (auto it = list.begin(); it != list.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // Зворотний прохід
    std::cout << "Зворотний прохід: ";
    for (auto it = list.rbegin(); it != list.rend(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // Видалення з кінців
    list.popFront();
    list.popBack();
    std::cout << "Після popFront і popBack: ";
    for (auto it = list.begin(); it != list.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';

    // Рядковий список
    DoublyLinkedList<std::string> strList;
    strList.pushBack("Привіт");
    strList.pushBack("зі");
    strList.pushBack("C++");
    std::cout << "String list: ";
    for (auto it = strList.begin(); it != strList.end(); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';
}



int main()
{
    demo_task1();
    demo_task2();
    demo_task3();
    demo_task4();

    std::cout << "\n========== Програма завершена ==========\n";
    return 0;
}