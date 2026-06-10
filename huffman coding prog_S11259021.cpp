#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <string>
#include <bitset>
#include <tuple>
#include <algorithm>

// Existing Node and compare structures

struct Node {
    unsigned char pixel;
    unsigned frequency;
    Node *left, *right;

    Node(unsigned char pixel, unsigned frequency) {
        this->pixel = pixel;
        this->frequency = frequency;
        left = right = nullptr;
    }
};

struct compare {
    bool operator()(Node* l, Node* r) {
        return (l->frequency > r->frequency);
    }
};

long getFileSize(const std::string& filename) {
    std::ifstream file(filename, std::ifstream::ate | std::ifstream::binary);
    return file.tellg();
}

// Function to read image dimensions from a PGM file
std::tuple<int, int, int> readImageDimensions(const std::string &filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        exit(1);
    }
    std::string line;
    std::getline(file, line); // Skip the first line (P2)
    std::getline(file, line); // Skip the comment line
    int width, height, maxval;
    file >> width >> height >> maxval;
    file.close();
    return {width, height, maxval};
}

// Function to read PGM image and count pixel frequencies
std::unordered_map<unsigned char, int> readAndCountFrequencies(const std::string &filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        exit(1);
    }

    std::string line;
    std::getline(file, line); // Skip the first line (P2)
    if (line.substr(0, 2) != "P2") {
        std::cerr << "Unsupported file format. Only P2 PGM files are supported." << std::endl;
        exit(1);
    }
    std::getline(file, line); // Skip the comment line
    int width, height, maxval;
    file >> width >> height >> maxval;
    if (file.fail()) {
        std::cerr << "Error reading image dimensions or maxval." << std::endl;
        exit(1);
    }

    std::unordered_map<unsigned char, int> freq;
    int pixel;
    for (int i = 0; i < height * width; ++i) {
        file >> pixel;
        if (file.fail()) {
            std::cerr << "Error reading pixel data." << std::endl;
            exit(1);
        }
        freq[static_cast<unsigned char>(pixel)]++;
    }

    file.close();
    return freq;
}

// Function to print pixel frequencies (image histogram)
void printHistogram(const std::unordered_map<unsigned char, int>& freq) {
    std::cout << "\nPixel Frequencies (Histogram):\n";
    for (const auto& pair : freq) {
        std::cout << "Pixel " << static_cast<int>(pair.first) << ": " << pair.second << " times\n";
    }
}

// Function to print the table of pixel values and their bit encoding
void printEncodingTable(const std::unordered_map<unsigned char, std::string>& huffmanCode) {
    std::cout << "\nPixel Values and Their Bit Encoding:\n";
    // Convert to vector for sorting
    std::vector<std::pair<unsigned char, std::string>> sortedCodes(huffmanCode.begin(), huffmanCode.end());
    std::sort(sortedCodes.begin(), sortedCodes.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
    });
    for (const auto& pair : sortedCodes) {
        std::cout << "Pixel " << static_cast<int>(pair.first) << ": " << pair.second << "\n";
    }
}

// Functions to build Huffman Tree and generate Huffman Codes

Node* buildHuffmanTree(std::unordered_map<unsigned char, int> &freq) {
    std::priority_queue<Node*, std::vector<Node*>, compare> minHeap;

    for (auto pair : freq) {
        minHeap.push(new Node(pair.first, pair.second));
    }

    while (minHeap.size() != 1) {
        Node *left = minHeap.top(); minHeap.pop();
        Node *right = minHeap.top(); minHeap.pop();

        Node *top = new Node('$', left->frequency + right->frequency);
        top->left = left;
        top->right = right;

        minHeap.push(top);
    }

    return minHeap.top();
}

void generateHuffmanCodes(Node* root, std::string str, 
                          std::unordered_map<unsigned char, std::string> &huffmanCode) {
    if (!root) {
        return;
    }

    if (root->pixel != '$') {
        huffmanCode[root->pixel] = str;
    }

    generateHuffmanCodes(root->left, str + "0", huffmanCode);
    generateHuffmanCodes(root->right, str + "1", huffmanCode);
}

// Function to encode the image
std::string encodeImage(const std::string &filename, std::unordered_map<unsigned char, std::string> &huffmanCode) {
    std::ifstream file(filename, std::ios::binary);
    std::string line;
    std::getline(file, line); // Skip the first line (P2)
    std::getline(file, line); // Skip the comment line
    int width, height, maxval;
    file >> width >> height >> maxval;

    std::string encodedImage;
    for (int i = 0; i < height * width; ++i) {
        int pixel;
        file >> pixel;
        encodedImage += huffmanCode[static_cast<unsigned char>(pixel)];
    }

    file.close();
    return encodedImage;
}


