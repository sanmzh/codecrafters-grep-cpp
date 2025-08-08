#include <iostream>
#include <string>
#include <cctype>
#include <unordered_map>
#include <vector>


enum class TokenType {
    Literal,        // 普通字符
    Digit,          // \d 数字
    Word,           // \w 字母
    CharacterGroup, // [] 字符组
    NegativeCharacterGroup, // [^] 否定字符组
};

struct Token {
    TokenType type;
    char value;     // 用于 Literal
    std::unordered_map<char, bool> char_group;      // 用于 []

    Token(TokenType type, char value = '\0') : type(type), value(value) { }
};

void print_tokens(const std::vector<Token>& tokens) {
    for (const auto& token : tokens) {
        std::cout << "Token type: ";
        switch (token.type) {
            case TokenType::Literal:
                std::cout << "Literal, value: " << token.value << std::endl;
                break;
            case TokenType::Digit:
                std::cout << "Digit" << std::endl;
                break;
            case TokenType::Word:
                std::cout << "Word" << std::endl;
                break;
            case TokenType::CharacterGroup:
                std::cout << "CharacterGroup" << std::endl;
                for (const auto& pair : token.char_group) {
                    std::cout << "Character: " << pair.first << ", included: " << (pair.second ? "true" : "false") << std::endl;
                }
                break;
            case TokenType::NegativeCharacterGroup:
                std::cout << "NegativeCharacterGroup" << std::endl;
                for (const auto& pair : token.char_group) {
                    std::cout << "Character: " << pair.first << ", included: " << (pair.second ? "true" : "false") << std::endl;
                }
                break;
        }
        std::cout << std::endl;
    }
}

/**
 * @class PatternTokenizer
 * @brief 一个用于将模式字符串转换为标记(Token)的类
 */
class PatternTokenizer {
public:
    /**
     * @brief 将模式字符串转换为标记(Token)序列
     * @param pattern 输入的模式字符串
     * @return std::vector<Token> 返回解析后的标记序列
     */
    static std::vector<Token> tokenize(const std::string& pattern) {
        std::vector<Token> tokens;

        for (size_t i = 0; i < pattern.length(); ++i) {
            if (pattern[i] == '\\') {
                // 转义字符
                if (i + 1 >= pattern.length()) {
                    // 如果是最后一个字符，则当作普通字符处理
                    tokens.emplace_back(TokenType :: Literal, '\\');
                    continue;
                }

                char next_char = pattern[i + 1];
                ++i;        // 跳过转义字符
                
                if (next_char == 'd') {
                    tokens.emplace_back(TokenType :: Digit);
                }
                else if (next_char == 'w') {
                    tokens.emplace_back(TokenType :: Word);
                }
                else {
                    tokens.emplace_back(TokenType :: Literal, next_char);
                }
            }
            else if (pattern[i] == '[') {
                // 字符组
                size_t closing_bracket_pos = pattern.find(']', i);
                if (closing_bracket_pos == std::string::npos) {
                    tokens.emplace_back(TokenType :: Literal, '[');
                    continue;
                }

                bool negative = (i + 1 < pattern.length() && pattern[i + 1] == '^');
                size_t chars_start_pos = negative ? i + 2 : i + 1;
                std::string chars = pattern.substr(chars_start_pos, closing_bracket_pos - chars_start_pos);

                Token token(negative ? TokenType :: NegativeCharacterGroup : TokenType :: CharacterGroup);

                // 初始化字符组映射
                for (char c = 0; c < 127; ++c) { // ASCII
                    token.char_group[c] = (chars.find(c) != std::string::npos);    
                }

                tokens.push_back(token);
                i = closing_bracket_pos;
            }
            else {
                // 普通字符
                tokens.emplace_back(TokenType :: Literal, pattern[i]);
            }

        }
        // print_tokens(tokens);   // DEBUG
        return tokens;
        
    }
};


/**
 * PatternMatcher类用于实现模式匹配功能，能够根据给定的模式字符串在输入文本中查找匹配项
 */
class PatternMatcher {
private:
    // 存储分词后的标记集合
    // 这些标记用于后续的模式匹配操作
    std::vector<Token> tokens_;

    bool match_token(const Token& token, char c) const {
        switch (token.type) {
            case TokenType :: Literal:
                return token.value == c;
            case TokenType :: Digit:
                return std::isdigit(c);
            case TokenType :: Word:
                return (std::isalnum(c) || c == '_');
            case TokenType :: CharacterGroup:
                return token.char_group.at(c);
            case TokenType :: NegativeCharacterGroup:
                return !token.char_group.at(c);
            default:
                return false;
        }
    }
//    bool match_token(const Token& token, char c) const {
//     std::cerr << "Matching token type: ";
//     switch (token.type) {
//         case TokenType::Literal:
//             std::cerr << "Literal, value: " << token.value << std::endl;
//             std::cerr << "Matching char: " << c << std::endl;
//             return token.value == c;
//         case TokenType::Digit:
//             std::cerr << "Digit" << std::endl;
//             std::cerr << "Matching char: " << c << std::endl;
//             return std::isdigit(c);
//         case TokenType::Word:
//             std::cerr << "Word" << std::endl;
//             std::cerr << "Matching char: " << c << std::endl;
//             return (std::isalnum(c) || c == '_');
//         case TokenType::CharacterGroup:
//             std::cerr << "CharacterGroup, checking char: '" << c << "' (ASCII: " << (int)c << ")" << std::endl;
//             // 检查字符是否在map中
//             if (token.char_group.find(c) == token.char_group.end()) {
//                 std::cerr << "Character not found in char_group map!" << std::endl;
//                 return false;
//             }
//             return token.char_group.at(c);
//         case TokenType::NegativeCharacterGroup:
//             std::cerr << "NegativeCharacterGroup, checking char: '" << c << "' (ASCII: " << (int)c << ")" << std::endl;
//             // 检查字符是否在map中
//             if (token.char_group.find(c) == token.char_group.end()) {
//                 std::cerr << "Character not found in char_group map!" << std::endl;
//                 return true; // 对于否定字符组，如果字符不在map中，应该返回true
//             }
//             return !token.char_group.at(c);
//         default:
//             std::cerr << "Unknown token type" << std::endl;
//             return false;
//     }
// }
 

    bool match_at_position(std::string_view input, size_t pos) const {
        if (pos + tokens_.size() > input.size()) {
            return false;
        }

        for (size_t i = 0; i < tokens_.size(); ++i) {
            if (!match_token(tokens_[i], input[pos + i])) {
                return false;
            }
        }

        return true;
    }

public:
    PatternMatcher(const std::string& pattern) : tokens_(PatternTokenizer::tokenize(pattern)) { }

    bool match(std::string_view input) const {
        for (size_t i = 0; i <= input.length() - tokens_.size(); ++i) {
            if (match_at_position(input, i)) {
                return true;
            }
        }

        return false;
    }
};

int main(int argc, char* argv[])
{
    // Flush after every std::cout / std::cerr
    std::cout << std::unitbuf;
    std::cerr << std::unitbuf;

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

    // 创建模式匹配器
    PatternMatcher matcher(pattern);

    std::string input_line;
    std::getline(std::cin, input_line);

    try {
        if (matcher.match(input_line)) {
            return 0;       
        }
        else {
            return 1;
        }
    }
    catch (const std::runtime_error& e) {
        std::cerr << e.what() << std::endl;
        return 1;
    }
}