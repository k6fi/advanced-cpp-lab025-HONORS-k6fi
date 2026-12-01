#include "project/HuffmanTrie.hpp"

#include <queue>
#include <stdexcept>

HuffmanNode::HuffmanNode(char ch, std::size_t freq)
    : character(ch), frequency(freq) {
}

HuffmanNode::HuffmanNode(
    std::size_t freq,
    std::shared_ptr<HuffmanNode> leftChild,
    std::shared_ptr<HuffmanNode> rightChild)
    : character('\0'),
      frequency(freq),
      left(std::move(leftChild)),
      right(std::move(rightChild)) {
}

bool HuffmanNode::isLeaf() const {
    return left == nullptr && right == nullptr;
}

std::shared_ptr<HuffmanNode> buildHuffmanTree(
    const std::unordered_map<char, std::size_t>& frequencies) {

         if (frequencies.empty()) {
        return nullptr;
    }

    // Compare nodes by frequency to create a min-priority queue
    auto compare = [](const std::shared_ptr<HuffmanNode>& a,
                      const std::shared_ptr<HuffmanNode>& b) {
        return a->frequency > b->frequency;
    };

    std::priority_queue<
        std::shared_ptr<HuffmanNode>,
        std::vector<std::shared_ptr<HuffmanNode>>,
        decltype(compare)> pq(compare);

    // Create a leaf node for each character.
    for (const auto& entry : frequencies) {
        pq.push(std::make_shared<HuffmanNode>(
            entry.first, entry.second));
    }

    // Combine the two least-frequent nodes
    while (pq.size() > 1) {
        auto left = pq.top();
        pq.pop();

        auto right = pq.top();
        pq.pop();

        auto parent = std::make_shared<HuffmanNode>(
            left->frequency + right->frequency,
            left,
            right);

        pq.push(parent);
    }

    return pq.top();
}


std::unordered_map<char, std::string> generateHuffmanCodes(
    const std::shared_ptr<HuffmanNode>& root) {

     std::unordered_map<char, std::string> codes;

    if (root == nullptr) {
        return codes;
    }

    // Recursively traverse the Huffman tree
     std::queue<std::pair<std::shared_ptr<HuffmanNode>,
                         std::string>> q;

    q.push({root, ""});

    while (!q.empty()) {
        auto node = q.front().first;
        std::string code = q.front().second;
        q.pop();

        if (node->isLeaf()) {
            if (code.empty()) {
                codes[node->character] = "0";
            }
            else {
                codes[node->character] = code;
            }
        }
        else {
            if (node->left != nullptr) {
                q.push({node->left, code + "0"});
            }

            if (node->right != nullptr) {
                q.push({node->right, code + "1"});
            }
        }
    }

    return codes;
}

std::string huffmanEncode(
    const std::string& text,
    const std::unordered_map<char, std::string>& codes) {

     std::string encoded;

    for (char c : text) {
        auto it = codes.find(c);

        if (it == codes.end()) {
            throw std::invalid_argument("Character has no Huffman code");
        }

        encoded += it->second;
    }

    return encoded;
}

std::string huffmanDecode(
    const std::string& encoded,
    const std::shared_ptr<HuffmanNode>& root) {

    std::string decoded;

    // An empty tree
    if (root == nullptr) {
        if (encoded.empty()) {
            return decoded;
        }

        throw std::invalid_argument("Invalid Huffman tree");
    }

    // A tree with only one character
    if (root->isLeaf()) {
        for (char bit : encoded) {
            if (bit != '0') {
                throw std::invalid_argument("Invalid Huffman bit");
            }

            decoded += root->character;
        }

        return decoded;
    }

    auto current = root;

    for (char bit : encoded) {
        if (bit == '0') {
            current = current->left;
        }
        else if (bit == '1') {
            current = current->right;
        }
        else {
            throw std::invalid_argument("Invalid Huffman bit");
        }

        if (current == nullptr) {
            throw std::invalid_argument("Invalid Huffman code");
        }

        if (current->isLeaf()) {
            decoded += current->character;
            current = root;
        }
    }

    // Incomplete code
    if (current != root) {
        throw std::invalid_argument("Incomplete Huffman code");
    }

    return decoded;
}


// --------------------------------------------------
// Trie
// --------------------------------------------------

Trie::Trie()
    : root(std::make_unique<TrieNode>()) {
}

void Trie::insert(const std::string& word) {

    TrieNode* current = root.get();

    for (char c : word) {
        if (current->children.find(c) ==
            current->children.end()) {

            current->children[c] =
                std::make_unique<TrieNode>();
        }

        current = current->children[c].get();
    }

    current->isWord = true;
}

bool Trie::contains(const std::string& word) const {

    const TrieNode* current = root.get();

    for (char c : word) {
        auto it = current->children.find(c);

        if (it == current->children.end()) {
            return false;
        }

        current = it->second.get();
    }

    return current->isWord;
}


bool Trie::startsWith(const std::string& prefix) const {

 
    const TrieNode* current = root.get();

    for (char c : prefix) {
        auto it = current->children.find(c);

        if (it == current->children.end()) {
            return false;
        }

        current = it->second.get();
    }

    return current->isWord || !current->children.empty();
}

std::vector<std::string> Trie::wordsWithPrefix(
    const std::string& prefix) const {

       std::vector<std::string> results;

    const TrieNode* current = root.get();

    for (char c : prefix) {
        auto it = current->children.find(c);

        if (it == current->children.end()) {
            return results;
        }

        current = it->second.get();
    }

    collectWords(current, prefix, results);

    return results;
}


void Trie::collectWords(
    const TrieNode* node,
    const std::string& current,
    std::vector<std::string>& results) const {

   if (node == nullptr) {
        return;
    }

    if (node->isWord) {
        results.push_back(current);
    }

    for (const auto& child : node->children) {
        collectWords(
            child.second.get(),
            current + child.first,
            results);
    }
}
