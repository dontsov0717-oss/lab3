#include <iostream>
using namespace std;

template<class T>
class MyUnique
{
    T* p = nullptr;

public:
    explicit MyUnique(T* ptr) : p(ptr) {}

    ~MyUnique() {
        delete p;
    }

    MyUnique(const MyUnique&) = delete;
    MyUnique& operator=(const MyUnique&) = delete;

    MyUnique(MyUnique&& other) {
        p = other.p;
        other.p = nullptr;
    }

    MyUnique& operator=(MyUnique&& other) {
        if (this != &other) {
            delete p;
            p = other.p;
            other.p = nullptr;
        }
        return *this;
    }

    T* get() const { return p; }
    T& operator*() { return *p; }
    T* operator->() { return p; }
};

template<class T>
class MyShared
{
    T* p = nullptr;
    size_t* cnt = nullptr;

    void del() {
        if (cnt) {
            (*cnt)--;
            if (*cnt == 0) {
                delete p;
                delete cnt;
            }
            p = nullptr;
            cnt = nullptr;
        }
    }

public:
    explicit MyShared(T* ptr) : p(ptr) {
        if (ptr)
            cnt = new size_t(1);
        else
            cnt = nullptr;
    }

    ~MyShared() {
        del();
    }

    MyShared(const MyShared& other) {
        p = other.p;
        cnt = other.cnt;
        if (p)
            (*cnt)++;
    }

    MyShared& operator=(const MyShared& other) {
        if (this != &other) {
            del();
            p = other.p;
            cnt = other.cnt;
            if (p)
                (*cnt)++;
        }
        return *this;
    }

    MyShared(MyShared&& other) {
        p = other.p;
        cnt = other.cnt;
        other.p = nullptr;
        other.cnt = nullptr;
    }

    MyShared& operator=(MyShared&& other) {
        if (this != &other) {
            del();
            p = other.p;
            cnt = other.cnt;
            other.p = nullptr;
            other.cnt = nullptr;
        }
        return *this;
    }

    T* get() const { return p; }
    T& operator*() { return *p; }
    T* operator->() { return p; }

    size_t getCount() const {
        return cnt ? *cnt : 0;
    }
};

int main() {
    MyUnique<int> u1(new int(10));
    cout << *u1 << endl;
    MyUnique<int> u2 = move(u1);
    MyUnique<int> u3(new int(30));
    u3 = move(u2);
    cout << *u3 << endl;
    cout << *u3.get() << endl;
    MyUnique<int> u4(new int(50));
    cout << *(u4.operator->()) << endl;
    MyShared<int> s1(new int(100));
    MyShared<int> s2 = s1;
    MyShared<int> s3(s2);
    MyShared<int> s4 = move(s3);
    cout << *s4 << endl;
    cout << s4.getCount() << endl;
    MyShared<int> s5(new int(200));
    s5 = s4;
    cout << s5.getCount() << endl;
    cout << *s5.get() << endl;
    cout << *(s5.operator->()) << endl;
    return 0;
}