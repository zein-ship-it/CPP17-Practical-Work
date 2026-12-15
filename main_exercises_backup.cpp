
#include <iostream>
#include <limits>
#include <string>
#include <vector>
#include <stdexcept>
#include <fstream>
#include <iterator>
#include <algorithm>

// Exercise 2.1
bool isDigit(char symbol) {
    return symbol >= '0' && symbol <= '9';
}
// Exercise 2.2
int getMax(int a, int b) {
    if (a > b) {
        return a;
    }

    return b;
}
// Exercise 2.4
void changeValue(int& value) {
    value = 100;
    std::cout << "Inside function: " << value << '\n';
}
// Exercise 2.5
void printText(const std::string& text) {
    std::cout << text << '\n';
}
// Exercise 2.6
bool isStringDigits(const std::string& text) {
    if (text.empty()) {
        return false;
    }

    for (char symbol : text) {
        if (!isDigit(symbol)) {
            return false;
        }
    }

    return true;
}
// Exercise 3.6
void splitAndPrint(const std::string& text) {
    std::size_t start = 0;
    std::size_t position;
    int elementNumber = 1;

    while (true) {
        position = text.find('|', start);

        if (position == std::string::npos) {
            std::string element = text.substr(start);
            std::cout << "Element " << elementNumber
                      << ": " << element << '\n';
            break;
        }

        std::string element = text.substr(start, position - start);

        std::cout << "Element " << elementNumber
                  << ": " << element << '\n';

        start = position + 1;
        elementNumber++;
    }
}
// Exercise 4.3

int calculateSum(const std::vector<int>& numbers) {
    int sum = 0;

    for (int value : numbers) {
        sum += value;
    }

    return sum;
}

int countNegative(const std::vector<int>& numbers) {
    int count = 0;

    for (int value : numbers) {
        if (value < 0) {
            count++;
        }
    }

    return count;
}
// Exercise 4.5

std::vector<int> getPositiveNumbers(
    const std::vector<int>& numbers) {

    std::vector<int> result;

    for (int value : numbers) {
        if (value > 0) {
            result.push_back(value);
        }
    }

    return result;
}
// Exercise 4.6

std::vector<std::string> splitTokens(
    const std::string& data) {

    std::vector<std::string> result;

    if (data.empty()) {
        return result;
    }

    std::size_t start = 0;

    while (true) {
        std::size_t separator = data.find('|', start);

        if (separator == std::string::npos) {
            result.push_back(data.substr(start));
            break;
        }

        result.push_back(data.substr(start, separator - start));

        start = separator + 1;
    }

    return result;
}
// Exercise 5.1

void requireNonNegative(int value) {
    if (value < 0) {
        throw std::runtime_error(
            "Negative value is not allowed"
        );
    }
}
// Exercise 5.4

bool isValidNumber(const std::string& token) {
    if (token.empty()) {
        return false;
    }

    std::size_t start = 0;

    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }

    if (start == token.size()) {
        return false;
    }

    for (std::size_t i = start; i < token.size(); i++) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }

    return true;
}
// Exercise 5.5

int parseNumber(const std::string& token, std::size_t position) {
    if (!isValidNumber(token)) {
        throw std::invalid_argument(
            "Invalid number at position " + std::to_string(position)
        );
    }

    std::size_t processed = 0;

    try {
        int value = std::stoi(token, &processed, 10);

        if (processed != token.size()) {
            throw std::invalid_argument(
                "Not all characters were converted"
            );
        }

        return value;

    } catch (const std::invalid_argument&) {
        throw std::invalid_argument(
            "Invalid number at position " + std::to_string(position)
        );

    } catch (const std::out_of_range&) {
        throw std::out_of_range(
            "Number out of range at position " + std::to_string(position)
        );
    }
}
// Exercise 6.1

void checkInputFile(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open input file: " + filename
        );
    }

    std::cout << "File opened successfully: "
              << filename << '\n';
}
// Exercise 6.2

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
            "Error while reading file: " + filename
        );
    }

    return data;
}
// Exercise 6.3

std::string readTextFileWithIterators(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open input file: " + filename
        );
    }

    std::string data{
        std::istreambuf_iterator<char>(file),
        std::istreambuf_iterator<char>()
    };

    return data;
}
// Exercise 6.5

