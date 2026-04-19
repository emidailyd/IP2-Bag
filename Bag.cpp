#include "Bag.h"
#include <sstream>
#include <vector>

namespace Ip2 {
class Bag::Impl {
    private:
        friend class Bag;
        
        struct Node {
            int value;
            int count;
            Node* left;
            Node* right;

            Node(int v) : value(v), count(1), left(nullptr), right(nullptr) {}
        };

        Node* root;
        int totalSize;
        int uniqueSize;

    public:
        Impl() : root(nullptr), totalSize(0), uniqueSize(0) {}

        ~Impl() {
            clear(root);
        }

        void clear(Node*& node) {
            if (node != nullptr) {
                clear(node->left);
                clear(node->right);
                delete node;
                node = nullptr;
            }
        }

        Node* copyTree(Node* node) {
            if (node == nullptr) {
                return nullptr;
            }

            Node* newNode = new Node(node->value);
            newNode->count = node->count;
            newNode->left = copyTree(node->left);
            newNode->right = copyTree(node->right);

            return newNode;
        }

        void insert(Node*& node, int value) {
            if (node == nullptr) {
                node = new Node(value);
                totalSize++;
                uniqueSize++;
            } else if (value == node->value) {
                node->count++;
                totalSize++;
            } else if (value < node->value) {
                insert(node->left, value);
            } else {
                insert(node->right, value);
            }
        }

        Node* find(Node* node, int value) const {
            if (node == nullptr) {
                return nullptr;
            }

            if (value == node->value) {
                return node;
            } else if (value < node->value) {
                return find(node->left, value);
            } else {
                return find(node->right, value);
            }
        }

        Node* findMin(Node* node) const {
            while (node != nullptr && node->left != nullptr) {
                node = node->left;
            }
            return node;
        }

        Node* findMax(Node* node) const {
            while (node != nullptr && node->right != nullptr) {
                node = node->right;
            }
            return node;
        }

        bool removeValue(Node*& node, int value, int occurrences) {
            if (node == nullptr) {
                return false;
            }
            
            if (value < node->value) {
                return removeValue(node->left, value, occurrences);
            } else if (value > node->value) {
                return removeValue(node->right, value, occurrences);
            } else {
                if (occurrences >= node->count) {
                    int removed = node->count;
                    totalSize -= removed;
                    uniqueSize--;
                    
                    deleteNode(node);
                } else {
                    node->count -= occurrences;
                    totalSize -= occurrences;
                }
                return true;
            }
        }

        void deleteNode(Node*& node) {
            if (node == nullptr) return;
            
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                node = nullptr;
            } else if (node->left == nullptr) {
                Node* temp = node;
                node = node->right;
                delete temp;
            } else if (node->right == nullptr) {
                Node* temp = node;
                node = node->left;
                delete temp;
            } else {
                Node* successor = findMin(node->right);
                
                node->value = successor->value;
                node->count = successor->count;
                
                removeValue(node->right, successor->value, successor->count);
            }
        }
        
        void inorderString(Node* node, std::ostringstream& oss, bool& first) const {
            if (node != nullptr) {
                inorderString(node->left, oss, first);
                
                if (!first) {
                    oss << ", ";
                }
                oss << node->value << ":" << node->count;
                first = false;
                
                inorderString(node->right, oss, first);
            }
        }

        bool equalByContent(Node* node, const Impl* other) const {
            if (node == nullptr) {
                return true;
            }

            Node* inOther = other->find(other->root, node->value);
            if (inOther == nullptr || inOther->count != node->count) {
                return false;
            }

            return equalByContent(node->left, other) &&
                   equalByContent(node->right, other);
        }

        void collectInorder(Node* node, std::vector<std::pair<int, int>>& elements) const {
            if (node != nullptr) {
                collectInorder(node->left, elements);
                elements.push_back({node->value, node->count});
                collectInorder(node->right, elements);
            }
        }

        bool lexicographicLess(Node* node1, Node* node2, const Impl* other) const {
            std::vector<std::pair<int, int>> elements1, elements2;
            collectInorder(node1, elements1);
            other->collectInorder(node2, elements2);
            return elements1 < elements2;
        }
};

