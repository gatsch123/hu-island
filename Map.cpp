#include "Map.h"
static int rebalanceCounter = 0;
Map::Map()
{
    this->root = nullptr;
}
Map::~Map()
{
    // TODO: Free any dynamically allocated memory if necessary
    std::queue<MapNode *> nodes;
    if (root)
        nodes.push(root);

    while (!nodes.empty())
    {
        MapNode *current = nodes.front();
        nodes.pop();

        if (current->left)
            nodes.push(current->left);
        if (current->right)
            nodes.push(current->right);

        if (current->isle) {
            delete current->isle;
            current->isle = nullptr;
        }

        delete current;
    }
}

void Map::initializeMap(std::vector<Isle *> isles)
{
    // TODO: Insert innitial isles to the tree
    // Then populate with Goldium and Einstainium items
    for (Isle *isle : isles)
    {
        insert(isle);
    }
    populateWithItems();
}

MapNode *Map::rotateRight(MapNode *current)
{
    // TODO: Perform right rotation according to AVL
    // return necessary new root
    // Use std::cerr << "[Right Rotation] " << "Called on invalid node!" << std::endl;
    if (!current || !current->left)
    {
        std::cerr << "[Right Rotation] " << "Called on invalid node!" << std::endl;
        return current;
    }

    if (rebalanceCounter % 3 == 0)
        dropItemBFS();

    MapNode *newRoot = current->left;
    current->left = newRoot->right;
    newRoot->right = current;

    current->height = std::max(height(current->left), height(current->right)) + 1;
    newRoot->height = std::max(height(newRoot->left), height(newRoot->right)) + 1;

    return newRoot;
}

MapNode *Map::rotateLeft(MapNode *current)
{
    // TODO: Perform left rotation according to AVL
    // return necessary new root
    // Use std::cerr << "[Left Rotation] " << "Called on invalid node!" << std::endl;
    if (!current || !current->right)
    {
        std::cerr << "[Left Rotation] " << "Called on invalid node!" << std::endl;
        return current;
    }

    if (rebalanceCounter % 3 == 0)
        dropItemBFS();

    MapNode *newRoot = current->right;
    current->right = newRoot->left;
    newRoot->left = current;

    current->height = std::max(height(current->left), height(current->right)) + 1;
    newRoot->height = std::max(height(newRoot->left), height(newRoot->right)) + 1;

    return newRoot;
}

int Map::calculateMinMapDepthAccess(int playerDepth, int totalShaperTreeHeight, int totalMapDepth)
{
    return (int)totalMapDepth * ((double)playerDepth / totalShaperTreeHeight);
}

int Map::height(MapNode *node)
{
    // TODO: Return height of the node
    if (node) {
        return node->height;
    }
    else {
        return 0;
    }

}

