#include <iostream>
#include <string>
#include <stdio.h>
#include <cstring>
#include <cctype>

int matchDigit(char* regexp, char* text);
int matchWord(char* regexp, char* text);
int matchPlus(char c, char* regexp, char* text);
int matchOptional(char c, char* regexp, char* text);

int matchhere(char* regexp, char* text) {       // 太优雅了
  
    std::cout << "Text: " << text << std::endl;
    std::cout << "RegExp: " << regexp << std::endl;
    std::cout << std::endl;

    if (regexp[0] == '\0') return 1;

    if (regexp[0] == ' ') return matchhere(regexp + 1, text);
    if (regexp[0] == '$' && regexp[1] == '\0') return *text == '\0';
    if (regexp[1] == '+') return matchPlus(regexp[0], regexp + 2, text);
    if (regexp[0] == '.') return matchhere(regexp + 1, text + 1);
    if (regexp[1] == '?') return matchOptional(regexp[0], regexp + 2, text);
    if (regexp[0] == '\\' && regexp[1] == 'd') return matchDigit(regexp + 2, text);
    if (regexp[0] == '\\' && regexp[1] == 'w') return matchWord(regexp + 2, text);
    if (*text != '\0' && (regexp[0] == '.' || regexp[0] == *text)) return matchhere(regexp + 1, text + 1);

    if (*text != '\0') return matchhere(regexp, text + 1);
    return 0;
}

int matchDigit(char* regexp, char* text) {
    do {
        std::cout << "Digit Text: " << text << std::endl;
        if (isdigit(*text)) return matchhere(regexp, text + 1);
    } while (*text++ != '\0');
    return 0;
}

int matchWord(char* regexp, char* text) {
    do {
        std::cout << "Letter Text: " << text << std::endl;
        if (isalnum(*text) || *text == '_') return matchhere(regexp, text + 1);
    } while (*text++ != '\0');
    return 0;
}

int matchPlus(char c, char* regexp, char* text) {
    std::cout << "Plus Text: " << text << std::endl;
    std::cout << "Plus RegExp: " << regexp << std::endl;

    // + 量词要求至少匹配一次
    if (*text == '\0' || (c != '.' && c != *text)) {
        return 0;
    }
    // 尝试匹配一个或多个
    do {
        if (matchhere(regexp, text)) {      // 每次都尝试匹配剩余模式，此处防止无限贪婪匹配
            return 1;
        }
        ++text; // 尝试匹配下一个字符
    } while (*text != '\0' && (c == '.' || c == *text));

    return 0;
}

int matchOptional(char c, char* regexp, char* text) {
    std::cout << "Optional Text: " << text << std::endl;
    std::cout << "Optional RegExp: " << regexp << std::endl;

    return c == *text ? matchhere(regexp, text + 1) : matchhere(regexp, text);
}

int match(char* regexp, char* text) {
    if (regexp[0] == '^' && regexp[1] == *text) return matchhere(regexp + 1, text);   
    if (matchhere(regexp, text)) return 1;
    return 0;
}


bool match_pattern(const std::string& input_line, const std::string& pattern) {
    std::cout << "pattern : " << pattern << std::endl;

    int length = pattern.length();           
    char* regexp = new char[length + 1];    

    strcpy(regexp, pattern.c_str());        // copy pattern to char array

    length = input_line.length();
    char* text = new char[length + 1];

    strcpy(text, input_line.c_str());       // copy input_line to char array

    if (pattern.length() == 1) {            // if pattern is a single character
        return input_line.find(pattern) != std::string::npos;
    }
    else if (pattern[0] == '[' && pattern.back() == ']') {      // if pattern is a character class
        std::string chars_to_match;
        bool negate;
        bool isMatch;

        chars_to_match = pattern.substr(1, pattern.size() - 2);
        negate = chars_to_match[0] == '^';

        if (negate) {
            chars_to_match = chars_to_match.substr(1);      // 移除‘^'
        }
        std::cout << chars_to_match << std::endl;

        // 对于否定字符类，检查是否存在不在字符集中的字符
        if (negate) {
            for (char c : input_line) {
                if (chars_to_match.find(c) == std::string::npos) {
                    return true;  // 如果找到不在字符集中的字符，则匹配成功
                }
            }
            return false;  // 如果所有字符都在字符集中，则匹配失败
        }
        else {
            // 对于正向字符类，检查是否存在在字符集中的字符
            return input_line.find_first_of(chars_to_match) != std::string::npos;
        }

    }
    else if (match(regexp, text) == 1) {
        return true;
    }
    else {
        throw std::runtime_error("Unhandled pattern " + pattern);
    }
}

int main(int argc, char* argv[]) {
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

    // You can use print statements as follows for debugging, they'll be visible when running tests.
    std::cout << "Logs from your program will appear here" << std::endl;

    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    std::string flag = argv[1];
    std::string pattern = argv[2];

    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    // Uncomment this block to pass the first stage
    
     std::string input_line;
     std::getline(std::cin, input_line);


     try {
         if (match_pattern(input_line, pattern)) {
             return 0;
         } else {
             return 1;
         }
     } catch (const std::runtime_error& e) {
         std::cerr << e.what() << std::endl;
         return 1;
     }
}