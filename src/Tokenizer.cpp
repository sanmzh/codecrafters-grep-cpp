#include "Tokenizer.h"


/**
 * Tokenizer类的tokenize方法，用于将输入的字符串转换为Token向量
 * @param input 要进行词法分析的输入字符串
 * @return 返回一个包含Token的unique_ptr智能指针
 */
std::unique_ptr<std::vector<Token> > Tokenizer::tokenize(const std::string &input) {
    // 创建一个Token向量用于存储结果
    std::vector<Token> tokens;
    // 遍历输入字符串的每个字符
    for (std::string::const_iterator it = input.begin(); it != input.end(); ++it) {
        // 使用switch语句处理不同类型的字符
        switch (*it) {
            // 处理转义字符
            case '\\': {
                ++it; // 移动到下一个字符
                // 检查是否到达字符串末尾
                if (it == input.end()) {
                    throw std::runtime_error("Unexpected end of pattern after escape character");
                }
                // 处理不同的转义序列
                switch (*it) {
                    case 'w':
                        tokens.emplace_back(Token::ALPHANUM);
                        break;
                    case 'd':
                        tokens.emplace_back(Token::DIGIT);
                        break;
                    case '\\':
                        tokens.emplace_back(Token::LITERAL, std::string{'\\'});
                        break;
                    default:
                        throw std::runtime_error("Unexpected escape sequence: \\" + std::string{*it});
                }
                break;
            }
            // 处理字符组
            case '[': {
                ++it; // 移动到下一个字符
                // 检查是否到达字符串末尾
                if (it == input.end()) {
                    throw std::runtime_error("Unexpected end of pattern after '['");
                }
                // 确定Token类型（是否为否定字符组）
                Token::Type tokenType;
                if (*it == '^') {
                    tokenType = Token::NEG_GROUP;
                    ++it;
                } else {
                    tokenType = Token::GROUP;
                }
                // 记录字符组开始位置
                const std::string::const_iterator begin = it;
                // 查找字符组结束位置
                while (it != input.end() && *it != ']') {
                    ++it;
                }
                // 检查是否找到结束括号
                if (it == input.end()) {
                    throw std::runtime_error("Unexpected end of pattern. Expected closing bracket ']'.");
                }
                // 创建字符组Token
                const std::string value = std::string(begin, it);
                tokens.emplace_back(tokenType, value);
                break;
            }
            // 处理分组
            case '(': {
                ++it; // 移动到下一个字符
                // 检查是否到达字符串末尾
                if (it == input.end()) {
                    throw std::runtime_error("Unexpected end of pattern after '('");
                }
                // 初始化用于处理分组的变量
                std::string::const_iterator last = it;
                int innerLevels = 0;
                std::vector<std::vector<Token>> subTokens;
                // 处理分组内的内容
                while (it != input.end() && (*it != ')' || innerLevels != 0)) {
                    if (*it == '(') {
                        innerLevels++;
                    } else if (*it == ')') {
                        innerLevels--;
                    } else if (*it == '|' && innerLevels == 0) {
                        // 处理选择分支
                        subTokens.push_back(*tokenize(std::string{last, it}));
                        last = it + 1;
                    }
                    ++it;
                }
                // 添加最后一个分支
                subTokens.push_back(*tokenize(std::string{last, it}));
                // 检查是否找到结束括号
                if (it == input.end()) {
                    throw std::runtime_error("Unexpected end of pattern. Expected closing parenthesis ')'.");
                }
                // 创建分组Token
                tokens.emplace_back(Token::COLLECTION, subTokens);
                break;
            }
            // 处理行开始标记
            case '^': {
                tokens.emplace_back(Token::LINE_START);
                break;
            }
            // 处理行结束标记
            case '$': {
                tokens.emplace_back(Token::LINE_END);
                break;
            }
            // 处理量词
            case '+': {
                tokens.back().quantifier = Token::ONE_OR_MORE;
                break;
            }
            // 处理量词
            case '?': {
                tokens.back().quantifier = Token::ZERO_OR_ONE;
                break;
            }
            // 处理量词
            case '*': {
                tokens.back().quantifier = Token::ZERO_OR_MORE;
            }
            // 处理通配符
            case '.': {
                tokens.emplace_back(Token::WILDCARD);
                break;
            }
            // 默认情况：处理字面字符
            default: {
                tokens.emplace_back(Token::LITERAL, std::string{*it});
                break;
            }
        }
    }

    // 返回包含Token的unique_ptr
    return std::make_unique<std::vector<Token> >(tokens);
}


/**
 * 将Token类型转换为对应的字符串表示
 * @param type Token的类型枚举值
 * @return 返回对应类型的字符串表示，如果类型未知则返回"UNKNOWN"
 */
const char* tokenTypeToString(const Token::Type type) {
    switch (type) {
        case Token::LITERAL: return "LITERAL";    // 字面量类型
        case Token::DIGIT: return "DIGIT";        // 数字类型
        case Token::ALPHANUM: return "ALPHANUM";  // 字母数字类型
        case Token::GROUP: return "GROUP";        // 分组类型
        case Token::NEG_GROUP: return "NEG_GROUP";// 否定分组类型
        case Token::LINE_START: return "LINE_START"; // 行开始类型
        case Token::LINE_END: return "LINE_END";    // 行结束类型
        case Token::WILDCARD: return "WILDCARD";   // 通配符类型
        case Token::COLLECTION: return "COLLECTION";// 字符集合类型
        default: return "UNKNOWN";                 // 未知类型
    }
}

/**
 * 将量词枚举转换为对应的字符串表示
 * @param q Token::Quantifier 类型的量词枚举值
 * @return 返回对应量词的字符串表示，如果量词未知则返回"UNKNOWN"
 */
const char* quantifierToString(const Token::Quantifier q) {
    // 使用switch语句处理不同的量词情况
    switch (q) {
        // 当量词为ONCE时，返回字符串"ONCE"
        case Token::ONCE: return "ONCE";
        // 当量词为ZERO_OR_ONE时，返回字符串"ZERO_OR_ONE"
        case Token::ZERO_OR_ONE: return "ZERO_OR_ONE";
        // 当量词为ONE_OR_MORE时，返回字符串"ONE_OR_MORE"
        case Token::ONE_OR_MORE: return "ONE_OR_MORE";
        // 当量词为ZERO_OR_MORE时，返回字符串"ZERO_OR_MORE"
        case Token::ZERO_OR_MORE: return "ZERO_OR_MORE";
        // 默认情况，返回字符串"UNKNOWN"
        default: return "UNKNOWN";
    }
}

std::ostream& operator<<(std::ostream& os, const Token& token) {
    os << tokenTypeToString(token.type)
       << " - " << quantifierToString(token.quantifier);
    if (!token.value.empty()) {
        os << " (" << token.value << ")";
    }
    return os;
}