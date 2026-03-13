#include "RealmShapers.h"
#include <cmath>
#include <algorithm>
#include <queue>

ShaperTree::ShaperTree()
{
}

ShaperTree::~ShaperTree()
{
    // TODO: Free any dynamically allocated memory if necessary
    for(auto shaper : realmShapers) {
        delete shaper;
    }
}

void ShaperTree::initializeTree(std::vector<RealmShaper *> shapers)
{
    // TODO: Insert innitial shapers to the tree
    for (auto& shaper : shapers) {
        insert(shaper);
    }
}

int ShaperTree::getSize()
{
    // TODO: Return number of shapers in the tree
    return static_cast<int>(realmShapers.size());
}

std::vector<RealmShaper *> ShaperTree::getTree()
{
    return realmShapers;
}

bool ShaperTree::isValidIndex(int index)
{
    bool isValid = false;

    // TODO: Check if the index is valin in the tree
    if(index >= 0 && index < getSize()) {
        isValid = true;
    }

    return isValid;
}

void ShaperTree::insert(RealmShaper *shaper)
{
    // TODO: Insert shaper to the tree
    realmShapers.push_back(shaper);
}

int ShaperTree::remove(RealmShaper *shaper)
{
    // TODO: Remove the player from tree if it exists
    // Make sure tree protects its form (complate binary tree) after deletion of a node
    // return index if found and removed
    // else
    int index = findIndex(shaper);
    if (index == -1)
        return -1;

    realmShapers.erase(realmShapers.begin() + index);

    delete shaper;

    return index;
}

int ShaperTree::findIndex(RealmShaper *shaper)
{
    // return index in the tree if found
    // else
    for (int i = 0; i < getSize(); i++)
    {
        if (realmShapers[i] == shaper)
            return i;
    }
    return -1;
}

int ShaperTree::getDepth(RealmShaper *shaper)
{
    // return depth of the node in the tree if found
    // else
    int index = findIndex(shaper);
    if (index != -1)
    {
        return static_cast<int>(std::log2(index + 1));
    }
    return -1;
}

int ShaperTree::getDepth()
{
    // return total|max depth|height of the tree
    if (realmShapers.empty()) {
        return 0;
    }
    return static_cast<int>(std::log2(realmShapers.size() + 1));
}

RealmShaper ShaperTree::duel(RealmShaper *challenger, bool result)
{
    // TODO: Implement duel logic, return the victor
    // Use   std::cout << "[Duel] " << victorName << " won the duel" << std::endl;
    // Use   std::cout << "[Honour] " << "New honour points: ";
    // Use   std::cout << challengerName << "-" << challengerHonour << " ";
    // Use   std::cout << opponentName << "-" << opponentHonour << std::endl;
    // Use   std::cout << "[Duel] " << loserName << " lost all honour, delete" << std::endl;
    RealmShaper *opponent = getParent(challenger);
    if (!opponent)
    {
        std::cout << "[Duel] No parent found for challenger: " << challenger->getName() << std::endl;
        return *challenger;
    }

    std::string challengerName = challenger->getName();
    std::string opponentName = opponent->getName();


    if(result == true) {
        std::cout << "[Duel] " << challengerName << " won the duel" << std::endl;
        challenger->gainHonour();
        opponent->loseHonour();

        int challengerHonour = challenger->getHonour();
        int opponentHonour = opponent->getHonour();


        replace(challenger, opponent);

        std::cout << "[Honour] New honour points: " << challengerName << "-" << challengerHonour << " "
                  << opponentName << "-" << opponentHonour << std::endl;

        if (opponentHonour <= 0) {
            std::cout << "[Duel] " << opponentName << " lost all honour, delete" << std::endl;
            remove(opponent);
        }

        return *challenger;
    }else {
        std::cout << "[Duel] " << challengerName << " lost the duel" << std::endl;
        opponent->gainHonour();
        challenger->loseHonour();

        int challengerHonour = challenger->getHonour();
        int opponentHonour = opponent->getHonour();


        std::cout << "[Honour] New honour points: " << challengerName << "-" << challengerHonour << " "
                  << opponentName << "-" << opponentHonour << std::endl;

        if (challengerHonour <= 0) {
            std::cout << "[Duel] " << challengerName << " lost all honour, delete" << std::endl;
            remove(challenger);
        }

        return *opponent;

    }

}

