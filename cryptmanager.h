#ifndef CRYPTMANAGER_H
#define CRYPTMANAGER_H

#include <string>
#include <vector>

#define A_PARAM 97
#define C_PARAM 101

class CryptManager
{
public:
    CryptManager() = default;
    ~CryptManager() = default;

    CryptManager(const CryptManager&) = delete;
    CryptManager(CryptManager&&) = delete;
    CryptManager& operator=(const CryptManager&) = delete;
    CryptManager& operator=(CryptManager&&) = delete;

    std::string code(const std::string &msg);
    std::string decode(const std::string &msg);

private:
    /// Для шифрования
    std::vector<int> makeAsciiArray(const std::string &msg);
    void addSumOfRightElems(std::vector<int> &asciiArray);
    std::string convertArrayToString(const std::vector<int> &array);
    std::string shuffle(const std::string &cryptedMsg);

    /// Общие методы
    int calcSeed(const std::string &msg);
    int getRandIndex(int &seed, int size);

    /// Дешифрование
    std::string restoreOrder(const std::string &shuffledStr);
    std::vector<int> arrayFromStringArray(const std::string &stringArray);
    void removeSumOfRightElems(std::vector<int> &nums);
    void removeIndexMultiply(std::vector<int> &nums);
    std::string makeStrFromAsciiArray(const std::vector<int> &asciiArray);
};

#endif // CRYPTMANAGER_H
