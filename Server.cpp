#include <iostream>
#include <string>
#include <cctype>

// 计算 pattern 的实际长度
size_t get_pattern_length(const std::string& pattern)
{
    size_t length = 0;
    for (size_t i = 0; i < pattern.length(); ++i) {
        if (pattern[i] == '\\') {
            // 跳过转义字符和下一个字符
            ++i;
            ++length;
        } 
        else if (pattern[i] == '[' ) {
            // 找到对应的 ‘]’
            size_t closing_bracket_pos = pattern.find(']', i);
            if (closing_bracket_pos != std::string::npos) {
                i = closing_bracket_pos;
                ++length;
            } 
            else {
                ++length;
            }
        }
        else {
            ++length;
        }
    }

    return length;
}

bool match_single_char(const std::string& input_line, size_t input_pos, const std::string& pattern, size_t& pattern_pos) {
    // 处理转义字符类
    if (pattern[pattern_pos] == '\\') {
        if (pattern_pos + 1 >= pattern.length()) 
            return false;
        
        char next_char = pattern[pattern_pos + 1];
        pattern_pos++;          // 跳过转义字符

        // 处理转义字符
        if (next_char == 'd') {
            return isdigit(input_line[input_pos]);
        } else if (next_char == 'w') {
            return (isalnum(input_line[input_pos]) || (input_line[input_pos] == '_'));
        }

        return input_line[input_pos] == next_char;
    }
    // 处理字符组
    else if (pattern[pattern_pos] == '[') {
        size_t closing_bracket_pos = pattern.find(']', pattern_pos);
        if (closing_bracket_pos == std::string::npos) 
            return false;
        
        bool negative = (pattern_pos + 1 < pattern.length() && pattern[pattern_pos + 1] == '^');
        size_t chars_start_pos = negative ? pattern_pos + 2 : pattern_pos + 1;
        std::string chars = pattern.substr(chars_start_pos, closing_bracket_pos - chars_start_pos);

        pattern_pos = closing_bracket_pos;  // 更新模式位置到 ']'

        bool char_found = (chars.find(input_line[input_pos]) != std::string::npos);
        return negative ? !char_found : char_found;
    }
    // 处理普通字符
    else {
        return input_line[input_pos] == pattern[pattern_pos];
    }
}

// 判断输入行是否包含模式的匹配
bool match_pattern(const std::string& input_line, const std::string& pattern) {
    size_t pattern_length = get_pattern_length(pattern);

    // 遍历输入行的每个位置，尝试从该位置开始匹配模式
    for (size_t start_pos = 0; start_pos <= input_line.length() - pattern_length; ++start_pos) {
        size_t input_pos = start_pos;
        size_t pattern_pos = 0;
        bool matched = true;

        std::cout << input_line.substr(input_pos, pattern.length()) << std::endl;

        // 尝试从当前位置开始匹配整个模式
        while (input_pos < input_line.length() && pattern_pos < pattern_length) {
            // 跳过模式中断空格和输入行中的空格
            if (pattern[pattern_pos] == ' ') {
                if (input_line[input_pos] != ' ') {
                    matched = false;
                    break;
                }

                ++input_pos;
                ++pattern_pos;
                continue;
            }
            
            // 处理单个字符或字符类的匹配
            if (!match_single_char(input_line, input_pos, pattern, pattern_pos)) {
                matched = false;
                break;
            }

            // 移动到下一个字符 
            ++input_pos;
            ++pattern_pos;
        }

        // 如果模式完全匹配，返回 true
        if (matched && pattern_pos == pattern_length) {
            return true;
        }
    }   

    // 没有找到匹配
    return false;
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