RealmShaper *ShaperTree::getParent(RealmShaper *shaper)
{
    RealmShaper *parent = nullptr;

    // TODO: return parent of the shaper
    int index = findIndex(shaper);
    if(index > 0 && index < getSize()) {
        int parentIndex = (index - 1) / 2;
        parent = realmShapers[parentIndex];
    }

    return parent;
}

void ShaperTree::replace(RealmShaper *player_low, RealmShaper *player_high)
{
    // TODO: Change player_low and player_high's positions on the tree
    int lowPlayerIndex = findIndex(player_low);
    int HighPlayerIndex = findIndex(player_high);
    if (lowPlayerIndex != -1 && HighPlayerIndex != -1){
        std::swap(realmShapers[lowPlayerIndex], realmShapers[HighPlayerIndex]);
    }
}

RealmShaper *ShaperTree::findPlayer(RealmShaper shaper)
{
    RealmShaper *foundShaper = nullptr;

    // TODO: Search shaper by object
    // Return the shaper if found
    // Return nullptr if shaper not found
    if (realmShapers.empty()) {
        return nullptr;
    }
    for(auto player : realmShapers) {
        if(*player ==  shaper ) {
            foundShaper = player;
            break;
        }
    }

    return foundShaper;
}

// Find shaper by name
RealmShaper *ShaperTree::findPlayer(std::string name)
{
    RealmShaper *foundShaper = nullptr;

    // TODO: Search shaper by name
    // Return the shaper if found
    // Return nullptr if shaper not found
    if (realmShapers.empty()) {
        return nullptr;
    }
    for(auto player : realmShapers) {
        if(player->getName() == name) {
            foundShaper = player;
            break;
        }
    }

    return foundShaper;
}

std::vector<std::string> ShaperTree::inOrderTraversal(int index)
{
    std::vector<std::string> result = {};
    // TODO: Implement inOrderTraversal in tree
    // Add all to a string vector
    // Return the vector

    // Define and implement as many helper functions as necessary for recursive implementation

    // Note: Since SheperTree is not an binary search tree,
    // in-order traversal will not give rankings in correct order
    // for correct order you need to implement level-order traversal
    // still you are to implement this function as well

    if (!isValidIndex(index))
        return result;

    int leftChildIndex = 2 * index + 1;
    auto leftResult = inOrderTraversal(leftChildIndex);
    result.insert(result.end(), leftResult.begin(), leftResult.end());


    result.push_back(realmShapers[index]->getName());


    int rightChildIndex = 2 * index + 2;
    auto rightResult = inOrderTraversal(rightChildIndex);
    result.insert(result.end(), rightResult.begin(), rightResult.end());

    return result;
}

std::vector<std::string> ShaperTree::preOrderTraversal(int index)
{
    std::vector<std::string> result = {};
    // TODO: Implement preOrderTraversal in tree
    // Add all to a string vector
    // Return the vector

    // Define and implement as many helper functions as necessary for recursive implementation


    if (!isValidIndex(index))
        return result;


    result.push_back(realmShapers[index]->getName());


    int leftChildIndex = 2 * index + 1;
    auto leftResult = preOrderTraversal(leftChildIndex);
    result.insert(result.end(), leftResult.begin(), leftResult.end());


    int rightChildIndex = 2 * index + 2;
    auto rightResult = preOrderTraversal(rightChildIndex);
    result.insert(result.end(), rightResult.begin(), rightResult.end());

    return result;
}

