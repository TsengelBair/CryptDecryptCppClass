#include "cryptmanager.h"
#include <sstream>

std::string CryptManager::code(const std::string &msg)
{
    if (msg.size() <= 0) return std::string();

    std::vector<int> asciiArray = makeAsciiArray(msg);
    addSumOfRightElems(asciiArray);

    std::string cryptedStr = convertArrayToString(asciiArray);
    return shuffle(cryptedStr);
}

std::string CryptManager::decode(const std::string &msg)
{
    if (msg.size() <= 0) return std::string();

    std::string restoredOrderStr = restoreOrder(msg);
    std::vector<int> nums = arrayFromStringArray(restoredOrderStr);

    removeSumOfRightElems(nums);
    removeIndexMultiply(nums);

    return makeStrFromAsciiArray(nums);
}

std::vector<int> CryptManager::makeAsciiArray(const std::string &msg)
{
    std::vector<int> asciiArray;
    for (int i = 0; i < msg.size(); ++i) {
        asciiArray.push_back(static_cast<int>(msg[i]) * (i + 1));
    }

    return asciiArray;
}

void CryptManager::addSumOfRightElems(std::vector<int> &asciiArray)
{
    int sum = 0;
    for (int i = 1; i < asciiArray.size(); ++i) {
        sum += asciiArray[i];
    }

    for (int i = 0; i < asciiArray.size() - 1; ++i) {
        asciiArray[i] += sum;
        sum -= asciiArray[i + 1];
    }
}

std::string CryptManager::convertArrayToString(const std::vector<int> &array)
{
    std::string res;
    for (int i = 0; i < array.size(); ++i) {
        res += std::to_string(array[i]) + " ";
    }

    return res;
}

std::string CryptManager::shuffle(const std::string &cryptedMsg)
{
    int initialSeed = calcSeed(cryptedMsg);

    std::string shuffledStr = cryptedMsg;
    int size = shuffledStr.size();

    for (int i = 0; i < size; ++i) {
        int indexToSwap = getRandIndex(initialSeed, size);
        std::swap(shuffledStr[i], shuffledStr[indexToSwap]);
    }

    return shuffledStr;
}

int CryptManager::calcSeed(const std::string &msg)
{
    int seed = 0;
    for (int i = 0; i < msg.size(); ++i) {
        seed += static_cast<int>(msg[i]);
    }

    return seed;
}

int CryptManager::getRandIndex(int &seed, int size)
{
    seed = (seed * A_PARAM + C_PARAM) % size;
    return seed;
}

std::string CryptManager::restoreOrder(const std::string &shuffledStr)
{
    int initialSeed = calcSeed(shuffledStr);

    std::string restoredOrderStr = shuffledStr;
    int size = restoredOrderStr.size();

    std::vector<int> swappedIndices(size);
    for (int i = 0; i < size; ++i) {
        swappedIndices[i] = getRandIndex(initialSeed, size);
    }

    for (int i = size - 1; i >= 0; --i) {
        std::swap(restoredOrderStr[i], restoredOrderStr[swappedIndices[i]]);
    }

    return restoredOrderStr;
}

std::vector<int> CryptManager::arrayFromStringArray(const std::string &stringArray)
{
    std::vector<int> nums;

    std::stringstream ss(stringArray);
    int num;

    while (ss >> num) {
        nums.push_back(num);
    }

    return nums;
}

void CryptManager::removeSumOfRightElems(std::vector<int> &nums)
{
    for (int i = 0; i < nums.size() - 1; ++i) {
        nums[i] -= nums[i + 1];
    }
}

void CryptManager::removeIndexMultiply(std::vector<int> &nums)
{
    for (int i = 1; i < nums.size(); ++i) {
        nums[i] /= (i + 1);
    }
}

std::string CryptManager::makeStrFromAsciiArray(const std::vector<int> &asciiArray)
{
    std::string res;

    for (int code : asciiArray) {
        res.push_back(static_cast<char>(code));
    }

    return res;
}

