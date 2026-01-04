#include <iostream>
#include <vector>

using namespace std;

class String {
private:
    char* data;
    size_t length;

    static size_t custom_strlen(const char* str) {
        size_t len = 0;
        if (str) {
            while (str[len] != '\0') {
                len++;
            }
        }
        return len;
    }

    static void custom_strcpy(char* dest, const char* src) {
        if (src && dest) {
            size_t i = 0;
            while (src[i] != '\0') {
                dest[i] = src[i];
                i++;
            }
            dest[i] = '\0';
        }
    }

    static void custom_strcat(char* dest, const char* src) {
        if (src && dest) {
            size_t dest_len = custom_strlen(dest);
            size_t i = 0;
            while (src[i] != '\0') {
                dest[dest_len + i] = src[i];
                i++;
            }
            dest[dest_len + i] = '\0';
        }
    }

    static int custom_strcmp(const char* str1, const char* str2) {
        if (!str1 || !str2) {
            return str1 == str2 ? 0 : (str1 ? 1 : -1);
        }

        size_t i = 0;
        while (str1[i] != '\0' && str2[i] != '\0') {
            if (str1[i] != str2[i]) {
                return str1[i] - str2[i];
            }
            i++;
        }
        return str1[i] - str2[i];
    }

    static bool custom_isspace(char ch) {
        return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
    }

    static char custom_toupper(char ch) {
        if (ch >= 'a' && ch <= 'z') {
            return ch - ('a' - 'A');
        }
        return ch;
    }

    static char custom_tolower(char ch) {
        if (ch >= 'A' && ch <= 'Z') {
            return ch + ('a' - 'A');
        }
        return ch;
    }

    static const char* custom_strstr(const char* haystack, const char* needle) {
        if (!haystack || !needle || !needle[0]) {
            return nullptr;
        }

        size_t needle_len = custom_strlen(needle);
        for (size_t i = 0; haystack[i] != '\0'; i++) {
            bool found = true;
            for (size_t j = 0; j < needle_len; j++) {
                if (haystack[i + j] != needle[j]) {
                    found = false;
                    break;
                }
            }
            if (found) {
                return haystack + i;
            }
        }
        return nullptr;
    }

    static void custom_strncpy(char* dest, const char* src, size_t n) {
        if (dest && src) {
            size_t i = 0;
            while (i < n && src[i] != '\0') {
                dest[i] = src[i];
                i++;
            }
            while (i < n) {
                dest[i] = '\0';
                i++;
            }
        }
    }

public:

    String() : data(nullptr), length(0) {
        data = new char[1];
        data[0] = '\0';
    }


    String(const char* str) {
        if (str == nullptr) {
            data = new char[1];
            data[0] = '\0';
            length = 0;
        }
        else {
            length = custom_strlen(str);
            data = new char[length + 1];
            custom_strcpy(data, str);
        }
    }

    String(char ch) {
        data = new char[2];
        data[0] = ch;
        data[1] = '\0';
        length = 1;
    }

    // Принимает временный объект (r-value reference)
    String(String&& other) noexcept
        : data(other.data), length(other.length) {
        other.data = nullptr;
        other.length = 0;
    }

    // Конструктор копирования
    String(const String& other) {
        length = other.length;
        data = new char[length + 1];
        custom_strcpy(data, other.data);
    }

    ~String() {
        delete[] data;
    }

    String& operator=(const String& other) {
        cout << "Вызван оператор присваивания с копированием" << endl;

        if (this != &other) {
            delete[] data;

            length = other.length;
            data = new char[length + 1];
            custom_strcpy(data, other.data);
        }
        return *this;
    }

    // Принимает временный объект (r-value reference)
    String& operator=(String&& other) noexcept {
        cout << "Вызван оператор присваивания с перемещением" << endl;

        if (this != &other) {
            delete[] data;

            data = other.data;
            length = other.length;

            other.data = nullptr;
            other.length = 0;
        }
        return *this;
    }