// Function to save encoded image and Huffman tree
void saveCompressedFile(const std::string &encodedImage, const std::unordered_map<unsigned char, std::string> &huffmanCode, const std::string &outputFilename) {
    std::ofstream outFile(outputFilename, std::ios::binary);

    // Save Huffman codes (for decompression)
    for (const auto &pair : huffmanCode) {
        outFile << (int)pair.first << ":" << pair.second << "\n";
    }
    outFile << "END\n";

    // Save encoded image
    outFile << encodedImage;

    outFile.close();
}

// Function to decode the image
std::string decodeImage(const std::string &encodedImage, Node* root) {
    std::string decodedImage;
    Node* current = root;
    for (char bit : encodedImage) {
        if (bit == '0') {
            current = current->left;
        } else {
            current = current->right;
        }

        if (!current->left && !current->right) {
            decodedImage += current->pixel;
            current = root;
        }
    }

    return decodedImage;
}

// Function to load compressed file and rebuild Huffman tree
Node* loadCompressedFile(std::string &encodedImage, const std::string &inputFilename) {
    std::ifstream inFile(inputFilename, std::ios::binary);

    std::unordered_map<std::string, char> reverseHuffmanCode;
    std::string line;
    while (std::getline(inFile, line) && line != "END") {
        std::size_t colonPos = line.find(':');
        if (colonPos == std::string::npos) {
            continue; // Handle error or invalid format
        }

        int pixel = std::stoi(line.substr(0, colonPos));
        std::string code = line.substr(colonPos + 1);
        reverseHuffmanCode[code] = static_cast<unsigned char>(pixel);
    }

    // Reconstruct Huffman tree
    Node* root = new Node('$', 0);
    for (const auto &pair : reverseHuffmanCode) {
        Node* current = root;
        for (char bit : pair.first) {
            if (bit == '0') {
                if (!current->left) {
                    current->left = new Node('$', 0);
                }
                current = current->left;
            } else {
                if (!current->right) {
                    current->right = new Node('$', 0);
                }
                current = current->right;
            }
        }
        current->pixel = pair.second;
    }

    // Read encoded image
    std::getline(inFile, encodedImage, '\0');

    inFile.close();
    return root;
}


// Function to read and write the decoded image in PGM format
void saveDecodedImage(const std::string &decodedImage, const std::string &outputFilename, int width, int height, int maxval) {
    std::ofstream outFile(outputFilename, std::ios::binary);

    // Write PGM header
    outFile << "P2\n";
    outFile << "# Created by Huffman Coding\n";
    outFile << width << " " << height << "\n";
    outFile << maxval << "\n";

    // Write pixel data
    for (char pixel : decodedImage) {
        outFile << (int)pixel << " ";
    }

    outFile.close();
}

void deleteTree(Node* node) {
    if (node == nullptr) return;
    deleteTree(node->left);
    deleteTree(node->right);
    delete node;
}

// Main Function
int main() {
    // Hard-coded file names
    std::string inputPgmFile = "test.pgm"; // Input PGM file for encoding
    std::string outputHcFile = "test.hc";  // Output HC file for encoded data
    std::string inputHcFile = "test.hc";   // Input HC file for decoding
    std::string outputPgmFile = "tested.pgm"; // Output PGM file for decoded image

    int choice;
    std::cout << "Select an option:\n";
    std::cout << "1. Encode a PGM file\n";
    std::cout << "2. Decode a HC file\n";
    std::cout << "Enter choice (1 or 2): ";
    std::cin >> choice;

        if (choice == 1) {
        // Encoding
        std::unordered_map<unsigned char, int> freq = readAndCountFrequencies(inputPgmFile);
        Node* root = buildHuffmanTree(freq);
        std::unordered_map<unsigned char, std::string> huffmanCode;
        generateHuffmanCodes(root, "", huffmanCode);

        printHistogram(freq);
        printEncodingTable(huffmanCode);

        std::string encodedImage = encodeImage(inputPgmFile, huffmanCode);
        saveCompressedFile(encodedImage, huffmanCode, outputHcFile);

        // Original and compressed image sizes
        std::cout << "\nOriginal Image Size: " << getFileSize(inputPgmFile) << " bytes\n";
        std::cout << "Compressed Image Size: " << getFileSize(outputHcFile) << " bytes\n";

        std::cout << "Encoding complete. File saved as " << outputHcFile << std::endl;
    } else if (choice == 2) {
        // Decoding
        std::string encodedImage;
        Node* root = loadCompressedFile(encodedImage, inputHcFile);

        std::string decodedImage = decodeImage(encodedImage, root);

        // Read image dimensions from the original PGM file for reconstruction
        auto [width, height, maxval] = readImageDimensions(inputPgmFile);
        saveDecodedImage(decodedImage, outputPgmFile, width, height, maxval);

        std::cout << "\nDecoded Image: " << outputPgmFile << std::endl;
    } else {
        std::cout << "Invalid option selected." << std::endl;
    }
	
    // Clean up dynamic memory (if necessary)
    // ...

    return 0;
}