std::vector<int> readNumbers(const std::string& filename) {
    std::string data = readTextFile(filename);

    std::vector<std::string> tokens = splitTokens(data);
    std::vector<int> values;

    for (std::size_t i = 0; i < tokens.size(); ++i) {
        values.push_back(parseNumber(tokens[i], i + 1));
    }

    return values;
}
// Exercise 6.6

void writeResults(
    const std::string& filename,
    int leftSum,
    int rightSum
) {
    std::ofstream file(
        filename,
        std::ios::out | std::ios::trunc
    );

    if (!file.is_open()) {
        throw std::runtime_error(
            "Cannot open output file: " + filename
        );
    }

    file << "left_sum=" << leftSum << '\n';
    file << "right_sum=" << rightSum << '\n';

    file.close();

    if (!file) {
        throw std::runtime_error(
            "Error while writing or closing file: " + filename
        );
    }
}
// Exercise 7.1

struct Value {
    int value;
};
// Exercise 7.2

struct Node {
    int value;
    Node* left;
    Node* right;

    explicit Node(int number)
        : value(number),
          left(nullptr),
          right(nullptr) {}
};
// Exercise 7.6

void createNodeA(Node* root, int value) {
    root = new Node(value);
    std::cout << "Inside createNodeA: " << root->value << '\n';
    delete root;
}

void createNodeB(Node*& root, int value) {
    if (root != nullptr) {
        throw std::logic_error("Root must be nullptr");
    }

    root = new Node(value);
}
// Exercise 8.1

long long sumTo(int n) {
    if (n < 0 || n > 100) {
        throw std::runtime_error(
            "n must be in the range 0..100"
        );
    }

    if (n == 0) {
        return 0;
    }

    return static_cast<long long>(n) + sumTo(n - 1);
}
// Exercise 8.8 - Helper function

void destroyTree(Node* root) {
    if (root == nullptr) {
        return;
    }

    destroyTree(root->left);
    destroyTree(root->right);

    delete root;
}
// Exercise 8.4 - Tree Traversals

void printPreorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    std::cout << root->value << ' ';
    printPreorder(root->left);
    printPreorder(root->right);
}

void printInorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    printInorder(root->left);
    std::cout << root->value << ' ';
    printInorder(root->right);
}

void printPostorder(const Node* root) {
    if (root == nullptr) {
        return;
    }

    printPostorder(root->left);
    printPostorder(root->right);
    std::cout << root->value << ' ';
}
// Exercise 8.5

std::size_t countNodes(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + countNodes(root->left)
             + countNodes(root->right);
}
// Exercise 8.6

long long sumSubtree(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return root->value
         + sumSubtree(root->left)
         + sumSubtree(root->right);
}
// Exercise 8.7

std::size_t treeHeight(const Node* root) {
    if (root == nullptr) {
        return 0;
    }

    return 1 + std::max(
        treeHeight(root->left),
        treeHeight(root->right)
    );
}
// Exercise 9.2 - Recursive insertion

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
// Exercise 9.5 - Build tree from vector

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
// Exercise 9.7 - Search in BST

bool contains(const Node* root, int value) {
    if (root == nullptr) {
        return false;
    }

    if (value == root->value) {
        return true;
    }

    if (value < root->value) {
        return contains(root->left, value);
    }

    return contains(root->right, value);
}
// Exercise 9.8 - Collect inorder values