    String& operator=(const char* str) {
        delete[] data;

        if (str == nullptr) {
            data = new char[1];
            data[0] = '\0';
            length = 0;
        }
        else {
            length = custom_strlen(str);
            data = new char[length + 1];
            custom_strcpy(data, str);
        }
        return *this;
    }

    static String createTempString(const char* str) {
        return String(str);
    }


    // a
    size_t getLength() const {
        return length;
    }

    // b
    char* getString() {
        return data;
    }

    // c
    const char* getCString() const {
        return data;
    }
    bool isValid() const {
        return data != nullptr;
    }

    String operator+(const String& other) const {
        String result;
        delete[] result.data;

        result.length = length + other.length;
        result.data = new char[result.length + 1];

        custom_strcpy(result.data, data);
        custom_strcat(result.data, other.data);

        return result;
    }

    String operator+(const char* str) const {
        return *this + String(str);
    }

    String& operator+=(const String& other) {
        size_t newLength = length + other.length;
        char* newData = new char[newLength + 1];

        custom_strcpy(newData, data);
        custom_strcat(newData, other.data);

        delete[] data;
        data = newData;
        length = newLength;

        return *this;
    }

    String& operator+=(const char* str) {
        *this += String(str);
        return *this;
    }

    bool operator==(const String& other) const {
        return custom_strcmp(data, other.data) == 0;
    }

    bool operator!=(const String& other) const {
        return custom_strcmp(data, other.data) != 0;
    }

    bool operator<(const String& other) const {
        return custom_strcmp(data, other.data) < 0;
    }

    bool operator>(const String& other) const {
        return custom_strcmp(data, other.data) > 0;
    }

    bool operator<=(const String& other) const {
        return custom_strcmp(data, other.data) <= 0;
    }

    bool operator>=(const String& other) const {
        return custom_strcmp(data, other.data) >= 0;
    }

    char& operator[](size_t index) {
        if (index >= length) {
            static char dummy = '\0';
            return dummy;
        }
        return data[index];
    }

    const char& operator[](size_t index) const {
        if (index >= length) {
            static const char dummy = '\0';
            return dummy;
        }
        return data[index];
    }

    friend ostream& operator<<(ostream& os, const String& str) {
        if (str.data) {
            for (size_t i = 0; i < str.length; i++) {
                os << str.data[i];
            }
        }
        else {
            os << "[ПЕРЕМЕЩЕННЫЙ ОБЪЕКТ]";
        }
        return os;
    }


    friend istream& operator>>(istream& is, String& str) {
        vector<char> buffer;
        char ch;

        while (is.get(ch) && custom_isspace(ch)) {}

        if (is) {
            buffer.push_back(ch);
            while (is.get(ch) && !custom_isspace(ch)) {
                buffer.push_back(ch);
            }

            delete[] str.data;
            str.length = buffer.size();
            str.data = new char[str.length + 1];
            for (size_t i = 0; i < buffer.size(); i++) {
                str.data[i] = buffer[i];
            }
            str.data[str.length] = '\0';
        }

        return is;
    }


    bool isEmpty() const {
        return length == 0 || (data && data[0] == '\0');
    }

    void clear() {
        delete[] data;
        data = new char[1];
        data[0] = '\0';
        length = 0;
    }

    int find(const String& substr) const {
        if (!data || !substr.data) return -1;

        const char* pos = custom_strstr(data, substr.data);
        if (pos == nullptr) {
            return -1;
        }
        return static_cast<int>(pos - data);
    }

    int find(const char* substr) const {
        return find(String(substr));
    }

    String substring(size_t start, size_t count = 0) const {
        if (!data || start >= length) {
            return String();
        }

        if (count == 0 || start + count > length) {
            count = length - start;
        }

        char* buffer = new char[count + 1];
        custom_strncpy(buffer, data + start, count);
        buffer[count] = '\0';

        String result(buffer);
        delete[] buffer;
        return result;
    }