MapNode *Map::insert(MapNode *node, Isle *isle)
{
    MapNode *newNode = nullptr;

    // TODO: Recursively insert isle to the tree
    // returns inserted node

    if (!node)
        return new MapNode(isle);

    if (*isle < *(node->isle))
        node->left = insert(node->left, isle);
    else if (*isle > *(node->isle))
        node->right = insert(node->right, isle);
    else
        return node;

    node->height = std::max(height(node->left), height(node->right)) + 1;

    int balance = height(node->left) - height(node->right);

    if (balance > 1 && *isle < *(node->left->isle)) {
        return rotateRight(node);
    }


    if (balance < -1 && *isle > *(node->right->isle))
        return rotateLeft(node);

    if (balance > 1 && *isle > *(node->left->isle))
    {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && *isle < *(node->right->isle))
    {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    newNode = node;
    return newNode;
}

void Map::insert(Isle *isle)
{
    root = insert((root), isle);

    // you might need to insert some checks / functions here depending on your implementation
}

MapNode* Map::getInorderPredecessor(MapNode* node) {
    MapNode* current = node;
    while (current && current->right != nullptr) {
        current = current->right;
    }
    return current;
}

MapNode *Map::remove(MapNode *node, Isle *isle) {
    // TODO: Recursively delete isle from the tree
    // Will be called if there is overcrowding
    // returns node
    // Use std::cout << "[Remove] " << "Tree is Empty" << std::endl;
    if (!node) {
        std::cout << "[Remove] " << "Tree is Empty" << std::endl;
        return nullptr;
    }


    if (isle->getName() < node->isle->getName()) {
        node->left = remove(node->left, isle);
    } else if (isle->getName() > node->isle->getName()) {
        node->right = remove(node->right, isle);
    } else {

        if (!node->left || !node->right) {
            MapNode* temp;

            if (node->left) {
                temp = node->left;
            } else {
                temp = node->right;
            }

            if (!temp) {
                delete node->isle;
                delete node;
                return nullptr;
            } else {
                *node = *temp;
                delete temp;
            }
        } else {

            MapNode* predecessor = getInorderPredecessor(node->left);
            node->isle = predecessor->isle;
            predecessor->isle = nullptr;
            node->right = remove(node->right, predecessor->isle);
        }
    }

    if(node) {
        node->height = 1 + std::max(height(node->left), height(node->right));


    int balance = getBalance(node);

    if (balance > 1 && getBalance(node->left) >= 0) {
        return rotateRight(node);
    }


    if (balance > 1 && getBalance(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    if (balance < -1 && getBalance(node->right) <= 0) {
        return rotateLeft(node);
    }


    if (balance < -1 && getBalance(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
    }

    return nullptr;

}

MapNode* Map::getMinValueNode(MapNode* node) {
    if (!node) return nullptr;
    MapNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

int Map::getBalance(MapNode* node) {
    if (!node) return 0;
    return height(node->left) - height(node->right);
}

void Map::remove(Isle *isle)
{

    if (!root || !isle) {
        return;
    }
    root = remove((root), isle);
    // you might need to insert some checks / functions here depending on your implementation
}

void Map::preOrderItemDrop(MapNode *current, int &count)
{
    // TODO: Drop EINSTEINIUM according to rules
    // Use std::cout << "[Item Drop] " << "EINSTEINIUM dropped on Isle: " << current->isle->getName() << std::endl;
    if (!current)
        return;

    count++;
    if (count % 5 == 0)
    {
        current->isle->setItem(EINSTEINIUM);
        std::cout << "[Item Drop] " << "EINSTEINIUM dropped on Isle: " << current->isle->getName() << std::endl;
    }

    preOrderItemDrop(current->left, count);
    preOrderItemDrop(current->right, count);

}

// to Display the values by Post Order Method .. left - right - node
void Map::postOrderItemDrop(MapNode *current, int &count)
{
    // TODO: Drop GOLDIUM according to rules
    // Use  std::cout << "[Item Drop] " << "GOLDIUM dropped on Isle: " << current->isle->getName() << std::endl;
    if (!current)
        return;

    postOrderItemDrop(current->left, count);
    postOrderItemDrop(current->right, count);

    count++;
    if (count % 3 == 0)
    {
        current->isle->setItem(GOLDIUM);
        std::cout << "[Item Drop] " << "GOLDIUM dropped on Isle: " << current->isle->getName() << std::endl;
    }
}

MapNode *Map::findFirstEmptyIsle(MapNode *node)
{
    // TODO: Find first Isle with no item
    if (!node)
        return nullptr;

    if (node->isle->getItem() == EMPTY)
        return node;

    MapNode *leftResult = findFirstEmptyIsle(node->left);
    if (leftResult)
        return leftResult;

    return findFirstEmptyIsle(node->right);
}

void Map::dropItemBFS()
{
    // TODO: Drop AMAZONITE according to rules
    // Use std::cout << "[BFS Drop] " << "AMAZONITE dropped on Isle: " << targetNode->isle->getName() << std::endl;
    // Use std::cout << "[BFS Drop] " << "No eligible Isle found for AMAZONITE drop." << std::endl;
    if (!root)
    {
        std::cout << "[BFS Drop] " << "No eligible Isle found for AMAZONITE drop." << std::endl;
        return;
    }

}

void Map::displayMap()
{
    std::cout << "[World Map]" << std::endl;
    display(root, 0, 0);
}

int Map::getDepth(MapNode *node)
{
    // TODO: Return node depth if found, else

    if (!node)
    {
        return -1;
    }

    int depth = 0;
    MapNode* current = root;

    while (current != nullptr)
    {
        if (node == current)
        {
            return depth;
        }
        else if (node->isle->getName() < current->isle->getName())
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
        depth++;
    }

    return -1;
}

// Function to calculate the depth of a specific node in the AVL tree
int Map::getIsleDepth(Isle *isle)
{
    // TODO: Return node depth by isle if found, else
    if (!root || !isle)
        return -1;

    int depth = 0;
    MapNode *current = root;

    while (current)
    {
        if (*(current->isle) == *isle)
            return depth;

        if (*isle < *(current->isle))
            current = current->left;
        else if (*isle > *(current->isle))
            current = current->right;
        else
            break;

        depth++;
    }

    return -1;
}
int Map::calculateDepth(MapNode *node)
{
    if (!node)
        return -1;

    int leftDepth = calculateDepth(node->left);
    int rightDepth = calculateDepth(node->right);

    return std::max(leftDepth, rightDepth) + 1;
}
int Map::getDepth()
{
    // TODO: Return max|total depth of tree
    if (!root)
        return -1;
    return calculateDepth(root);
}

void Map::populateWithItems()
{
    // TODO: Distribute fist GOLDIUM than EINSTEINIUM
    int goldiumCounter = 0;
    postOrderItemDrop(root, goldiumCounter);


    int einsteiniumCounter = 0;
    preOrderItemDrop(root, einsteiniumCounter);
}

Isle *Map::findIsle(Isle isle)
{
    // TODO: Find isle by value
    MapNode *node = findNode(isle);
    if (node) {
        return node->isle;
    } else {
        return nullptr;
    }
}

Isle *Map::findIsle(std::string name)
{
    // TODO: Find isle by name
    MapNode *node = findNode(name);
    if (node) {
        return node->isle;
    } else {
        return nullptr;
    }
}

MapNode *Map::findNode(Isle isle)
{
    // TODO: Find node by value
    MapNode *current = root;

    while (current)
    {
        if (*(current->isle) == isle)
            return current;

        if (isle < *(current->isle))
            current = current->left;
        else
            current = current->right;
    }

    return nullptr;
}

MapNode *Map::findNode(std::string name)
{
    // TODO: Find node by name
    MapNode *current = root;

    while (current)
    {
        if (current->isle->getName() == name)
            return current;

        if (name < current->isle->getName())
            current = current->left;
        else
            current = current->right;
    }

    return nullptr;
}

void Map::display(MapNode *current, int depth, int state)
{
    // SOURCE:

    if (current->left)
        display(current->left, depth + 1, 1);

    for (int i = 0; i < depth; i++)
        printf("     ");

    if (state == 1) // left
        printf("   ┌───");
    else if (state == 2) // right
        printf("   └───");

    std::cout << "[" << *current->isle << "] - (" << current->height << ")\n"
              << std::endl;

    if (current->right)
        display(current->right, depth + 1, 2);
}

void Map::writeToFile(const std::string &filename)
{
    // TODO: Write the tree to filename output level by level
    std::ofstream outFile(filename);

    if (!outFile.is_open()) {
        std::cerr << "Error: Cannot open the file " << filename << std::endl;
        return;
    }

    if (!root) {
        outFile.close();
        return;
    }

    std::queue<MapNode*> queue1;
    queue1.push(root);


    while (!queue1.empty()) {
        int sizeOfLevel = static_cast<int>(queue1.size());
        std::vector<std::string> nameOfLevels;

        for (int i = 0; i < sizeOfLevel; ++i) {
            MapNode* current = queue1.front();
            queue1.pop();

            nameOfLevels.push_back(current->isle->getName());


            if (current->left) queue1.push(current->left);
            if (current->right) queue1.push(current->right);
        }


        for (const auto& name : nameOfLevels) {
            outFile << name << " ";
        }
        outFile << std::endl;
    }

    outFile.close();
}

void Map::writeIslesToFile(const std::string &filename)
{
    // TODO: Write Isles to output file in alphabetical order
    // Use std::cout << "[Output] " << "Isles have been written to " << filename << " in in alphabetical order." << std::endl;
    if (!root)
    {
        return;
    }

    std::vector<Isle *> isles;
    inOrderTraversal(root, isles);


    std::ofstream outputFile(filename);

    if (!outputFile.is_open())
    {
        std::cerr << "Error: Cannot open the file " << filename << std::endl;
        return;
    }

    for (const auto &isle : isles)
    {
        outputFile << isle->getName() << std::endl;
    }

    outputFile.close();
    std::cout << "[Output] " << "Isles have been written to " << filename << " in in alphabetical order." << std::endl;

}

void Map::inOrderTraversal(MapNode *node, std::vector<Isle *> &isles)
{
    if (!node)
        return;

    inOrderTraversal(node->left, isles);
    isles.push_back(node->isle);
    inOrderTraversal(node->right, isles);
}