std::vector<std::string> ShaperTree::postOrderTraversal(int index)
{
    std::vector<std::string> result = {};
    // TODO: Implement postOrderTraversal in tree
    // Add all to a string vector
    // Return the vector

    // Define and implement as many helper functions as necessary for recursive implementation

    if (!isValidIndex(index))
        return result;


    int leftChildIndex = 2 * index + 1;
    auto leftResult = postOrderTraversal(leftChildIndex);
    result.insert(result.end(), leftResult.begin(), leftResult.end());

    int rightChildIndex = 2 * index + 2;
    auto rightResult = postOrderTraversal(rightChildIndex);
    result.insert(result.end(), rightResult.begin(), rightResult.end());


    result.push_back(realmShapers[index]->getName());

    return result;
}

void ShaperTree::preOrderTraversal(int index, std::ofstream &outFile)
{
    // TODO: Implement preOrderTraversal in tree
    // write nodes to output file

    // Define and implement as many helper functions as necessary for recursive implementation

    if (!isValidIndex(index))
        return;

    outFile << realmShapers[index]->getName() << std::endl;


    int leftChildIndex = 2 * index + 1;

    int rightChildIndex = 2 * index + 2;

    preOrderTraversal(leftChildIndex, outFile);
    preOrderTraversal(rightChildIndex, outFile);
}

void ShaperTree::breadthFirstTraversal(std::ofstream &outFile)
{
    // TODO: Implement level-order traversal
    // write nodes to output file

    // Define and implement as many helper functions as necessary

    if (realmShapers.empty())
        return;

    std::queue<int> nodeQueue;
    nodeQueue.push(0);

    while (!nodeQueue.empty())
    {
        int currentIndex = nodeQueue.front();
        nodeQueue.pop();

        if (isValidIndex(currentIndex)) {
            outFile << realmShapers[currentIndex]->getName() << std::endl;
        }



        int leftChildIndex = 2 * currentIndex + 1;
        int rightChildIndex = 2 * currentIndex + 2;

        if (isValidIndex(leftChildIndex))
            nodeQueue.push(leftChildIndex);

        if (isValidIndex(rightChildIndex))
            nodeQueue.push(rightChildIndex);
    }
}

void ShaperTree::displayTree()
{
    std::cout << "[Shaper Tree]" << std::endl;
    printTree(0, 0, "");
}

// Helper function to print tree with indentation
void ShaperTree::printTree(int index, int level, const std::string &prefix)
{
    if (!isValidIndex(index))
        return;

    std::cout << prefix << (level > 0 ? "   └---- " : "") << *realmShapers[index] << std::endl;
    int left = 2 * index + 1;  // TODO: Calculate left index
    int right = 2 * index + 2; // TODO: Calculate right index

    if (isValidIndex(left) || isValidIndex(right))
    {
        printTree(left, level + 1, prefix + (level > 0 ? "   │   " : "")); // ╎
        printTree(right, level + 1, prefix + (level > 0 ? "   │   " : ""));
    }
}

void ShaperTree::writeShapersToFile(const std::string &filename)
{
    // TODO: Write the shapers to filename output level by level
    // Use std::cout << "[Output] " << "Shapers have been written to " << filename << " according to rankings." << std::endl;

    std::ofstream outputFile(filename);
    if (!outputFile.is_open())
    {
        std::cerr << "Error Could not open file: " << filename << std::endl;
        return;
    }

    breadthFirstTraversal(outputFile);
    outputFile.close();

    std::cout << "[Output] " << "Shapers have been written to " << filename << " according to rankings." << std::endl;
}

void ShaperTree::writeToFile(const std::string &filename)
{
    // TODO: Write the tree to filename output pre-order
    // Use std::cout << "[Output] " << "Tree have been written to " << filename << " in pre-order." << std::endl;

    std::ofstream outputFile(filename);
    if (!outputFile.is_open())
    {
        std::cerr << "Error Could not open file: " << filename << std::endl;
        return;
    }

    preOrderTraversal(0, outputFile);

    outputFile.close();

    std::cout << "[Output] " << "Tree have been written to " << filename << " in pre-order." << std::endl;
}
