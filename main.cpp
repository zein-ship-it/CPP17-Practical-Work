#include <cstddef>
#include <exception>
#include <fstream>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

// Node structure
struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};

// Check whether a character is a digit
bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}

// Create an error message
std::runtime_error tokenError(
    std::size_t position,
    const std::string& reason
) {
    return std::runtime_error(
        "Error in element " + std::to_string(position)
        + ": " + reason
    );
}

// Convert one string element into an integer
int parseNumber(
    const std::string& token,
    std::size_t position
) {
    if (token.empty()) {
        throw tokenError(position, "empty element");
    }

    std::size_t start = 0;

    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        throw tokenError(position, "no digits after sign");
    }

    for (std::size_t i = start; i < token.size(); ++i) {
        if (!isDigit(token[i])) {
            throw tokenError(position, "invalid character");
        }
    }

    std::size_t processed = 0;

    try {
        int value = std::stoi(token, &processed, 10);

        if (processed != token.size()) {
            throw tokenError(position, "incomplete conversion");
        }

        return value;
    }
    catch (const std::out_of_range&) {
        throw tokenError(position, "number is out of int range");
    }
    catch (const std::invalid_argument&) {
        throw tokenError(position, "cannot convert to number");
    }
}
// Read text file
std::string readTextFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open input file: " + filename
        );
    }

    std::string data;
    char symbol = '\0';

    while (file.get(symbol)) {
        data.push_back(symbol);
    }

    if (file.bad() || !file.eof()) {
        throw std::runtime_error(
            "Error reading file: " + filename
        );
    }

    return data;
}
// Parse sequence of integers
std::vector<int> parseSequence(const std::string& data) {
    std::vector<int> values;

    // Empty file means empty sequence
    if (data.empty()) {
        return values;
    }

    std::size_t start = 0;
    std::size_t position = 1;

    while (true) {
        const std::size_t separator = data.find('|', start);

        const std::size_t length =
            separator == std::string::npos
                ? std::string::npos
                : separator - start;

        const std::string token = data.substr(start, length);

        values.push_back(parseNumber(token, position));

        if (separator == std::string::npos) {
            break;
        }

        start = separator + 1;
        ++position;
    }

    return values;
}
// Insert a value into the binary search tree
void insertNode(Node*& root, int value) {
    if (root == nullptr) {
        root = new Node(value);
        return;
    }

    if (value < root->value) {
        insertNode(root->left, value);
    } else {
        insertNode(root->right, value);
    }
}
// Destroy binary search tree
void destroyTree(Node* root) noexcept {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}
// Build binary search tree from vector
Node* buildTree(const std::vector<int>& values) {
    Node* root = nullptr;

    try {
        for (int value : values) {
            insertNode(root, value);
        }
    }
    catch (...) {
        destroyTree(root);
        throw;
    }

    return root;
}
// Safely add two long long values
long long checkedAdd(long long a, long long b) {
    constexpr long long minimum =
        std::numeric_limits<long long>::min();

    constexpr long long maximum =
        std::numeric_limits<long long>::max();

    if (b > 0 && a > maximum - b) {
        throw std::overflow_error("Sum is too large");
    }

    if (b < 0 && a < minimum - b) {
        throw std::overflow_error("Sum is too small");
    }

    return a + b;
}
// Calculate the sum of all nodes in a subtree
long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    const long long leftSum = sumSubtree(root->left);
    const long long rightSum = sumSubtree(root->right);

    return checkedAdd(
        checkedAdd(static_cast<long long>(root->value), leftSum),
        rightSum
    );
}

// Write results to output file
void writeResults(
    const std::string& filename,
    long long leftSum,
    long long rightSum
) {
    std::ofstream file(filename, std::ios::binary | std::ios::trunc);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open output file: " + filename
        );
    }

    file << "left_sum=" << leftSum << '\n';
    file << "right_sum=" << rightSum;

    if (!file) {
        throw std::runtime_error("Error writing output file");
    }

    file.close();

    if (!file) {
        throw std::runtime_error("Error closing output file");
    }
}

// Main function
int main(int argc, char* argv[]) {
    Node* root = nullptr;

    try {
        if (argc != 3) {
            throw std::runtime_error(
                "Usage: program input.txt output.txt"
            );
        }

        const std::string inputFilename = argv[1];
        const std::string outputFilename = argv[2];

        if (inputFilename == outputFilename) {
            throw std::runtime_error(
                "Input and output files must be different"
            );
        }

        const std::string data = readTextFile(inputFilename);

        const std::vector<int> values = parseSequence(data);

        root = buildTree(values);

        long long leftSum = 0;
        long long rightSum = 0;

        if (root != nullptr) {
            leftSum = sumSubtree(root->left);
            rightSum = sumSubtree(root->right);
        }

        writeResults(outputFilename, leftSum, rightSum);

        destroyTree(root);
        root = nullptr;

        std::cout << "Program completed successfully.\n";
        std::cout << "Left sum: " << leftSum << '\n';
        std::cout << "Right sum: " << rightSum << '\n';
    }
    catch (const std::exception& error) {
        destroyTree(root);
        root = nullptr;

        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    catch (...) {
        destroyTree(root);
        root = nullptr;

        std::cerr << "Unknown error occurred.\n";
        return 1;
    }

    return 0;
}