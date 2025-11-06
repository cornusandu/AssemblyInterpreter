#include <regex>
#include <unordered_map>
#include <string>
#include <functional>
#include <cstdint>
#include <cctype>
#include <cstdlib>
#include <cmath>
#include <stdexcept>
#include <vector>
#include <iostream>

const std::unordered_map<std::string, std::function<double(uint32_t, uint32_t)>> ARITHMETIC_OPERATORS = {
    {"add", [](uint32_t a, uint32_t b) {return a + b;}},
    {"sub", [](uint32_t a, uint32_t b) {return a - b;}},
    {"mul", [](uint32_t a, uint32_t b) {return a * b;}},
    {"div", [](uint32_t a, uint32_t b) {return a / b;}},
    {"mod", [](uint32_t a, uint32_t b) {return a % b;}},
};

const std::unordered_map<std::string, std::function<bool(uint32_t, uint32_t)>> COMPARITIVE_OPERATORS = {
    {"je", [](uint32_t a, uint32_t b) {return a == b;}},
    {"jne", [](uint32_t a, uint32_t b) {return a != b;}},
    {"jg", [](uint32_t a, uint32_t b) {return a > b;}},
    {"jge", [](uint32_t a, uint32_t b) {return a >= b;}},
    {"jl", [](uint32_t a, uint32_t b) {return a < b;}},
    {"jle", [](uint32_t a, uint32_t b) {return a <= b;}},
};

const std::unordered_map<std::string, int8_t> UNARY_OPERATORS = {
    {"inc", 1},
    {"dec", -1}
};


// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
bool isNumber(const std::string& num) {
    std::string s = num;
    int dotCount = 0;

    if (s.empty()) return false;

    for (char c : s) {
        if (c == '.') {
            dotCount++;
            if (dotCount > 1) return false;
        } else if (!std::isdigit(static_cast<unsigned char>(c))) {
            return false;
        }
    }

    return true;
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
bool isLabel(const std::string& label) {
    size_t start = label.find_first_not_of(" \t\n\r");
    size_t end = label.find_last_not_of(" \t\n\r");

    if (start == std::string::npos) return false;
    std::string trimmed = label.substr(start, end - start + 1);

    if (trimmed.empty()) return false;

    return std::isalpha(static_cast<unsigned char>(trimmed.front())) &&
           trimmed.back() == ':';
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
void error(const std::string& kind, const std::string& message,
           const std::vector<std::string>& lines, size_t pointer) {
    std::cerr << "\n\033[91m" << kind << " error\033[0m on line "
              << (pointer + 1) << ":\n"
              << " \033[36m>>>\033[0m " << lines[pointer] << "\n"
              << message << std::endl;
    std::exit(1);
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
std::unordered_map<std::string, int> find_labels(const std::vector<std::string>& lines, size_t& pointer) {
    std::unordered_map<std::string, int> res;
    std::regex splitter(R"( +|, +)");

    for (size_t p = 0; p < lines.size(); ++p) {
        std::string line = lines[p];
        std::string beforeSemicolon = line.substr(0, line.find(';'));
        
        // Trim spaces
        size_t start = beforeSemicolon.find_first_not_of(" \t");
        if (start == std::string::npos) continue;
        std::string stripped = beforeSemicolon.substr(start);
        if (stripped.empty()) continue;

        // Split by spaces or commas
        std::sregex_token_iterator it(stripped.begin(), stripped.end(), splitter, -1);
        std::sregex_token_iterator end;
        std::vector<std::string> tokens;
        for (; it != end; ++it) {
            if (!it->str().empty()) tokens.push_back(it->str());
        }

        if (tokens.empty()) continue;

        if (tokens.size() == 1 && isLabel(tokens[0])) {
            std::string lbl = tokens[0];
            lbl.erase(lbl.find_last_of(':'));  // remove colon
            res[lbl] = static_cast<int>(p);
        } else if (tokens.size() >= 1 && isLabel(tokens[0])) {
            pointer = p;
            error("Syntax", "Invalid label syntax!", lines, pointer);
        }
    }

    return res;
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
double get_value(const std::string& source,
                 const std::unordered_map<std::string, double>& registry,
                 const std::vector<std::string>& lines, size_t pointer) {
    auto it = registry.find(source);
    if (it != registry.end()) {
        return it->second;
    }
    error("Registry", "Variable '\033[92m" + source + "\033[0m' does not exist in the registry.", lines, pointer);
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
int get_label(const std::string& lbl,
              const std::unordered_map<std::string, int>& labels,
              const std::vector<std::string>& lines, size_t pointer) {
    auto it = labels.find(lbl);
    if (it != labels.end()) {
        return it->second;
    }
    error("Label", "Label '\033[92m" + lbl + "\033[0m' is not defined in the program!", lines, pointer);
}

// AI GENERATED FUNCTION, please don't refrain from suggesting fixes
std::vector<std::string> regex_split(const std::string& input, const std::string& pattern) {
    std::regex re(pattern);
    std::sregex_token_iterator first{input.begin(), input.end(), re, -1};
    std::sregex_token_iterator last;
    std::vector<std::string> tokens;

    for (; first != last; ++first) {
        if (!first->str().empty())
            tokens.push_back(first->str());
    }
    return tokens;
}


std::unordered_map<std::string, double> interpret(std::vector<std::string> lines) {
    std::unordered_map<std::string, double> registry;
    std::unordered_map<std::string, int> labels;

    goto l1_continue;  // I'm sorry for whoever reads this

    function_end:
        return registry;

    l1_continue:
    
    uint64_t pointer = 0;
    labels = find_labels(lines, pointer);
    uint32_t comparison[2] = {0, 0};

    std::vector<uint64_t> stack;

    while (true) {
        if (pointer == lines.size()) goto function_end;

        std::string line = lines[pointer];
        line = line.substr(0, line.find(';'));
        size_t start = line.find_first_not_of(" \t\n\r");
        size_t end = line.find_last_not_of(" \t\n\r");
        if (start != std::string::npos)
            line = line.substr(start, end - start + 1);
        else {
            pointer++;
            continue;
        }

        std::vector<std::string> query = regex_split(line, " +|, +");
        
        if (query[0] == "mov") {
            long dest, other;
            dest = stoul(query[1]);
            other = stoul(query[2]);
        }

    }

}



