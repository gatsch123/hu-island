#include "GameWorld.h"

GameWorld::GameWorld() : mapTree(), shaperTree() {}

void GameWorld::initializeGame(std::vector<Isle *> places, std::vector<RealmShaper *> players)
{
    shaperTree.initializeTree(players);
    mapTree.initializeMap(places);
}

Map& GameWorld::getMapTree()
{
    return mapTree;
}
ShaperTree& GameWorld::getShaperTree()
{
    return shaperTree;
}

bool GameWorld::hasAccess(RealmShaper *realmShaper, Isle *isle)
{
    bool hasAccess = false;

    // TODO: Check if the realmShaper has access to explore the isle
    // Get necessary depth values
    // Use mapTree.calculateMinMapDepthAccess
    // Use // std::cout << "[Access Control] " << "RealmShaper not found!" << std::endl;
    if (!realmShaper)
    {
        std::cout << "[Access Control] " << "RealmShaper not found!" << std::endl;
        return false;
    }

    int playerDepth = shaperTree.getDepth(realmShaper);
    int totalHeight = shaperTree.getDepth();
    int totalMapDepth = mapTree.getDepth();
    int isleDepth = mapTree.getIsleDepth(isle);

    if (playerDepth == 0)
    {
        return true;
    }

    if (playerDepth == totalHeight)
    {
        return isleDepth == totalMapDepth;
    }

    int minAccessDepth = mapTree.calculateMinMapDepthAccess(playerDepth,totalHeight,totalMapDepth);

    if (isleDepth >= minAccessDepth)
    {
        hasAccess = true;
    }

    return hasAccess;

}

void GameWorld::exploreArea(RealmShaper *realmShaper, Isle *isle)
{
    // TODO:
    // Check if realmShaper has access
    // Use // std::cout << "[Explore Area] " << realmShaper->getName() << " does not have access to explore area " << *isle << std::endl;
    // If realmShaper has access
    // Visit isle, 
    // collect item, 
    // check overcrowding for Isle, 
    // delete Isle if necessary

    // Use // std::cout << "[Explore Area] " << realmShaper->getName() << " visited " << isle->getName() << std::endl;
    // Use // std::cout << "[Energy] " << realmShaper->getName() << "'s new energy level is " << realmShaper->getEnergyLevel() << std::endl;
    // Use // std::cout << "[Owercrowding] " << isle->getName() << " self-destructed, it will be removed from the map" << std::endl;

    // You will need to implement a mechanism to keep track of how many realm shapers are at an Isle at the same time
    // There are more than one ways to do this, so it has been left completely to you
    // Use shaperCount, but that alone will not be enough,
    // you will likely need to add attributes that are not currently defined
    // to RealmShaper or Isle or other classes depending on your implementation

    if (!realmShaper || !isle)
    {
        return;
    }

    if (!hasAccess(realmShaper, isle))
    {
        std::cout << "[Explore Area] " << realmShaper->getName() << " does not have access to explore area " << *isle << "." << std::endl;
        return;
    }

    realmShaper->collectItem(isle->getItem());

    std::cout << "[Explore Area] " << realmShaper->getName() << " visited " << isle->getName() << std::endl;
    std::cout << "[Energy] " << realmShaper->getName() << "'s new energy level is " << realmShaper->getEnergyLevel() << std::endl;

    isle->increaseShaperCount();
    if(isle->getShaperCount() > 10) {
        mapTree.remove(isle);
        std::cout << "[Owercrowding] " << isle->getName() << " self-destructed, it will be removed from the map" << std::endl;
    }

}

void GameWorld::craft(RealmShaper *shaper, const std::string &isleName){
    // TODO: Check energy and craft new isle if possible
    // Use std::cout << "[Energy] " << shaperName << " has enough energy points: " << shaperEnergyLevel << std::endl;
    // Use std::cout << "[Craft] " << shaperName << " crafted new Isle " << isleName << std::endl;
    // Use std::cout << "[Energy] " << shaperName << " does not have enough energy points: " << shaperEnergyLevel << std::endl;
    if (!shaper){
        return;
    }

    int shaperEnergyLevel = shaper->getEnergyLevel();
    const std::string &shaperName = shaper->getName();

    if (shaperEnergyLevel >= 2000) {
        shaper->loseEnergy();

        Isle *newIsle = new Isle(isleName);
        mapTree.insert(newIsle);

        std::cout << "[Energy] " << shaperName << " has enough energy points: " << shaperEnergyLevel << std::endl;
        std::cout << "[Craft] " << shaperName << " crafted new Isle " << isleName << std::endl;

    }else{
        std::cout << "[Energy] " << shaperName << " does not have enough energy points: " << shaperEnergyLevel << std::endl;
    }
}

