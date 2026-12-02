#pragma once

#include <algorithm>
#include <cstring>
#include <iostream>

class String {
    char* str = nullptr;
    size_t size = 0;
    size_t capacity = 0;

    void Reallocate(size_t new_capacity) {
        char* temp = new char[new_capacity + 1];
        std::copy(str, str + size + 1, temp);
        delete[] str;
        str = temp;
        capacity = new_capacity;
    }

    public:
        String() : str(new char[1]), size(0), capacity(0) {
            str[0] = '\0';
        }

        String(const String& other) : str(new char[other.size + 1]), size(other.size), capacity(other.size) {
            std::copy(other.str, other.str + size + 1, str);
        }

        String(String&& other) : str(other.str), size(other.size), capacity(other.capacity) {
            other.str = nullptr;
            other.size = 0;
            other.capacity = 0;
        }

        String(const char* c_str) {
            if (c_str == nullptr) {
                str = new char[1];
                str[0] = '\0';
                size = 0;
                capacity = 0;
            } else {
                size = std::strlen(c_str);
                capacity = size;
                str = new char[size + 1];
                std::copy(c_str, c_str + size + 1, str);
            }
        }

        String(size_t length, char symbol) : str(new char[length + 1]), size(length), capacity(length) {
            std::fill(str, str + length, symbol);
            str[length] = '\0';
        }

        ~String() {
            delete[] str;
        }

        String& operator=(const String& other) {
            if (this == &other) {
                return *this;
            }
            if (capacity < other.size) {
                delete[] str;
                str = new char[other.size + 1];
                capacity = other.size;
            }
            size = other.size;
            std::copy(other.str, other.str + size + 1, str);
            return *this;
        }

        char& operator[](size_t index) {
            return str[index];
        }

        const char& operator[](size_t index) const {
            return str[index];
        }

        size_t Length() const {
            return size;
        }

        size_t Size() const {
            return size;
        }

        size_t Capacity() const {
            return capacity;
        }

        bool Empty() const {
            return size == 0;
        }

        void PushBack(char c) {
            if (size == capacity) {
                size_t new_capacity = (capacity == 0) ? 1 : capacity * 2;
                Reallocate(new_capacity);
            }
            str[size] = c;
            ++size;
            str[size] = '\0';
        }

        void PopBack() {
            if (size > 0) {
                --size;
                str[size] = '\0';
            }
        }

        String& operator+=(char c) {
            PushBack(c);
            return *this;
        }

        String& operator+=(const String& other) {
            size_t len = other.size;
            if (len == 0) {
                return *this;
            }
            if (size + len > capacity) {
                size_t new_capacity = std::max(capacity * 2, size + len);
                char* temp = new char[new_capacity + 1];
                std::copy(str, str + size, temp);
                std::copy(other.str, other.str + len, temp + size);
                temp[size + len] = '\0';
                delete[] str;
                str = temp;
                capacity = new_capacity;
                size += len;
                return *this;
            }
            std::copy(other.str, other.str + len, str + size);
            size += len;
            str[size] = '\0';
            return *this;
        }

        void Clear() {
            size = 0;
            str[0] = '\0';
        }

        void ShrinkToFit() {
            if (capacity > size) {
                Reallocate(size);
            }
        }

        char& Front() {
            return str[0];
        }

        const char& Front() const {
            return str[0];
        }

        char& Back() {
            return str[size - 1];
        }

        const char& Back() const {
            return str[size - 1];
        }

        size_t Find(const String& substring) const {
            if (substring.size == 0) {
                return 0;
            }
            if (substring.size > size) {
                return size;
            }
            for (size_t i = 0; i <= size - substring.size; ++i) {
                if (std::memcmp(str + i, substring.str, substring.size) == 0) {
                    return i;
                }
            }
            return size;
        }

        size_t Rfind(const String& substring) const {
            if (substring.size == 0) {
                return size;
            }
            if (substring.size > size) {
                return size;
            }
            for (size_t i = size - substring.size + 1; i > 0; --i) {
                if (std::memcmp(str + (i - 1), substring.str, substring.size) == 0) {
                    return i - 1;
                }
            }
            return size;
        }

        String Substr(size_t start, size_t count) const {
            if (start >= size) {
                return String();
            }
            size_t actual_count = std::min(count, size - start);
            String result(actual_count, '\0');
            std::copy(str + start, str + start + actual_count, result.str);
            return result;
        }

        char* Data() {
            return str;
        }

        const char* Data() const {
            return str;
        }

        friend String operator+(const String& left, const String& right) {
            String result(left.size + right.size, '\0');
            std::copy(left.str, left.str + left.size, result.str);
            std::copy(right.str, right.str + right.size, result.str + left.size);
            return result;
        }

        friend String operator+(const String& left, char right) {
            String result(left.size + 1, '\0');
            std::copy(left.str, left.str + left.size, result.str);
            result.str[left.size] = right;
            return result;
        }

        friend String operator+(char left, const String& right) {
            String result(right.size + 1, '\0');
            result.str[0] = left;
            std::copy(right.str, right.str + right.size, result.str + 1);
            return result;
        }
};

    bool operator==(const String& left, const String& right) {
        return left.Size() == right.Size() and std::memcmp(left.Data(), right.Data(), left.Size()) == 0;
    }

    bool operator!=(const String& left, const String& right) {
        return not (left == right);
    }

    bool operator<(const String& left, const String& right) {
        size_t min_len = std::min(left.Size(), right.Size());
        int cmp = std::memcmp(left.Data(), right.Data(), min_len);
        if (cmp != 0) {
            return cmp < 0;
        }
        return left.Size() < right.Size();
    }

    bool operator>(const String& left, const String& right) {
        return right < left;
    }

    bool operator<=(const String& left, const String& right) {
        return not (right < left);
    }

    bool operator>=(const String& left, const String& right) {
        return not (left < right);
    }

    std::ostream& operator<<(std::ostream& os, const String& s) {
        os.write(s.Data(), static_cast<std::streamsize>(s.Size()));
        return os;
    }

    std::istream& operator>>(std::istream& is, String& s) {
        s.Clear();

        char c;
        while (is.get(c)) {
            bool is_not_space = not(c == ' ' or
                                c == '\n' or
                                c == '\t' or
                                c == '\r' or
                                c == '\v' or
                                c == '\f');
            if (is_not_space) {
                s.PushBack(c);
                break;
            }
        }
        if (!is) {
            return is;
        }

        while (true) {
            int next = is.peek();
            char c = static_cast<char>(next);
            bool is_space = c == ' ' or
                            c == '\n' or
                            c == '\t' or
                            c == '\r' or
                            c == '\v' or
                            c == '\f';
            if (next == std::char_traits<char>::eof() or is_space) {
                break;
            }
            s.PushBack(static_cast<char>(is.get()));
        }
        return is;
}