    String toUpper() const {
        if (!data) return *this;

        String result = *this;
        for (size_t i = 0; i < result.length; i++) {
            result.data[i] = custom_toupper(result.data[i]);
        }
        return result;
    }

    String toLower() const {
        if (!data) return *this;

        String result = *this;
        for (size_t i = 0; i < result.length; i++) {
            result.data[i] = custom_tolower(result.data[i]);
        }
        return result;
    }

    String trim() const {
        if (!data || isEmpty()) {
            return *this;
        }

        size_t start = 0;
        while (start < length && custom_isspace(data[start])) {
            start++;
        }

        if (start == length) {
            return String();
        }

        size_t end = length - 1;
        while (end > start && custom_isspace(data[end])) {
            end--;
        }

        return substring(start, end - start + 1);
    }

    bool startsWith(const String& substr) const {
        if (!data || !substr.data || substr.length > length) {
            return false;
        }

        for (size_t i = 0; i < substr.length; i++) {
            if (data[i] != substr.data[i]) {
                return false;
            }
        }
        return true;
    }

    bool endsWith(const String& substr) const {
        if (!data || !substr.data || substr.length > length) {
            return false;
        }

        size_t offset = length - substr.length;
        for (size_t i = 0; i < substr.length; i++) {
            if (data[offset + i] != substr.data[i]) {
                return false;
            }
        }
        return true;
    }

    String replace(const String& oldStr, const String& newStr) const {
        if (!data || oldStr.isEmpty() || find(oldStr) == -1) {
            return *this;
        }

        String result;
        size_t pos = 0;
        int oldPos;

        while ((oldPos = find(oldStr, pos)) != -1) {
            result += substring(pos, oldPos - pos);
            result += newStr;
            pos = static_cast<size_t>(oldPos) + oldStr.length;
        }

        if (pos < length) {
            result += substring(pos);
        }

        return result;
    }

    int find(const String& substr, size_t startPos) const {
        if (!data || !substr.data || startPos >= length) {
            return -1;
        }

        const char* pos = custom_strstr(data + startPos, substr.data);
        if (pos == nullptr) {
            return -1;
        }
        return static_cast<int>(pos - data);
    }

    vector<char> toVector() const {
        vector<char> result;
        if (data) {
            for (size_t i = 0; i < length; i++) {
                result.push_back(data[i]);
            }
        }
        return result;
    }
};


String operator+(const char* lhs, const String& rhs) {
    return String(lhs) + rhs;
}