void collectInorder(const Node* root, std::vector<int>& values) {
    if (root == nullptr) {
        return;
    }

    collectInorder(root->left, values);
    values.push_back(root->value);
    collectInorder(root->right, values);
}
int main() {
// Exercise 6.1
try {
    checkInputFile("input.txt");
}
catch (const std::exception& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 6.2
try {
    std::string fileContent = readTextFile("input.txt");

    std::cout << "\nExercise 6.2\n";
    std::cout << "File content:\n";
    std::cout << fileContent;
    std::cout << "\nNumber of characters: "
              << fileContent.size() << '\n';
}
catch (const std::exception& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 6.3
try {
    std::string iteratorContent =
        readTextFileWithIterators("input.txt");

    std::cout << "\nExercise 6.3\n";
    std::cout << "File content:\n";
    std::cout << iteratorContent;
    std::cout << "\nNumber of characters: "
              << iteratorContent.size() << '\n';
}
catch (const std::exception& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 6.5
try {
    std::vector<int> numbers = readNumbers("input.txt");

    std::cout << "\nExercise 6.5\n";
    std::cout << "Numbers read from file:\n";

    for (int number : numbers) {
        std::cout << number << '\n';
    }
}
catch (const std::exception& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 6.6
try {
    writeResults("output.txt", 100, 200);

    std::cout << "\nExercise 6.6\n";
    std::cout << "Results written successfully.\n";
}
catch (const std::exception& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 7.1
Value item{};
item.value = 10;

std::cout << "\nExercise 7.1\n";
std::cout << "Value: " << item.value << '\n';
    // Exercise 1.1
    int a, b;

    std::cout << "Enter first number: ";
    std::cin >> a;

    std::cout << "Enter second number: ";
    std::cin >> b;

    std::cout << "First number: " << a << '\n';
    std::cout << "Second number: " << b << '\n';
    std::cout << "Sum: " << a + b << '\n';

    if (a > b) {
        std::cout << "First number is greater\n";
    }
    else if (a < b) {
        std::cout << "Second number is greater\n";
    }
    else {
        std::cout << "Numbers are equal\n";
    }
// Exercise 7.2

Node node{20};

std::cout << "\nExercise 7.2\n";
std::cout << "Value: " << node.value << '\n';
std::cout << "Left is nullptr: " << (node.left == nullptr) << '\n';
std::cout << "Right is nullptr: " << (node.right == nullptr) << '\n';
    // Exercise 1.2
    int number;

    std::cout << "\nEnter a number: ";
    std::cin >> number;

    if (number < 0) {
        std::cout << "Number is negative\n";
    }
    else if (number > 0) {
        std::cout << "Number is positive\n";
    }
    else {
        std::cout << "Number is zero\n";
    }

    // Exercise 1.3
    char symbol;

    std::cout << "\nEnter one character: ";
    std::cin >> symbol;

    if (symbol >= '0' && symbol <= '9') {
        std::cout << "Symbol is a digit\n";
    }
    else if (symbol == '+') {
        std::cout << "Symbol is plus\n";
    }
    else if (symbol == '-') {
        std::cout << "Symbol is minus\n";
    }
    else {
        std::cout << "Other symbol\n";
    }

    // Exercise 1.5
    int n;
    long long sum = 0;
    int negativeCount = 0;
    int zeroCount = 0;

    std::cout << "\nEnter number of elements: ";
    std::cin >> n;

    for (int i = 0; i < n; i++) {
        int value;

        std::cout << "Enter number " << i + 1 << ": ";
        std::cin >> value;

        sum += value;

        if (value < 0) {
            negativeCount++;
        }

        if (value == 0) {
            zeroCount++;
        }
    }

    std::cout << "Sum: " << sum << '\n';
    std::cout << "Negative numbers: " << negativeCount << '\n';
    std::cout << "Zeros: " << zeroCount << '\n';
    // Exercise 1.6
    int value;
    long long total = 0;

    std::cout << "\nEnter numbers (0 to stop):\n";

    while (true) {
        std::cin >> value;

        if (value == 0) {
            break;
        }

        total += value;
    }

    std::cout << "Total sum: " << total << '\n';
      // Exercise 1.8
    std::cout << "\nMinimum int: "
              << std::numeric_limits<int>::min() << '\n';

    std::cout << "Maximum int: "
              << std::numeric_limits<int>::max() << '\n';

    int x = 2000000000;
    int y = 2000000000;

    long long result = static_cast<long long>(x) + y;

    std::cout << "Sum using long long: " << result << '\n';
       std::cout << "\nExercise 2.1\n";

    std::cout << std::boolalpha;

    std::cout << "0: " << isDigit('0') << '\n';
    std::cout << "9: " << isDigit('9') << '\n';
    std::cout << "a: " << isDigit('a') << '\n';
    std::cout << "-: " << isDigit('-') << '\n';
    std::cout << "space: " << isDigit(' ') << '\n';
        std::cout << "\nExercise 2.2\n";

    std::cout << "Max of 10 and 5: "
              << getMax(10, 5) << '\n';

    std::cout << "Max of 3 and 8: "
              << getMax(3, 8) << '\n';

    std::cout << "Max of 7 and 7: "
              << getMax(7, 7) << '\n';
    
     std::cout << "\nExercise 2.3\n";

    int number23 = 10;

    std::cout << "Before function: " << number23 << '\n';

    changeValue(number23);

    std::cout << "After function: " << number23 << '\n';
        std::cout << "\nExercise 2.4\n";

    int number24 = 10;

    std::cout << "Before function: " << number24 << '\n';

    changeValue(number24);

    std::cout << "After function: " << number24 << '\n';         
        std::cout << "\nExercise 2.5\n";

    std::string message = "Hello, C++17!";

    printText(message);

    std::cout << "Original text: " << message << '\n';
       std::cout << "\nExercise 2.6\n";

    std::cout << "12345: " << isStringDigits("12345") << '\n';
    std::cout << "12a45: " << isStringDigits("12a45") << '\n';
    std::cout << "Empty: " << isStringDigits("") << '\n';
    std::cout << "123 45: " << isStringDigits("123 45") << '\n';
        // Exercise 3.1
    std::cout << "\nExercise 3.1\n";

    std::string text = "Hello";

    std::cout << "Text length: " << text.size() << '\n';

    if (text.empty()) {
        std::cout << "The string is empty\n";
    } else {
        for (std::size_t i = 0; i < text.size(); i++) {
            std::cout << "Index " << i
                      << ": " << text[i] << '\n';
        }
    }

    std::string emptyText = "";

    std::cout << "Empty text length: "
              << emptyText.size() << '\n';

    if (emptyText.empty()) {
        std::cout << "The string is empty\n";
    }
       // Exercise 3.2
    std::cout << "\nExercise 3.2\n";

    std::string test1 = "12|34";
    std::string test2 = "1234";
    std::string test3 = "|1234";
    std::string test4 = "1234|";
    std::string test5 = "";

    std::size_t position;

    position = test1.find('|');
    std::cout << "12|34: " << position << '\n';

    position = test2.find('|');
    if (position == std::string::npos) {
        std::cout << "1234: No separator found\n";
    }

    position = test3.find('|');
    std::cout << "|1234: " << position << '\n';

    position = test4.find('|');
    std::cout << "1234|: " << position << '\n';

    position = test5.find('|');
    if (position == std::string::npos) {
        std::cout << "Empty: No separator found\n";
    }
   // Exercise 3.3
std::cout << "\nExercise 3.3\n";

std::string data = "12|-7|+5";

std::size_t firstSeparator = data.find('|');

std::string firstElement = data.substr(0, firstSeparator);

std::size_t secondStart = firstSeparator + 1;
std::size_t secondSeparator = data.find('|', secondStart);

std::string secondElement = data.substr(
    secondStart,
    secondSeparator - secondStart
);

std::string thirdElement = data.substr(secondSeparator + 1);

std::cout << "First element: " << firstElement << '\n';
std::cout << "Second element: " << secondElement << '\n';
std::cout << "Third element: " << thirdElement << '\n';
 // Exercise 3.4
std::cout << "\nExercise 3.4\n";

std::string data34 = "Hello|World";

std::size_t separator = data34.find('|');

if (separator != std::string::npos) {
    std::string firstPart = data34.substr(0, separator);
    std::cout << "First part: " << firstPart << '\n';
} else {
    std::cout << "Separator not found\n";
}

std::string dataWithoutSeparator = "Hello";

separator = dataWithoutSeparator.find('|');

if (separator != std::string::npos) {
    std::cout << "Separator found\n";
} else {
    std::cout << "Separator not found\n";
}  
// Exercise 3.5
std::cout << "\nExercise 3.5\n";

std::string data35 = "10|20|30|40";

 position = data35.find('|');

while (position != std::string::npos) {
    std::cout << "Separator at index: " << position << '\n';

    position = data35.find('|', position + 1);
}
// Exercise 3.6
std::cout << "\nExercise 3.6\n";

splitAndPrint("10|20|30");
splitAndPrint("10");
splitAndPrint("|10");
splitAndPrint("10|");
splitAndPrint("10||20");
splitAndPrint("|");
splitAndPrint("");
// Exercise 3.7
std::cout << "\nExercise 3.7\n";

int elementNumber = 3;

std::string errorMessage =
    "Error in element " + std::to_string(elementNumber)
    + ": invalid number";

std::cout << errorMessage << '\n';
// Exercise 3.8
std::cout << "\nExercise 3.8\n";

std::string emptyData = "";
std::string oneSeparator = "|";
std::string trailingSeparator = "10|";

std::cout << "Empty text: " << emptyData.empty() << '\n';
std::cout << "Separator text: " << oneSeparator.empty() << '\n';
std::cout << "Trailing separator text: "
          << trailingSeparator.empty() << '\n';

std::cout << "\nSplitting '|':\n";
splitAndPrint(oneSeparator);

std::cout << "\nSplitting '10|':\n";
splitAndPrint(trailingSeparator);
// Exercise 4.1
std::cout << "\nExercise 4.1\n";

int count = 0;
std::vector<int> values;

std::cout << "Enter number of elements: ";
std::cin >> count;

for (int i = 0; i < count; i++) {
    int number = 0;

    std::cout << "Enter number " << i + 1 << ": ";
    std::cin >> number;

    values.push_back(number);
}

std::cout << "Vector size: " << values.size() << '\n';
// Exercise 4.2
std::cout << "\nExercise 4.2\n";

std::cout << "Index-based loop:\n";

for (std::size_t i = 0; i < values.size(); i++) {
    std::cout << "Index " << i << ": " << values[i] << '\n';
}

std::cout << "Range-based loop:\n";

for (int value : values) {
    std::cout << value << '\n';
}
// Exercise 4.3
std::cout << "\nExercise 4.3\n";

std::cout << "Sum: " << calculateSum(values) << '\n';

std::cout << "Negative numbers: "
          << countNegative(values) << '\n';

std::vector<int> emptyVector;

std::cout << "Empty vector sum: "
          << calculateSum(emptyVector) << '\n';

std::cout << "Empty vector negative count: "
          << countNegative(emptyVector) << '\n';
// Exercise 4.4
std::cout << "\nExercise 4.4\n";

std::vector<int> copyTest = {1, 2, 3};

for (int value : copyTest) {
    value = value * 10;
}

std::cout << "After value copy: ";

for (int value : copyTest) {
    std::cout << value << " ";
}

std::cout << '\n';

for (int& value : copyTest) {
    value = value * 10;
}

std::cout << "After reference: ";

for (int value : copyTest) {
    std::cout << value << " ";
}

std::cout << '\n';
 // Exercise 4.5
std::cout << "\nExercise 4.5\n";

std::vector<int> mixedNumbers = {5, -2, 0, 8, -3, 4};

std::vector<int> positiveNumbers =
    getPositiveNumbers(mixedNumbers);

std::cout << "Positive numbers: ";

for (int value : positiveNumbers) {
    std::cout << value << " ";
}

std::cout << '\n';

std::cout << "Original vector: ";

for (int value : mixedNumbers) {
    std::cout << value << " ";
}

std::cout << '\n';
// Exercise 4.6
std::cout << "\nExercise 4.6\n";

std::string inputData = "1||2|";

std::vector<std::string> tokens =
    splitTokens(inputData);

std::cout << "Number of elements: "
          << tokens.size() << '\n';

for (std::size_t i = 0; i < tokens.size(); i++) {
    std::cout << "Element " << i + 1
              << ": " << tokens[i] << '\n';
}

std::vector<std::string> emptyTokens =
    splitTokens("");

std::cout << "Empty input elements: "
          << emptyTokens.size() << '\n';
// Exercise 5.1
std::cout << "\nExercise 5.1\n";

try {
    requireNonNegative(5);
    std::cout << "Number 5 is valid\n";

    requireNonNegative(-3);
    std::cout << "Number -3 is valid\n";

} catch (const std::runtime_error& error) {
    std::cout << "Error: " << error.what() << '\n';
}
// Exercise 5.2
std::cout << "\nExercise 5.2\n";

std::string testTokens[] = {
    "123",
    "-42",
    "+17",
    "0012",
    "12abc",
    "abc",
    ""
};

for (const std::string& token : testTokens) {
    std::size_t processed = 0;

    try {
        int value = std::stoi(token, &processed);

        std::cout << "Text: \"" << token
                  << "\" -> Value: " << value
                  << ", Processed: " << processed << '\n';

    } catch (const std::exception& error) {
        std::cout << "Text: \"" << token
                  << "\" -> Error: " << error.what() << '\n';
    }
}
// Exercise 5.4
std::cout << "\nExercise 5.4\n";

std::string testNumbers[] = {
    "123",
    "-42",
    "+17",
    "",
    "+",
    "-",
    "12abc",
    "12.5",
    "0"
};

for (const std::string& number : testNumbers) {
    std::cout << "\"" << number << "\": "
              << (isValidNumber(number) ? "Valid" : "Invalid")
              << '\n';
}
// Exercise 5.5
std::cout << "\nExercise 5.5\n";

std::string parseTests[] = {
    "123",
    "-42",
    "12abc",
    "abc",
    "999999999999999999999999"
};

for (std::size_t i = 0; i < 5; i++) {
    try {
        int value = parseNumber(parseTests[i], i + 1);

        std::cout << "Text: \"" << parseTests[i]
                  << "\" -> Value: " << value << '\n';

    } catch (const std::exception& error) {
        std::cout << "Text: \"" << parseTests[i]
                  << "\" -> Error: " << error.what() << '\n';
    }
}
// Exercise 5.7
std::cout << "\nExercise 5.7\n";

std::cout << "Minimum int: "
          << std::numeric_limits<int>::min() << '\n';

std::cout << "Maximum int: "
          << std::numeric_limits<int>::max() << '\n';

std::string boundaryTests[] = {
    std::to_string(std::numeric_limits<int>::min()),
    std::to_string(std::numeric_limits<int>::max()),
    "-2147483649",
    "2147483648"
};

for (std::size_t i = 0; i < 4; i++) {
    try {
        int value = parseNumber(boundaryTests[i], i + 1);

        std::cout << boundaryTests[i]
                  << " -> " << value << '\n';

    } catch (const std::exception& error) {
        std::cout << boundaryTests[i]
                  << " -> Error: " << error.what() << '\n';
    }
}
// Exercise 7.4

Node localNode{30};
Node* nodePointer = &localNode;

std::cout << "\nExercise 7.4\n";
std::cout << "Value using pointer: " << nodePointer->value << '\n';
std::cout << "Value using (*pointer): " << (*nodePointer).value << '\n';
// Exercise 7.5

Node* dynamicNode = new Node(40);

std::cout << "\nExercise 7.5\n";
std::cout << "Dynamic value: " << dynamicNode->value << '\n';

delete dynamicNode;
dynamicNode = nullptr;

std::cout << "Pointer is nullptr: " << (dynamicNode == nullptr) << '\n';
// Exercise 7.6

std::cout << "\nExercise 7.6\n";

Node* rootA = nullptr;
createNodeA(rootA, 50);

std::cout << "Root A is nullptr: " << (rootA == nullptr) << '\n';

Node* rootB = nullptr;
createNodeB(rootB, 60);

std::cout << "Root B value: " << rootB->value << '\n';

delete rootB;
rootB = nullptr;
// Exercise 7.7

std::cout << "\nExercise 7.7\n";

Node* treeRoot = nullptr;

try {
    treeRoot = new Node(10);
    treeRoot->left = new Node(5);
    treeRoot->right = new Node(15);

    std::cout << "Root: " << treeRoot->value << '\n';
    std::cout << "Left: " << treeRoot->left->value << '\n';
    std::cout << "Right: " << treeRoot->right->value << '\n';
}
catch (const std::bad_alloc& error) {
    std::cout << "Memory allocation failed\n";
}

if (treeRoot != nullptr) {
    delete treeRoot->left;
    delete treeRoot->right;
    delete treeRoot;
    treeRoot = nullptr;
}
// Exercise 7.8

std::cout << "\nExercise 7.8\n";

Node nodeItem{70};

Node* pointer1 = &nodeItem;
const Node* pointer2 = &nodeItem;
Node* const pointer3 = &nodeItem;

pointer1->value = 71;
pointer2 = &nodeItem;
pointer3->value = 72;

std::cout << "Pointer 1 value: " << pointer1->value << '\n';
std::cout << "Pointer 2 value: " << pointer2->value << '\n';
std::cout << "Pointer 3 value: " << pointer3->value << '\n';
// Exercise 8.1

std::cout << "\nExercise 8.1\n";

std::cout << "Sum to 4: " << sumTo(4) << '\n';
std::cout << "Sum to 0: " << sumTo(0) << '\n';
std::cout << "Sum to 10: " << sumTo(10) << '\n';
// Exercise 8.2
// Recursive calls:
// sumTo(4) -> sumTo(3) -> sumTo(2) -> sumTo(1) -> sumTo(0)
//
// Returning results:
// sumTo(0) = 0
// sumTo(1) = 1
// sumTo(2) = 3
// sumTo(3) = 6
// sumTo(4) = 10
// Exercise 8.3
std::cout << "\nExercise 8.3\n";

Node* treeRoot8 = nullptr;

try {
    treeRoot8 = new Node(8);
    treeRoot8->left = new Node(3);
    treeRoot8->right = new Node(10);
    treeRoot8->left->left = new Node(1);
    treeRoot8->left->right = new Node(6);

    std::cout << "Root: " << treeRoot8->value << '\n';
    std::cout << "Left: " << treeRoot8->left->value << '\n';
    std::cout << "Right: " << treeRoot8->right->value << '\n';
    std::cout << "Left-left: " << treeRoot8->left->left->value << '\n';
    std::cout << "Left-right: " << treeRoot8->left->right->value << '\n';
}
catch (...) {
    destroyTree(treeRoot8);
    throw;
}

destroyTree(treeRoot8);
treeRoot8 = nullptr;

std::cout << "Tree destroyed: "
          << (treeRoot8 == nullptr ? "true" : "false") << '\n';
// Exercise 8.4
std::cout << "\nExercise 8.4\n";

Node* traversalRoot = nullptr;

try {
    traversalRoot = new Node(8);
    traversalRoot->left = new Node(3);
    traversalRoot->right = new Node(10);
    traversalRoot->left->left = new Node(1);
    traversalRoot->left->right = new Node(6);

    std::cout << "Preorder: ";
    printPreorder(traversalRoot);
    std::cout << '\n';

    std::cout << "Inorder: ";
    printInorder(traversalRoot);
    std::cout << '\n';

    std::cout << "Postorder: ";
    printPostorder(traversalRoot);
    std::cout << '\n';
}
catch (...) {
    destroyTree(traversalRoot);
    throw;
}

destroyTree(traversalRoot);
traversalRoot = nullptr;
// Exercise 8.5
std::cout << "\nExercise 8.5\n";

Node* countRoot = nullptr;

try {
    countRoot = new Node(8);
    countRoot->left = new Node(3);
    countRoot->right = new Node(10);
    countRoot->left->left = new Node(1);
    countRoot->left->right = new Node(6);

    std::cout << "Number of nodes: "
              << countNodes(countRoot) << '\n';

    std::cout << "Empty tree nodes: "
              << countNodes(nullptr) << '\n';
}
catch (...) {
    destroyTree(countRoot);
    throw;
}

destroyTree(countRoot);
countRoot = nullptr;
// Exercise 8.6
std::cout << "\nExercise 8.6\n";

Node* sumRoot = nullptr;

try {
    sumRoot = new Node(8);
    sumRoot->left = new Node(3);
    sumRoot->right = new Node(10);
    sumRoot->left->left = new Node(1);
    sumRoot->left->right = new Node(6);

    std::cout << "Total tree sum: "
              << sumSubtree(sumRoot) << '\n';

    std::cout << "Left subtree sum: "
              << sumSubtree(sumRoot->left) << '\n';

    std::cout << "Right subtree sum: "
              << sumSubtree(sumRoot->right) << '\n';
}
catch (...) {
    destroyTree(sumRoot);
    throw;
}

destroyTree(sumRoot);
sumRoot = nullptr;
// Exercise 8.7
std::cout << "\nExercise 8.7\n";

Node* heightRoot = nullptr;

try {
    heightRoot = new Node(8);
    heightRoot->left = new Node(3);
    heightRoot->right = new Node(10);
    heightRoot->left->left = new Node(1);
    heightRoot->left->right = new Node(6);

    std::cout << "Tree height: "
              << treeHeight(heightRoot) << '\n';

    std::cout << "Empty tree height: "
              << treeHeight(nullptr) << '\n';
}
catch (...) {
    destroyTree(heightRoot);
    throw;
}

destroyTree(heightRoot);
heightRoot = nullptr;
// Exercise 8.8
std::cout << "\nExercise 8.8\n";

Node* destroyRoot = new Node(8);
destroyRoot->left = new Node(3);
destroyRoot->right = new Node(10);
destroyRoot->left->left = new Node(1);
destroyRoot->left->right = new Node(6);

destroyTree(destroyRoot);
destroyRoot = nullptr;

std::cout << "Tree destroyed: "
          << (destroyRoot == nullptr ? "true" : "false") << '\n';
// Exercise 9.2 - Test insertion
std::cout << "\nExercise 9.2\n";

Node* insertRoot = nullptr;

try {
    insertNode(insertRoot, 8);
    insertNode(insertRoot, 3);
    insertNode(insertRoot, 10);
    insertNode(insertRoot, 1);
    insertNode(insertRoot, 6);
    insertNode(insertRoot, 14);
    insertNode(insertRoot, 4);
    insertNode(insertRoot, 7);
    insertNode(insertRoot, 13);

    std::cout << "Inorder: ";
    printInorder(insertRoot);
    std::cout << '\n';

    std::cout << "Root: " << insertRoot->value << '\n';
    std::cout << "Left child: " << insertRoot->left->value << '\n';
    std::cout << "Right child: " << insertRoot->right->value << '\n';
}
catch (...) {
    destroyTree(insertRoot);
    throw;
}

destroyTree(insertRoot);
insertRoot = nullptr;
// Exercise 9.5 - Test buildTree
std::cout << "\nExercise 9.5\n";

std::vector<int> values9 = {8, 3, 10, 1, 6, 14, 4, 7, 13};

Node* builtRoot9 = buildTree(values9);

std::cout << "Inorder: ";
printInorder(builtRoot9);
std::cout << '\n';

std::cout << "Number of nodes: "
          << countNodes(builtRoot9) << '\n';

destroyTree(builtRoot9);
builtRoot9 = nullptr;

// Test empty vector
std::vector<int> emptyValues9;

Node* emptyRoot9 = buildTree(emptyValues9);

std::cout << "Empty tree is nullptr: "
          << std::boolalpha
          << (emptyRoot9 == nullptr) << '\n';
// Exercise 9.7 - Test contains
std::cout << "\nExercise 9.7\n";

std::vector<int> searchValues9 = {8, 3, 10, 1, 6, 14, 4, 7, 13};

Node* searchRoot9 = buildTree(searchValues9);

std::cout << "Search 6: "
          << std::boolalpha << contains(searchRoot9, 6) << '\n';

std::cout << "Search 13: "
          << contains(searchRoot9, 13) << '\n';

std::cout << "Search 99: "
          << contains(searchRoot9, 99) << '\n';

std::cout << "Search in empty tree: "
          << contains(nullptr, 5) << '\n';

destroyTree(searchRoot9);
searchRoot9 = nullptr;
 // Exercise 9.8 - Test BST validation
std::cout << "\nExercise 9.8\n";

std::vector<int> validationValues9 = {8, 3, 10, 1, 6, 14, 4, 7, 13};

Node* validationRoot9 = buildTree(validationValues9);

std::vector<int> orderedValues9;

collectInorder(validationRoot9, orderedValues9);

std::cout << "Inorder values: ";

for (int value : orderedValues9) {
    std::cout << value << ' ';
}

std::cout << '\n';

std::cout << "Is sorted: "
          << std::boolalpha
          << std::is_sorted(orderedValues9.begin(), orderedValues9.end())
          << '\n';

destroyTree(validationRoot9);
validationRoot9 = nullptr;
return 0;
}
/*
Упражнение 2.7

1. isDigit(char symbol)
Входные данные: один символ.
Результат: true, если символ является цифрой, иначе false.
Изменение данных: исходный символ не изменяется.

2. printText(const std::string& text)
Входные данные: строка.
Результат: вывод строки на экран.
Изменение данных: исходная строка не изменяется.

3. isStringDigits(const std::string& text)
Входные данные: строка.
Результат: true, если строка не пустая и содержит только цифры.
Иначе возвращает false.
Изменение данных: исходная строка не изменяется.
*/