Bag::Bag() : pimpl(new Impl()) {}

Bag::Bag(const Bag& other) : pimpl(new Impl()) {
    pimpl->root = pimpl->copyTree(other.pimpl->root);
    pimpl->totalSize = other.pimpl->totalSize;
    pimpl->uniqueSize = other.pimpl->uniqueSize;
}

Bag& Bag::operator=(const Bag& other) {
    if (this != &other) {
        pimpl->clear(pimpl->root);
        pimpl->root = pimpl->copyTree(other.pimpl->root);
        pimpl->totalSize = other.pimpl->totalSize;
        pimpl->uniqueSize = other.pimpl->uniqueSize;
    }
    return *this;
}

Bag::~Bag() {
    delete pimpl;
}

void Bag::add(int value) {
    pimpl->insert(pimpl->root, value);
}

int Bag::count(int value) const {
    Impl::Node* node = pimpl->find(pimpl->root, value);
    return node != nullptr ? node->count : 0;
}

void Bag::update(int oldValue, int newValue) {
    Impl::Node* node = pimpl->find(pimpl->root, oldValue);
    if (node == nullptr) {
        throw std::invalid_argument("Value not found in Bag");
    }
    
    if (oldValue == newValue) {
        return;
    }
    
    int occurrences = node->count;
    remove(oldValue, occurrences);
    
    for (int i = 0; i < occurrences; i++) {
        add(newValue);
    }
}

void Bag::remove(int value, int occurrences) {
    if (occurrences <= 0) {
        throw std::invalid_argument("Occurrences must be positive");
    }
    
    if (!pimpl->removeValue(pimpl->root, value, occurrences)) {
        throw std::invalid_argument("Value not found in Bag");
    }
}

void Bag::clear() {
    pimpl->clear(pimpl->root);
    pimpl->totalSize = 0;
    pimpl->uniqueSize = 0;
}

Bag& Bag::operator+=(int value) {
    add(value);
    return *this;
}

Bag& Bag::operator-=(int value) {
    remove(value, 1);
    return *this;
}

Bag& Bag::operator*=(const std::pair<int, int>& pair) {
    update(pair.first, pair.second);
    return *this;
}

int Bag::operator[](int value) const {
    return count(value);
}

bool Bag::operator==(const Bag& other) const {
    if (pimpl->totalSize != other.pimpl->totalSize ||
        pimpl->uniqueSize != other.pimpl->uniqueSize) {
        return false;
    }

    return pimpl->equalByContent(pimpl->root, other.pimpl);
}

bool Bag::operator!=(const Bag& other) const {
    return !(*this == other);
}

bool Bag::operator<(const Bag& other) const {
    if (pimpl->totalSize != other.pimpl->totalSize) {
        return pimpl->totalSize < other.pimpl->totalSize;
    }

    return pimpl->lexicographicLess(pimpl->root, other.pimpl->root, other.pimpl);
}

bool Bag::operator<=(const Bag& other) const {
    return (*this < other) || (*this == other);
}

bool Bag::operator>(const Bag& other) const {
    return other < *this;
}

bool Bag::operator>=(const Bag& other) const {
    return (*this > other) || (*this == other);
}

bool Bag::operator!() const {
    return empty();
}

std::string Bag::toString() const {
    std::ostringstream oss;
    oss << "Bag{";
    
    bool first = true;
    pimpl->inorderString(pimpl->root, oss, first);
    
    oss << "} [total=" << pimpl->totalSize 
        << ", unique=" << pimpl->uniqueSize << "]";
    
    return oss.str();
}

int Bag::size() const {
    return pimpl->totalSize;
}

int Bag::uniqueCount() const {
    return pimpl->uniqueSize;
}

bool Bag::empty() const {
    return pimpl->totalSize == 0;
}

int Bag::min() const {
    if (pimpl->root == nullptr) {
        throw std::runtime_error("Bag is empty");
    }
    
    return pimpl->findMax(pimpl->root)->value;
}

int Bag::max() const {
    if (pimpl->root == nullptr) {
        throw std::runtime_error("Bag is empty");
    }
    
    return pimpl->findMax(pimpl->root)->value;
}

}