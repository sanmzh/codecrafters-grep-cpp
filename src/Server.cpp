#include <iostream>
#include <string>

// 判断输入行是否匹配模式
bool match_pattern(const std::string& input_line, const std::string& pattern) {
    // 如果模式长度为1，则直接在输入行中查找模式
    if (pattern.length() == 1) {
        return input_line.find(pattern) != std::string::npos;
    }
    // 如果模式长度为2，则直接在输入行中查找模式
    if (pattern.length() == 2) {
        // 如果模式为 "\\d"，则匹配数字
        if (pattern == "\\d") {
           return input_line.find_first_of("0123456789") != std::string::npos;
        }
        // 如果模式为 "\\w"，则 matches any alphanumeric character (a-z, A-Z, 0-9, _).
        if (pattern == "\\w") {
            return input_line.find_first_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_") != std::string::npos;
        }
        return input_line.find(pattern) != std::string::npos;
    }
    // 处理字符组[xyz]
    else if (pattern.length() >= 3 && pattern[0] == '[' && pattern[pattern.length() - 1] == ']') {
        // 检查是否为负字符组[^xyz]
        if (pattern.length() >= 4 && pattern[1] == '^') {
            std::string characters = pattern.substr(2, pattern.length() - 3);
            // 检查是否 input_line 中是否至少有一个字符不在负字符组[xyz]中
            for (char c : input_line) {
                if (characters.find(c) == std::string::npos) {
                    return true;
                }
            }
            return false;
        }
        // 处理正字符组[xyz]
        else {
            std::string characters = pattern.substr(1, pattern.length() - 2);
            return input_line.find_first_of(characters) != std::string::npos;
        }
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
    // std::cerr << "Logs from your program will appear here" << std::endl;

    // 检查是否输入了两个参数
    if (argc != 3) {
        std::cerr << "Expected two arguments" << std::endl;
        return 1;
    }

    // 获取第一个参数作为flag
    std::string flag = argv[1];
    // 获取第二个参数作为pattern
    std::string pattern = argv[2];


    // 检查flag是否为"-E"
    if (flag != "-E") {
        std::cerr << "Expected first argument to be '-E'" << std::endl;
        return 1;
    }

    
    // 读取输入的一行
    std::string input_line;
    std::getline(std::cin, input_line);
    
    try {
        // 调用match_pattern函数，判断输入的一行是否匹配pattern
        if (match_pattern(input_line, pattern)) {
            return 0;
        } else {
            return 1;
        }
    } catch (const std::runtime_error& e) {
        // 如果匹配过程中出现异常，输出异常信息
        std::cerr << e.what() << std::endl;
        return 1;
    }
}