void demonstrateMoveSemantics() {


    String s1 = "Hello World!";
    cout << "s1 = \"" << s1 << "\" (длина: " << s1.getLength()
        << ", валиден: " << (s1.isValid() ? "да" : "нет") << ")\n\n";

    //Конструктор перемещения
    String s2 = std::move(s1);
    cout << "String s2 = std::move(s1);\n";
    cout << "s2 = \"" << s2 << "\" (длина: " << s2.getLength()
        << ", валиден: " << (s2.isValid() ? "да" : "нет") << ")\n";
    cout << "s1 = \"" << s1 << "\" (длина: " << s1.getLength()
        << ", валиден: " << (s1.isValid() ? "да" : "нет") << ")\n\n";

    String s3;
    s3 = std::move(s2);
    cout << "s3 = std::move(s2);\n";
    cout << "s3 = \"" << s3 << "\" (длина: " << s3.getLength()
        << ", валиден: " << (s3.isValid() ? "да" : "нет") << ")\n";
    cout << "s2 = \"" << s2 << "\" (длина: " << s2.getLength()
        << ", валиден: " << (s2.isValid() ? "да" : "нет") << ")\n\n";

    //Перемещение временного объекта
    String s4 = String::createTempString("Temporary String");
    cout << "String s4 = String::createTempString(...);\n";
    cout << "s4 = \"" << s4 << "\" (длина: " << s4.getLength()
        << ", валиден: " << (s4.isValid() ? "да" : "нет") << ")\n\n";

    //Возврат из функции
    auto createString = []() -> String {
        return String("String from function");
        };
    String s5 = createString();  // 
    cout << "String s5 = createString();\n";
    cout << "s5 = \"" << s5 << "\" (длина: " << s5.getLength()
        << ", валиден: " << (s5.isValid() ? "да" : "нет") << ")\n\n";

    String source1 = "This is a long string that should demonstrate the difference";
    cout << "С копированием:\n";
    String copy1 = source1;

    String source2 = "This is another long string";
    cout << "С перемещением:\n";
    String copy2 = std::move(source2);

    cout << "copy1 = \"" << copy1 << "\"\n";
    cout << "copy2 = \"" << copy2 << "\"\n";
    cout << "source2 после перемещения: \"" << source2 << "\"\n\n";

    vector<String> strings;

    cout << "Добавление с копированием:\n";
    String str1 = "First";
    strings.push_back(str1);

    cout << "Добавление с перемещением:\n";
    String str2 = "Second";
    strings.push_back(std::move(str2));

    cout << "Добавление временного объекта:\n";
    strings.push_back(String("Third"));

    cout << "Вектор содержит: ";
    for (const auto& s : strings) {
        cout << "\"" << s << "\" ";
    }
    cout << endl;

    cout << "str1 после копирования: \"" << str1 << "\"\n";
    cout << "str2 после перемещения: \"" << str2 << "\"\n\n";

    String dangerous = "Important data";
    cout << "Исходная строка: \"" << dangerous << "\"\n";

    String thief = std::move(dangerous);
    cout << "После перемещения в thief: \"" << thief << "\"\n";
    cout << "dangerous теперь: \"" << dangerous << "\"\n";

    cout << "Попытка использовать перемещенный объект:\n";
    if (!dangerous.isValid()) {
        cout << "Объект перемещен, использовать нельзя!\n";
    }
    else {
        dangerous += " more text";
        cout << "Результат: \"" << dangerous << "\"\n";
    }
}


void demonstratePerformanceBenefits() {

    String largeString;
    for (int i = 0; i < 100; i++) {
        largeString += "abcdefghij";
    }

    cout << "Длина большой строки: " << largeString.getLength() << " символов\n\n";

    cout << "String copy1 = largeString;\n";
    String copy1 = largeString;

    cout << "String move1 = std::move(largeString);\n";
    String move1 = std::move(largeString);


    cout << "copy1 содержит данные: " << (copy1.isValid() ? "да" : "нет")
        << ", длина: " << copy1.getLength() << "\n";
    cout << "move1 содержит данные: " << (move1.isValid() ? "да" : "нет")
        << ", длина: " << move1.getLength() << "\n";
    cout << "largeString содержит данные: " << (largeString.isValid() ? "да" : "нет")
        << ", длина: " << largeString.getLength() << "\n";
}

int main() {


    demonstrateMoveSemantics();
    demonstratePerformanceBenefits();

    auto getGreeting = []() -> String {
        String result = "Hello, ";
        result += "World!";
        return result;
        };

    String greeting = getGreeting();
    cout << "1 " << greeting << "\n\n";

    cout << "2\n";
    String a = "Apple";
    String b = "Banana";

    cout << "До обмена: a = \"" << a << "\", b = \"" << b << "\"\n";

    String temp = move(a);
    a = move(b);
    b = move(temp);

    cout << "После обмена: a = \"" << a << "\", b = \"" << b << "\"\n\n";

    vector<String> fruits;

    fruits.push_back(String("Apple"));
    fruits.push_back(String("Banana"));
    fruits.push_back(String("Cherry"));

    String firstFruit = move(fruits[0]);
    cout << "Извлекли первый фрукт: \"" << firstFruit << "\"\n";
    cout << "Первый фрукт в векторе теперь: \"" << fruits[0] << "\"\n";

}