void GameWorld::displayGameState()
{
    //mapTree.displayMap();
    //shaperTree.displayTree();
}

// TODO: Implement functions to read and parse Access and Duel logs
std::vector<std::string> GameWorld::readAndParseAccessLog(const std::string &accessLogPath)
{
    std::vector<std::string> accessLogEntries;
    std::ifstream file(accessLogPath);

    if (!file)
    {
        return accessLogEntries;
    }

    std::string playerName, isleName;
    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream iss(line);
        if (!(iss >> playerName >> isleName))
        {
            continue;
        }

        accessLogEntries.push_back(playerName + " " + isleName);
    }

    file.close();
    return accessLogEntries;
}

std::vector<std::string> GameWorld::readAndParseDuelLog(const std::string &duelLogPath)
{
    std::vector<std::string> duelLogEntries;
    std::ifstream file(duelLogPath);

    if (!file)
    {
        return duelLogEntries;
    }

    std::string challengerName;
    int result;
    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#')
            continue;

        std::istringstream iss(line);
        if (!(iss >> challengerName >> result))
        {
            continue;
        }
        if (result != 0 && result != 1)
        {
            continue;
        }

        duelLogEntries.push_back(challengerName + " " + std::to_string(result));
    }

    file.close();
    return duelLogEntries;
}

void GameWorld::processGameEvents(const std::string &accessLogs, const std::string &duelLogs)
{
    // TODO:
    // Read logs
    // For every 5 access, 1 duel happens
    // If there are still duel logs left after every access happens duels happens one after other

    // This function should call exploreArea and craft functions

    //displayGameState();

    auto accessLog = readAndParseAccessLog(accessLogs);
    auto duelLog = readAndParseDuelLog(duelLogs);


    int accessCount = 0;
    int duelIndex = 0;


    for (size_t i = 0; i < accessLog.size(); ++i){
        const auto &entry = accessLog[i];
        const std::string &playerName = entry.substr(0, entry.find(' '));
        const std::string &isleName = entry.substr(entry.find(' ') + 1);


        RealmShaper* player = shaperTree.findPlayer(playerName);
        Isle* isle = mapTree.findIsle(isleName);

        if (!player){
            continue;
        }

        if (isle){
            exploreArea(player, isle);
        }else{
            craft(player, isleName);
        }


        accessCount++;
        if (accessCount % 5 == 0 && duelIndex < static_cast<int>(duelLog.size()))
        {

            const auto &duelEntry = duelLog[duelIndex++];
            const std::string &challengerName = duelEntry.substr(0, duelEntry.find(' '));
            bool result = std::stoi(duelEntry.substr(duelEntry.find(' ') + 1));

            RealmShaper* challenger = shaperTree.findPlayer(challengerName);
            if (!challenger){
                continue;
            }

            shaperTree.duel(challenger, result);
        }


    }


    while (duelIndex < static_cast<int>(duelLog.size()))
    {
        const auto &duelEntry = duelLog[duelIndex++];
        const std::string &challengerName = duelEntry.substr(0, duelEntry.find(' '));
        bool result = std::stoi(duelEntry.substr(duelEntry.find(' ') + 1));

        RealmShaper* challenger = shaperTree.findPlayer(challengerName);
        if (!challenger){
            continue;
        }

        shaperTree.duel(challenger, result);

    }

}

void GameWorld::saveGameState(const std::string &currentIsles, const std::string &currentWorld, const std::string &currentShapers, const std::string &currentPlayerTree)
{
    mapTree.writeIslesToFile(currentIsles);
    mapTree.writeToFile(currentWorld);
    shaperTree.writeToFile(currentPlayerTree);
    shaperTree.writeShapersToFile(currentShapers);
}